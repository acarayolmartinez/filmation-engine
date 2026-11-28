ZCC ?= zcc
CC ?= cc
CFLAGS = -vn -O2 -clib=sdcc_iy -startup=31 -Iinclude
SOURCES = src/fzx_core.c src/fzx_video.c src/fzx_room.c src/fzx_sprite.c src/fzx_collision.c examples/demo.c
OUT = build/fzx_demo
.PHONY: all clean test
all: $(OUT).tap
$(OUT).tap: $(SOURCES) include/fzx.h
	mkdir -p build
	$(ZCC) +zx $(CFLAGS) -o $(OUT) $(SOURCES) -create-app
test: tests/test_logic.c src/fzx_core.c src/fzx_video.c src/fzx_collision.c src/fzx_room.c include/fzx.h
	mkdir -p build
	$(CC) -std=c89 -Wall -Wextra -Iinclude -o build/test_logic tests/test_logic.c src/fzx_core.c src/fzx_video.c src/fzx_collision.c src/fzx_room.c
	./build/test_logic
clean:
	rm -rf build
