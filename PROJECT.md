# Pictask • DOS on Workbench

Milestone 1 in progress. Local main, separate from ALUDE. GitHub tapvolt/pictask.
Ubuntu 24.04 x86-64. Run make (AmigaPorts GCC 16.2-rc29, project-local
SDK with archive checksum in tools/sdk.sh). At 3f22f2a build/Pictask was a
window probe. Copy to Workbench and run from Shell, drag then close.
Native PAL 640×256 AGA with RTG disabled
requires private/kick31.rom (A1200) and private/workbench.adf or HDF.
Supply a bootable 1.44 MB MS-DOS 6.22 floppy as private/dos.img.
Keep original media outside distribution. Physical A1200 access, Pi model,
Emu68 version, RGB and transfer route pending.

## Core selection

Inspected https://github.com/hchunhui/tiny386 at
10003c36b948662e5851cff5ca448aaeea78c207 (BSD three-clause, see LICENSE).
Full PC needs SeaBIOS and VGA BIOS, uses IDE, and includes devices beyond
scope. Default i386.c I386_OPT1 overlays register bytes and uses native
word loads. Packed alignment alone still reverses bytes on m68k.

### Window probe 3f22f2a

Developer and tester independently produced identical Amiga Hunk executables
(SHA256 0bfd31e706e286712b8b7c4c653f3ef0e0c4ad3f322fc5946ec2f76db7ebea88).
Rebuild with git archive 3f22f2a extracted to a clean directory and make.
FS-UAE 3.1.66 inventory has only A500 Kickstart 1.3. AGA launch pending.
Tester validated the m68k Linux runner with a return-code probe.
Selected Tiny386 interpreter with project BIOS services. See THIRD_PARTY.md.

### Interpreter a8eb0d5 and Workbench integration c4179e9

Tester rebuilt from archived core sources. FreeDOS 1.4 x86BOOT.img passed
VER, DIR and CLS on x86-64 Ubuntu and static m68k Linux under QEMU.
Identical output plus unaligned data, AL/AH and INT 13h checks in
[verification](verification/README.md). Reproduce with
`make test IMAGE=private/x86BOOT.img` on the integrated tree.
Use plain make for the 68020 Amiga executable. FreeDOS test automation
depends on this particular menu. Supply MS-DOS separately for manual testing.

### Transfer package 5964eca

The tester rebuilt the five files with make package. All hashes match
the local package (verification/5964eca-hashes.log). Revision 14ab208
adds host keyboard and timer regression tests with identical Amiga sources.
The initial package failed static icon review (disk type 1 instead of tool type 3).
See package/ReadMe for launch instructions. Keep private media separate.

Next task is PAL AGA verification using the checklist in verification/README.md,
then the real A1200 with PiStorm32-Lite, 2 MB Chip and 128 MB Fast RAM.
Record boot time, VER, DIR against the source listing, RGB photograph,
keyboard focus, clean shutdown and original image hash before acceptance.
No Amiga runtime or physical boot timing has been measured.

### Workbench tool correction e5b4b0a

Replaced the disk icon type with WBTOOL. Recreate the transfer drawer with
make package. Local build/Pictask.zip contains exactly the executable, tool
icon, configuration, ReadMe and licence notice. Extract into a fresh drawer.
Static checks identify a tool icon. Workbench double-click is pending.
