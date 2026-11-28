ZCC ?= zcc
CFLAGS = -vn -O2 -clib=sdcc_iy -startup=31 -Iinclude
SOURCES = src/fzx_core.c src/fzx_video.c src/fzx_room.c src/fzx_sprite.c src/fzx_collision.c examples/demo.c
OUT = build/fzx_demo
.PHONY: all clean
all: $(OUT).tap
$(OUT).tap: $(SOURCES) include/fzx.h
	mkdir -p build
	$(ZCC) +zx $(CFLAGS) -o $(OUT) $(SOURCES) -create-app
clean:
	rm -rf build
