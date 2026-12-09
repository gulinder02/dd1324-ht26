CC ?= cc
CFLAGS ?= -Wall -Wextra -O2

.PHONY: all clean target zipper viewer

all: zipper viewer
target: zipper viewer

zipper: zipper/zipper

viewer: viewer/viewer

zipper/zipper: zipper/zipper.c
	$(CC) $(CFLAGS) -o $@ $<

viewer/viewer: viewer/viewer.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f zipper/zipper viewer/viewer
