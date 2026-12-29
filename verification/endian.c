#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    unsigned char *ram = calloc(1, RAM_SIZE);
    FILE *disk = fopen("probe.img", "wb");
    const unsigned char code[] = {
        0x31,0xc0, 0x8e,0xd8, 0x8e,0xc0, // DS = ES = 0
        0x66,0xb8,0x12,0x34,0x56,0x78, // EAX
        0x66,0xa3,0x01,0x09, // odd store
        0x31,0xc0, 0x66,0xa1,0x01,0x09, // reload
        0xa2,0x05,0x09, 0x88,0x26,0x06,0x09, // AL, AH
        0xbb,0x01,0x10, 0xb8,1,2, 0xb9,2,0, 0x31,0xd2,
        0xcd,0x13, 0xeb,0xfe // sector 2 to 1001h
    };
    if (!ram || !disk) return 1;
    fwrite(code,1,sizeof code,disk);
    fseek(disk,510,SEEK_SET);
    fputc(0x55,disk);
    fputc(0xaa,disk);
    for (int i=0;i<512;i++) fputc(i&255,disk);
    fseek(disk,1474559,SEEK_SET);
    fputc(0,disk);
    if (fclose(disk) || !core_init(ram,"probe.img")) return 2;
    core_step(10000);
    if (memcmp(ram+0x901,"\x12\x34\x56\x78\x12\x34",6)) return 3;
    for (int i=0;i<512;i++)
        if (ram[0x1001+i] != (i&255)) return 4;
    core_done();
    free(ram);
    puts("PASS odd LE32 store/load, AL/AH, INT13 sector 2 odd buffer");
    return 0;
}
