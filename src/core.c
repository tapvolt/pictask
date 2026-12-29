#include "core.h"
#include "tiny386/i386.h"
#include <stdio.h>
#include <string.h>

static CPUI386 *cpu;
static u8 *mem;
static FILE *disk;
static unsigned ticks, fraction;
static u8 shift;
static unsigned port_index;
static bool timer_pending;

static void word(unsigned p, unsigned v)
{
    mem[p] = v;
    mem[p+1] = v >> 8;
}

static unsigned read16(unsigned p)
{
    return mem[p] | (unsigned)mem[p+1] << 8;
}

const u8 *core_cells(void) { return mem + 0xb8000; }
int core_cursor(void) { return mem[0x451]*80 + mem[0x450]; }

static void cursor(int pos)
{
    mem[0x450] = pos % 80;
    mem[0x451] = pos / 80;
}

static void blank(int start, int count, u8 attr)
{
    for (int i = start; i < start+count; i++)
        word(0xb8000 + i*2, 32 | (unsigned)attr << 8);
}

static void video(unsigned ah, unsigned al, unsigned bx, unsigned cx, unsigned dx)
{
    int pos = core_cursor();
    switch (ah) {
    case 0:
        blank(0,2000,7);
        cursor(0);
        break;
    case 2:
        cursor((dx>>8)%25*80 + (dx&255)%80);
        break;
    case 6: case 7: {
        int left = cx&255, top = cx>>8, right = dx&255, bottom = dx>>8;
        if (right >= 80 || bottom >= 25 || left > right || top > bottom) break;
        int delta = ah == 6 ? 1 : -1;
        for (int y = ah == 6 ? top : bottom; y >= top && y <= bottom; y += delta) {
            int from = y + delta*(int)al;
            int start = y*80 + left, width = right-left+1;
            if (!al || from < top || from > bottom)
                blank(start,width,bx>>8);
            else
                memmove(mem+0xb8000+2*start,mem+0xb8000+2*(from*80+left),2*width);
        }
        break;
    }
    case 9: case 10:
        for (unsigned i=0; i<cx && pos<2000; i++,pos++) {
            mem[0xb8000+2*pos] = al;
            if (ah == 9) mem[0xb8001+2*pos] = bx;
        }
        break;
    case 14:
        if (al == 13) pos -= pos%80;
        else if (al == 10) pos += 80;
        else if (al == 8 && pos) pos--;
        else if (al >= 32 && pos < 2000) mem[0xb8000+2*pos++] = al;
        if (pos >= 2000) {
            memmove(mem+0xb8000,mem+0xb80a0,3840);
            blank(1920,80,7);
            pos -= 80;
        }
        cursor(pos);
    }
}

static void bios(void *opaque, int port, u8 value)
{
    (void)opaque;
    if (port == 0x3d4) port_index = value;
    if (port == 0x3d5 && (port_index == 14 || port_index == 15)) {
        int pos = core_cursor();
        cursor((port_index == 14 ? (value<<8)|(pos&255) : (pos&0xff00)|value)%2000);
    }
    if (port != 0xfe) return;
    CPUI386_State s;
    cpui386_get_state(cpu,&s);
    if (s.seg[1] != 0xf000) return;
    unsigned vector = s.ip / 4;
    unsigned ax = (u16)s.gpr[0], bx = (u16)s.gpr[3];
    unsigned cx = (u16)s.gpr[1], dx = (u16)s.gpr[2];
    unsigned ah = ax>>8, al = ax&255;
    unsigned flags = s.seg[2]*16 + (u16)s.gpr[4] + 4;
    mem[flags] &= ~1;
    switch (vector) {
    case 0x10:
        video(ah,al,bx,cx,dx);
        if (ah == 3) {
            dx = read16(0x450);
            cx = 0x0607;
        }
        if (ah == 8 && core_cursor()<2000) ax = read16(0xb8000+2*core_cursor());
        if (ah == 15) { ax = 0x5003; bx &= 255; }
        if (ah == 0x1a) { ax = 0x1a; bx = 8; }
        break;
    case 0x11: ax = read16(0x410); break;
    case 0x12: ax = 640; break;
    case 0x13:
        if (ah == 2) {
            unsigned sector = cx&63, track = cx>>8, side = dx>>8;
            unsigned addr = s.seg[0]*16+bx;
            if ((dx&255) || track>=80 || side>1 || !sector || sector>18 || !al ||
                fseek(disk,((track*2+side)*18+sector-1)*512L,SEEK_SET) ||
                fread(mem+addr,512,al,disk)!=al) {
                ax = 0x0400;
                mem[flags] |= 1;
            } else ax = al;
        } else if (ah == 8) {
            ax = 0; bx = 4; cx = 0x4f12; dx = 0x0101;
        } else if (ah == 0 || ah == 1) ax = 0;
        else {
            ax = ah == 3 ? 0x0300 : 0x0100;
            mem[flags] |= 1;
        }
        break;
    case 0x15: mem[flags] |= 1; ax = 0x8600; break;
    case 0x16: {
        unsigned first = read16(0x41a);
        if (ah == 2) ax = shift;
        else if (first == read16(0x41c)) {
            mem[flags] |= 64;
            if (ah == 0 || ah == 16) word(flags-4,vector*4);
        } else {
            mem[flags] &= ~64;
            ax = read16(0x400+first);
            if (ah == 0 || ah == 16) word(0x41a,first == 0x3c ? 0x1e : first+2);
        }
        break;
    }
    case 0x1a: cx = ticks>>16; dx = ticks; ax = 0; break;
    case 0x08: timer_pending = false; break;
    }
    cpu_setax(cpu,ax);
    cpui386_set_reg(cpu,1,cx);
    cpui386_set_reg(cpu,2,dx);
    cpui386_set_reg(cpu,3,bx);
}

