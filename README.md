# Filmation Engine (FZX)

Standalone isometric graphics engine/library for ZX Spectrum 48K and 128K, written in C for z88dk. This is an independent implementation; it does not reuse source code from `knightlore-engine`.

## Build for ZX Spectrum

Install and configure z88dk, then run:

```sh
make clean
make
```

The intended output is `build/fzx_demo.tap`. Load it in a ZX Spectrum emulator (for example Fuse) to inspect the room rendering. The current build has not been visually certified on emulator or hardware.

## Host-side logic tests

With a standard C compiler:

```sh
make test
```

This runs tests for AABB collision and room-height collision queries. These tests do not emulate the Spectrum video hardware.

## Modules

- `include/fzx.h` — public types and API
- `src/fzx_core.c` — initialization and isometric projection
- `src/fzx_video.c` — ULA bitmap plotting, lines, attributes, and filled isometric blocks
- `src/fzx_room.c` — room grid, cell colors, and diagonal traversal
- `src/fzx_sprite.c` — masked bitmap sprites
- `src/fzx_collision.c` — AABB and room collision queries
- `examples/demo.c` — static room demonstration
- `tests/test_logic.c` — host-side logic tests

## Projection

```text
screen_x = origin_x + (x-y)*8
screen_y = origin_y + (x+y)*4 - z*8
```

The video backend uses the Spectrum ULA bitmap at `0x4000` and attributes at `0x5800`. It does not depend on 128K-only paging. Room cells now pass their ink/paper values to the block renderer; because ULA attributes cover 8x8 pixel cells, adjacent blocks may share and overwrite attribute cells.

See [docs/ROADMAP.md](docs/ROADMAP.md) for known limitations and the next milestones.
