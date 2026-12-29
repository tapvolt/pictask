Clean git archive builds, Linux x86_64. c4179e9 make and 5964eca make package
passed. Both produced 162828-byte AmigaOS loadseg executable SHA256
d70972225201f4895df28ec9b0c0b3981b719523521eac83d28cbb381598a8be.
Static inspection found dos, graphics, intuition and utility library strings,
no ixemul string. Requires 68020, 4 MiB contiguous Fast RAM, 4096 bytes Chip
for glyphs, topaz.font 8 and Workbench at least 336x220. Config PROGDIR:dos.img
matches default. FAIL icon DiskObject byte 48 is 1 (disk), expected 3 (tool).
file identifies Amiga Workbench disk icon. Workbench launch unverified.

make test IMAGE=144m/x86BOOT.img passed c4179e9 and 5964eca matching native.log.
c4179e9 static m68k GCC13 -O1 qemu-m68k-static passed boot and endian.c.
14ab208 make test also passed Shift, releases, Backspace, buffer limit and tick.
Existing ignored freopen warning i386.c:5420.
Blocked pending authorized OS3.1 AGA environment and hardware transfer target:
all Amiga checklist cases in README including Shell and icon startup, window
controls, display, focus, scrolling, invalid media, relaunch and leaks.

## e5b4b0a icon retest PASS

Isolated git archive with previously installed 5964eca SDK, make package passed.
file build/package/Pictask.info identified Amiga Workbench tool icon.
od -An -tu1 -j48 -N2 build/package/Pictask.info returned 3 0 (WBTOOL).
Icon SHA256 7b414f93a03f25a19e21e75b866b97a3eac496e2ddb25571ec09e93ac732f70f.
Other four package hashes match 5964eca-hashes.log. This resolves the static
type failure. Workbench double-click still requires runtime verification.

Fresh e5b4b0a archive regression PASS. Native make test IMAGE=144m/x86BOOT.img
and native verification/endian.c linked with src/core.c and build/host-i386.o
exited zero. Static m68k Linux GCC 13 -O1 -Isrc builds of tests/boot.c,
tests/input.c and verification/endian.c with src/core.c and src/tiny386/i386.c
under qemu-m68k-static all exited zero. FreeDOS VER DIR CLS, Shift, releases,
Backspace, buffer limit, BIOS tick, odd LE32 load/store, AL/AH and sector 2
transfer passed. GCC still warned about ignored freopen result.
