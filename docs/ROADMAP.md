# Filmation Engine — development roadmap

## Current baseline

- Standalone C implementation for ZX Spectrum 48K/128K.
- Isometric projection and ULA bitmap plotting.
- Bresenham line drawing and wireframe block outlines.
- Small room grid with diagonal `x+y` traversal.
- Masked bitmap sprite blitting and approximate sprite ordering.
- 3D AABB intersection and simple room-height collision query.

## Known limitations

- Blocks are wireframe outlines; solid faces and occlusion are not implemented.
- Cell `ink`/`paper` values are stored but not yet mapped to ULA attribute cells.
- Sprite blitting is pixel-oriented and intentionally favors clarity over speed.
- Sorting by `x+y` is only an initial painter-order heuristic; intersecting objects need a more complete ordering strategy.
- The target build and visual output still need verification with z88dk and a Spectrum emulator or machine.

## Next milestones

1. Establish repeatable host-side logic tests and a reproducible z88dk build.
2. Implement ULA attribute mapping and solid block faces.
3. Add a stable depth/occlusion model for blocks and sprites.
4. Optimize masked sprites, clipping, and dirty-region updates for Z80.
5. Add a controllable demo with keyboard input and 48K/128K memory profiles.

## Source independence

The implementation is a clean standalone project. No source code from the Knight Lore engine repository is included or ported.
