#include "core.h"
#include <stdio.h>
#include <stdlib.h>

static int check(const uint8_t *ram, unsigned offset, uint8_t ascii, uint8_t scan)
{
    return ram[offset]==ascii && ram[offset+1]==scan;
}

int main(int argc, char **argv)
{
    uint8_t *ram = calloc(1,RAM_SIZE);
    if (argc!=2 || !ram || !core_init(ram,argv[1])) return 1;
    core_key(42);
    core_key(54);
    core_key(0xaa);
    core_key(30);
    core_key(0x9e);
    core_key(0xb6);
    core_key(30);
    core_key(14);
    core_key(0x8e);
    if (ram[0x417]!=0 || ram[0x41c]!=0x24 ||
        !check(ram,0x41e,'A',30) || !check(ram,0x420,'a',30) ||
        !check(ram,0x422,8,14)) return 2;
    for (int i=0;i<20;i++) core_key(30);
    if (ram[0x41c]!=0x3c) return 3;
    core_tick(54924);
    if (ram[0x46c]) return 4;
    core_tick(1);
    if (ram[0x46c]!=1) return 5;
    core_done();
    free(ram);
    puts("Shift, releases, Backspace, buffer limit and BIOS tick passed");
    return 0;
}
