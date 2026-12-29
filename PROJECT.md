# Pictask • DOS on Workbench

Milestone 1 in progress. Local main, separate from ALUDE. GitHub tapvolt/pictask.
Ubuntu 24.04 x86-64. Run make (AmigaPorts GCC 16.2-rc29, project-local
SDK with archive checksum in tools/sdk.sh). Initial build/Pictask is a
window probe. Copy to Workbench and run from Shell, drag then close.
Tester to rebuild independently. Native PAL 640×256 AGA with RTG disabled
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
Evaluate portable path and BIOS services with 4 MiB guest RAM.
Next gate is independent window verification and desktop disk boot.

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
Next task is independent package rebuild followed by AGA acceptance.
