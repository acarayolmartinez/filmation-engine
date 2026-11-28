# Filmation Engine (FZX)

Standalone isometric graphics library for ZX Spectrum 48K/128K. Clean implementation; no source from `knightlore-engine` is reused.

Build with z88dk: `make` (expects `build/fzx_demo.tap`).

Modules: `include/fzx.h`, `src/fzx_core.c`, `src/fzx_video.c`, `src/fzx_room.c`, `src/fzx_sprite.c`, `src/fzx_collision.c`, `examples/demo.c`.

Projection: `screen_x=origin_x+(x-y)*8`; `screen_y=origin_y+(x+y)*4-z*8`.
The baseline uses ULA bitmap 0x4000 and attributes 0x5800, with no 128K-only paging.
