# Simple CubeSlammer top level Makefile

all: libcubeslammer demos

libcubeslammer:
	make -C src

demos:
	make -C demo

clean:
	make -C src clean
	make -C demo clean

