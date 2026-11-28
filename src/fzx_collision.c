#include "fzx.h"

fzx_u8 fzx_box_intersects(FZX_Box3 a, FZX_Box3 b)
{
    if (a.pos.x + a.size.x <= b.pos.x || b.pos.x + b.size.x <= a.pos.x)
        return 0;
    if (a.pos.y + a.size.y <= b.pos.y || b.pos.y + b.size.y <= a.pos.y)
        return 0;
    if (a.pos.z + a.size.z <= b.pos.z || b.pos.z + b.size.z <= a.pos.z)
        return 0;
    return 1;
}

fzx_u8 fzx_room_is_solid(const FZX_Room *r, fzx_i16 x, fzx_i16 y, fzx_i16 z)
{
    const FZX_Cell *c;

    if (x < 0 || y < 0 || x >= r->width || y >= r->height)
        return 1;

    c = &r->cells[y][x];
    if (c->type == FZX_CELL_EMPTY)
        return 0;

    return z < (fzx_i16)c->height;
}
