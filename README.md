# Pictask

A 68k Workbench application that interprets a 386 PC with 4 MiB of RAM,
a read-only 1.44 MB floppy and an 80×25 text window. Tiny386 executes
the boot sector at 0000:7C00. The project supplies BIOS services for
disk reads, text, keyboard and timing. DOS and its commands come from disk.

**Experimental.** FreeDOS passed desktop and big-endian m68k Linux checks.
AmigaOS runtime and MS-DOS 6.22 on PiStorm are pending.

## Build and install

On Ubuntu 24.04 x86-64 with make, curl, sha256sum, tar, xz, Python 3
and GCC, run `make package`. The build downloads the pinned AmigaPorts
toolchain. Transfer the contents of build/package together, retaining
the .info file. See [installation steps](package/ReadMe).

## Reproduce the boot test

Extract 144m/x86BOOT.img from the FreeDOS 1.4 Floppy Edition into
private/ and run `make test IMAGE=private/x86BOOT.img`.
The harness sends scan codes to decline installation and run VER, DIR
and CLS. It checks the guest text buffer and cursor. This script expects
the FreeDOS menu. For MS-DOS use a bootable 1.44 MB image as dos.img
beside the Amiga program and run the checks manually.

[Project record](PROJECT.md) · [Tester report](verification/results.md) · [Checklist](verification/README.md) ·
[Tiny386 licence](THIRD_PARTY.md)
