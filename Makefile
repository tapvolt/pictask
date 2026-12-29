build/Pictask: src/main.c .sdk/bin/m68k-amigaos-gcc
	mkdir -p build
	.sdk/bin/m68k-amigaos-gcc -m68000 -noixemul -Os -Wall -Wextra -Werror -s -o $@ $<

.sdk/bin/m68k-amigaos-gcc: tools/sdk.sh
	sh tools/sdk.sh
