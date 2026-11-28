#include "fzx.h"

static fzx_i16 ox = 128;
static fzx_i16 oy = 40;

void fzx_init(void) {
    fzx_clear(FZX_INK_WHITE, FZX_INK_BLACK);
}

void fzx_clear(fzx_u8 ink, fzx_u8 paper) {
    fzx_u16 i;
    fzx_u8 a;
    fzx_u8 *b;
    fzx_u8 *at;

    a = (fzx_u8)(((paper & 7) << 3) | (ink & 7));
    b = (fzx_u8 *)0x4000;
    at = (fzx_u8 *)0x5800;

    for (i = 0; i < 6144; ++i) {
        b[i] = 0;
    }
    for (i = 0; i < 768; ++i) {
        at[i] = a;
    }
}

void fzx_set_origin(fzx_i16 x, fzx_i16 y) {
    ox = x;
    oy = y;
}

FZX_Point2 fzx_project(FZX_Vec3 p) {
    FZX_Point2 q;

    q.x = ox + (p.x - p.y) * 8;
    q.y = oy + (p.x + p.y) * 4 - p.z * 8;
    return q;
}