static u8 input(void *opaque, int port)
{
    (void)opaque;
    if (port == 0x3da) return ticks&1 ? 9 : 0;
    return 0;
}

static u16 in16(void *p,int port) { return input(p,port); }
static u32 in32(void *p,int port) { return input(p,port); }
static void out16(void *p,int port,u16 v) { bios(p,port,v); }
static void out32(void *p,int port,u32 v) { bios(p,port,v); }
static int irq(void *p) { (void)p; return 8; }

void core_done(void)
{
    if (cpu) cpui386_delete(cpu);
    if (disk) fclose(disk);
    disk = NULL;
    cpu = NULL;
}

bool core_init(u8 *ram, const char *path)
{
    mem = ram;
    disk = fopen(path,"rb");
    if (!disk || fseek(disk,0,SEEK_END) || ftell(disk)!=1474560 ||
        fseek(disk,0,SEEK_SET) || fread(mem+0x7c00,1,512,disk)!=512 ||
        read16(0x7dfe)!=0xaa55) {
        core_done();
        return false;
    }
    CPU_CB *cb;
    cpu = cpui386_new(3,(char*)mem,RAM_SIZE,&cb);
    if (!cpu) { core_done(); return false; }
    cb->io_read8=input; cb->io_write8=bios;
    cb->io_read16=in16; cb->io_write16=out16;
    cb->io_read32=in32; cb->io_write32=out32;
    cb->pic_read_irq=irq;
    cpui386_reset(cpu);
    // Every BIOS vector invokes the host through OUT FEh,AL then IRET.
    for (int i=0; i<256; i++) {
        word(i*4,i*4);
        word(i*4+2,0xf000);
        word(0xf0000+i*4,0xfee6);
        mem[0xf0002+i*4] = 0xcf;
    }
    mem[0xffff0] = 0xea;
    word(0xffff1,0x7c00);
    word(0xffff3,0);
    word(0x410,0x21);
    word(0x413,640);
    word(0x41a,0x1e);
    word(0x41c,0x1e);
    mem[0x449]=3;
    word(0x44a,80);
    word(0x44c,4096);
    word(0x463,0x3d4);
    mem[0x484]=24;
    word(0x485,16);
    blank(0,2000,7);
    return true;
}

void core_step(int budget) { cpui386_step(cpu,budget); }

void core_tick(u32 us)
{
    fraction += us;
    while (fraction >= 54925) {
        fraction -= 54925;
        ticks++;
        word(0x46c,ticks);
        word(0x46e,ticks>>16);
        if (!timer_pending) {
            timer_pending = true;
            cpui386_raise_irq(cpu);
        }
    }
}

void core_key(u8 scan)
{
    static const char plain[] = "\0\0331234567890-=\b\tqwertyuiop[]\r\0asdfghjkl;'\x60\0\\zxcvbnm,./\0*\0 ";
    static const char upper[] = "\0\033!@#$%^&*()_+\b\tQWERTYUIOP{}\r\0ASDFGHJKL:\"~\0|ZXCVBNM<>?\0*\0 ";
    u8 code = scan&127;
    if (code == 42 || code == 54) {
        int mask = code==42 ? 2 : 1;
        shift = scan&128 ? shift&~mask : shift|mask;
        mem[0x417] = shift;
    } else if (!(scan&128) && code && code < sizeof plain-1) {
        unsigned end = read16(0x41c), next = end==0x3c ? 0x1e : end+2;
        if (next != read16(0x41a)) {
            word(0x400+end,(code<<8) | (shift ? upper : plain)[code]);
            word(0x41c,next);
        }
    }
}
