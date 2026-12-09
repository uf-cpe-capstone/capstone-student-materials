CC=wcl
AR=wlib
CFLAGS=-ml

drivers.lib: mouse.obj vga.obj
	$(AR) -n drivers +mouse.obj +vga.obj

mouse.obj: Mouse.cpp mouse.h
	$(CC) $(CFLAGS) -c mouse.cpp

vga.obj: Vga.cpp vga.h
	$(CC) $(CFLAGS) -c vga.cpp

clean:
	del mouse.obj vga.obj drivers.lib
