#include "fzx.h"

void fzx_room_init(FZX_Room *r, fzx_u8 w, fzx_u8 h) {
    fzx_u8 x, y;

    if (w > FZX_ROOM_MAX_W) w = FZX_ROOM_MAX_W;
    if (h > FZX_ROOM_MAX_H) h = FZX_ROOM_MAX_H;

    r->width = w;
    r->height = h;

    for (y = 0; y < FZX_ROOM_MAX_H; ++y) {
        for (x = 0; x < FZX_ROOM_MAX_W; ++x) {
            r->cells[y][x].type = FZX_CELL_EMPTY;
            r->cells[y][x].height = 0;
            r->cells[y][x].ink = 7;
            r->cells[y][x].paper = 0;
        }
    }
}

void fzx_room_set(FZX_Room *r, fzx_u8 x, fzx_u8 y, fzx_u8 t,
                  fzx_u8 h, fzx_u8 ink, fzx_u8 paper) {
    FZX_Cell *c;

    if (x >= r->width || y >= r->height) return;

    c = &r->cells[y][x];
    c->type = t;
    c->height = h;
    c->ink = ink & 7;
    c->paper = paper & 7;
}

void fzx_room_draw(const FZX_Room *r) {
    fzx_u8 d, x, y;
    FZX_Vec3 p;
    const FZX_Cell *c;

    if (r->width == 0 || r->height == 0) return;

    for (d = 0; d < r->width + r->height - 1; ++d) {
        for (y = 0; y < r->height; ++y) {
            for (x = 0; x < r->width; ++x) {
                if ((fzx_u8)(x + y) != d) continue;

                c = &r->cells[y][x];
                if (c->type == FZX_CELL_EMPTY) continue;

                p.x = x;
                p.y = y;
                p.z = 0;
                fzx_draw_block_color(p, c->height, c->ink, c->paper);
            }
        }
    }
}
