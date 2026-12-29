CC68 = .sdk/bin/m68k-amigaos-gcc
FLAGS68 = -m68020 -noixemul -Os -DNDEBUG
HEADERS = src/core.h src/tiny386/i386.h src/tiny386/i386ins.def src/tiny386/simd.inc

build/Pictask: src/main.c src/core.c $(HEADERS) build/i386.o
	$(CC68) $(FLAGS68) -Wall -Wextra -Werror -s -o $@ src/main.c src/core.c build/i386.o

build/i386.o: src/tiny386/i386.c $(HEADERS) $(CC68)
	mkdir -p build
	$(CC68) $(FLAGS68) -c $< -o $@

$(CC68):
	sh tools/sdk.sh

build/host-i386.o: src/tiny386/i386.c $(HEADERS)
	mkdir -p build
	$(CC) -O1 -c $< -o $@

build/boot build/input: build/%: tests/%.c src/core.c $(HEADERS) build/host-i386.o
	mkdir -p build
	$(CC) -O1 -Isrc $< src/core.c build/host-i386.o -o $@

.PHONY: test
test: build/boot build/input
	build/boot "$(IMAGE)"
	build/input "$(IMAGE)"

.PHONY: package
package: build/Pictask package/Pictask.cfg package/ReadMe THIRD_PARTY.md tools/icon.py
	mkdir -p build/package
	cp build/Pictask package/Pictask.cfg package/ReadMe THIRD_PARTY.md build/package/
	python3 tools/icon.py build/package/Pictask.info
