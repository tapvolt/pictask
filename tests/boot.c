#include "core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char screen[2001];

static void expect(const char *needle)
{
    for (int i=0; i<40000; i++) {
        core_step(2000);
        core_tick(1000);
        if (i%100) continue;
        for (int j=0; j<2000; j++) screen[j] = core_cells()[2*j];
        if (strstr(screen,needle)) {
            puts(needle);
            return;
        }
    }
    for (int line=0; line<25; line++) fprintf(stderr,"%.80s\n",screen+80*line);
    fprintf(stderr,"Missing %s\n",needle);
    exit(1);
}

static void press(unsigned code)
{
    core_key(code);
    core_key(code|128);
}

int main(int argc, char **argv)
{
    uint8_t *ram = calloc(1,RAM_SIZE);
    if (argc != 2 || !ram || !core_init(ram,argv[1])) return 1;
    expect("Select from Menu");
    press(28);
    expect("Do you want to proceed");
    press(49); // N
    press(28);
    expect("A:\\>");
    press(47); press(18); press(19); press(28); // VER
    expect("A:\\>ver");
    expect("FreeCom version");
    press(32); press(23); press(19); press(28); // DIR
    expect("KERNEL   SYS");
    expect("bytes free");
    press(46); press(38); press(31); press(28); // CLS
    expect("A:\\> ");
    for (int i=0; i<100; i++) core_step(2000);
    if (core_cursor()!=4 || memcmp(core_cells(),"A\007:\007\\\007>\007",8)) return 2;
    for (int i=4;i<2000;i++) if (core_cells()[2*i]!=' ') return 3;
    core_done();
    free(ram);
    puts("CLS passed");
    return 0;
}
