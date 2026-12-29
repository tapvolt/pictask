#include "core.h"
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <proto/dos.h>
#include <stdio.h>
#include <string.h>
#include <workbench/startup.h>

static UWORD *glyphs;
static UBYTE previous[4000];
static int old_cursor = -1;
static int width;
static BOOL active;

static void prepare_font(struct TextFont *font)
{
    // Copy the ROM strike into chip RAM, squeezing each glyph to fit PAL.
    for (int ch=0; ch<256; ch++) {
        int c = ch;
        if (c<32) c=32;
        if (c>=176 && c<=223) {
            if (c==179 || c==186) c='|';
            else if (c==196 || c==205) c='-';
            else if (c>=219) c='#';
            else c='+';
        }
        if (c<font->tf_LoChar || c>font->tf_HiChar) c='?';
        ULONG loc = ((ULONG *)font->tf_CharLoc)[c-font->tf_LoChar];
        for (int y=0; y<8; y++) {
            UBYTE *row = (UBYTE *)font->tf_CharData + y*font->tf_Modulo;
            UWORD bits = 0;
            for (int x=0; x<8; x++) {
                int bit = (loc>>16)+x;
                if (row[bit/8] & (128>>(bit%8)))
                    bits |= 0x8000 >> (x*width/8);
            }
            glyphs[ch*8+y] = bits;
        }
    }
}

static void paint(struct Window *w, BOOL force)
{
    const UBYTE *cells = core_cells();
    int cursor = active ? core_cursor() : -1;
    struct RastPort *rp = w->RPort;
    SetDrMd(rp,JAM2);
    for (int i=0; i<2000; i++) {
        UBYTE ch = cells[2*i], attr = cells[2*i+1];
        if (!force && previous[2*i]==ch && previous[2*i+1]==attr &&
            (i==cursor)==(i==old_cursor)) continue;
        previous[2*i] = ch;
        previous[2*i+1] = attr;
        int fg = attr&15, bg = (attr>>4)&7;
        int mask = (1<<w->WScreen->BitMap.Depth)-1;
        fg &= mask;
        bg &= mask;
        if (fg==bg && (attr&15)!=((attr>>4)&7)) fg ^= 1;
        SetAPen(rp,i==cursor ? bg : fg);
        SetBPen(rp,i==cursor ? fg : bg);
        BltTemplate((PLANEPTR)(glyphs+8*ch),0,2,rp,
            w->BorderLeft+i%80*width,w->BorderTop+i/80*8,width,8);
    }
    old_cursor = cursor;
}

static void keyboard(UWORD raw)
{
    static const UBYTE scan[128] = {
        41,2,3,4,5,6,7,8,9,10,11,12,13,43,0,82,
        16,17,18,19,20,21,22,23,24,25,26,27,0,79,80,81,
        30,31,32,33,34,35,36,37,38,39,40,0,0,75,76,77,
        0,44,45,46,47,48,49,50,51,52,53,0,83,71,72,73,
        57,14,15,28,28,1,83,0,0,0,74,0,72,80,77,75,
        59,60,61,62,63,64,65,66,67,68,0,0,53,55,78,0,
        42,54,58,29,56,56
    };
    UBYTE key = scan[raw&127];
    if (key) core_key(key | (raw&128));
}

static void run(struct Window *w)
{
    ULONG seconds, micros, last;
    CurrentTime(&seconds,&micros);
    last = seconds*1000000UL + micros;
    active = (w->Flags & WFLG_WINDOWACTIVE)!=0;
    paint(w,TRUE);
    for (;;) {
        struct IntuiMessage *msg;
        while ((msg=(struct IntuiMessage *)GetMsg(w->UserPort))) {
            ULONG type = msg->Class;
            UWORD code = msg->Code;
            ReplyMsg((struct Message *)msg);
            if (type==IDCMP_CLOSEWINDOW) return;
            if (type==IDCMP_ACTIVEWINDOW) active=TRUE;
            if (type==IDCMP_INACTIVEWINDOW) {
                active=FALSE;
                core_key(0xaa);
                core_key(0xb6);
            }
            if (active && type==IDCMP_RAWKEY) keyboard(code);
            if (type==IDCMP_REFRESHWINDOW) {
                BeginRefresh(w);
                paint(w,TRUE);
                EndRefresh(w,TRUE);
            }
        }
        core_step(2048);
        CurrentTime(&seconds,&micros);
        ULONG now = seconds*1000000UL + micros;
        ULONG elapsed = now-last;
        if (elapsed>=20000) {
            core_tick(elapsed>1000000 ? 1000000 : elapsed);
            paint(w,FALSE);
            last=now;
        }
    }
}

static void error_message(const char *message)
{
    struct EasyStruct request = { sizeof(request),0,(STRPTR)"Pictask",(STRPTR)message,(STRPTR)"OK" };
    EasyRequest(NULL,&request,NULL);
}

int main(int argc, char **argv)
{
    char path[512] = "PROGDIR:dos.img";
    if (argc>1) {
        if (strlen(argv[1])>=sizeof path) return 20;
        strcpy(path,argv[1]);
    } else {
        FILE *config = fopen("PROGDIR:Pictask.cfg","r");
        if (config) {
            if (fgets(path,sizeof path,config)) path[strcspn(path,"\r\n")] = 0;
            fclose(config);
        }
    }
    int result = 20;
    UBYTE *ram = AllocMem(RAM_SIZE,MEMF_FAST|MEMF_CLEAR);
    if (!ram) {
        error_message("Pictask needs 4 MiB of contiguous Fast RAM.");
        return 20;
    }
    if (!core_init(ram,path)) {
        error_message("Cannot start DOS. Check the 1.44 MB boot floppy image and available RAM.");
        goto done;
    }
    struct TextAttr attr = { (STRPTR)"topaz.font",8,FS_NORMAL,FPF_ROMFONT };
    struct TextFont *font = OpenFont(&attr);
    glyphs = AllocMem(4096,MEMF_CHIP|MEMF_CLEAR);
    struct Screen *screen = LockPubScreen("Workbench");
    if (font && font->tf_YSize==8 && font->tf_XSize==8 && glyphs && screen) {
        width = (screen->Width-16)/80;
        if (width>8) width=8;
        if (width>=4 && screen->Height>=220) {
            prepare_font(font);
            struct Window *w = OpenWindowTags(NULL,
                WA_PubScreen,screen, WA_Title,"Pictask",
                WA_InnerWidth,width*80, WA_InnerHeight,200,
                WA_Flags,WFLG_DRAGBAR | WFLG_DEPTHGADGET | WFLG_CLOSEGADGET |
                         WFLG_ACTIVATE | WFLG_SMART_REFRESH,
                WA_IDCMP,IDCMP_CLOSEWINDOW | IDCMP_RAWKEY | IDCMP_REFRESHWINDOW |
                         IDCMP_ACTIVEWINDOW | IDCMP_INACTIVEWINDOW,
                TAG_DONE);
            UnlockPubScreen(NULL,screen);
            screen=NULL;
            if (w) {
                run(w);
                CloseWindow(w);
                result=0;
            }
        }
    }
    if (screen) UnlockPubScreen(NULL,screen);
    if (glyphs) { WaitBlit(); FreeMem(glyphs,4096); }
    if (font) CloseFont(font);
    if (result) error_message("Cannot open the text window. Check Workbench size and Chip RAM.");
done:
    core_done();
    FreeMem(ram,RAM_SIZE);
    return result;
}
