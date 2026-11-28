# Filmation Engine — development roadmap

## Current baseline

- Standalone C implementation for ZX Spectrum 48K/128K.
- Isometric projection and ULA bitmap plotting.
- Bresenham line drawing and filled isometric block faces.
- ULA attribute-cell writes using each room cell's ink/paper values.
- Room grid rendered in diagonal `x+y` order.
- Masked bitmap sprite blitting and approximate sprite ordering.
- 3D AABB intersection and simple room-height collision query.

## Known limitations

- The solid-block renderer is a first visual pass: it fills monochrome pixel faces and assigns one ink/paper pair across the block footprint. Adjacent blocks can overwrite shared 8x8 ULA attribute cells.
- The current painter order is still the simple `x+y` heuristic; complex intersections and sprite/block occlusion need a more complete depth model.
- Sprite blitting is pixel-oriented and intentionally favors clarity over speed.
- The demo is static; keyboard control and moving actors are not implemented yet.
- Verify the new rendering on Fuse or real Spectrum hardware, especially attribute boundaries, clipping, and visual overlap.

## Next milestones

1. Verify the filled-block renderer and ULA attributes in a Spectrum emulator.
2. Add a stable depth/occlusion model for blocks and sprites.
3. Optimize masked sprites, clipping, and dirty-region updates for Z80.
4. Add a controllable demo with keyboard input and 48K/128K memory profiles.

## Source independence

The implementation is a clean standalone project. No source code from the Knight Lore engine repository is included or ported.
