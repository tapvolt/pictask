Set CROSS to the local m68k Linux toolchain root.

## a8eb0d5

Extract git archive a8eb0d5 into a fresh temporary directory. Copy endian.c there.
Build each of tests/boot.c and endian.c with -Isrc -O1 src/core.c src/tiny386/i386.c
using gcc and $CROSS/usr/bin/m68k-linux-gnu-gcc-13 --sysroot=$CROSS -static
with LD_LIBRARY_PATH=$CROSS/usr/lib/x86_64-linux-gnu.
Run native directly and big endian via $CROSS/usr/bin/qemu-m68k-static.
Use an empty scratch directory because endian.c creates probe.img.
Both probes exited 0 with PASS odd LE32 store/load, AL/AH, INT13 sector 2 odd buffer.
Both boot tests exited 0 with identical native.log and big.log (VER DIR CLS).
Existing GCC warning for ignored freopen return at i386.c:5420.

Boot argument 144m/x86BOOT.img from ibiblio FreeDOS 1.4 Floppy Edition
SHA256 552f7cbb0625960c050a3e682a4d2121cc2ffdfa9dc9d592ccd49edf179333dc.
QEMU i386 8.2.2 read-only floppy, no hard disk, Enter at language menu
reached FreeCom 0.86 proceed prompt.
Audio module missing libasound.so.2.

## Pending Amiga acceptance

Record revision, binary and disk hashes, OS version, CPU and free memory.
Use OS3.1 PAL AGA native Workbench RTG disabled. Transfer binary and disk
in binary mode to a scratch volume and check hashes after transfer.
Launch from Shell and Workbench, drag, depth cycle, cover and uncover,
verify redraw and keyboard focus by typing in Shell while inactive.
Boot, decline installation, run VER and DIR, check scrolling, correct a typo
with Backspace and CLS to clean prompt. Close and verify Shell returns.
Repeat with absent and malformed scratch images and record errors.
Relaunch three times recording Avail before and after each close, check
for persistent loss, stale windows and locked files. Save screenshots and
repeat on hardware recording machine and transfer method separately.
