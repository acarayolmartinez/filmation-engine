#include <assert.h>
#include <stdio.h>
#include "fzx.h"

int main(void)
{
    FZX_Box3 a, b;
    FZX_Room room;

    a.pos.x = 0; a.pos.y = 0; a.pos.z = 0;
    a.size.x = 2; a.size.y = 2; a.size.z = 2;
    b.pos.x = 1; b.pos.y = 1; b.pos.z = 1;
    b.size.x = 2; b.size.y = 2; b.size.z = 2;
    assert(fzx_box_intersects(a, b) == 1);

    b.pos.x = 2; b.pos.y = 0; b.pos.z = 0;
    assert(fzx_box_intersects(a, b) == 0);

    fzx_room_init(&room, 4, 3);
    assert(fzx_room_is_solid(&room, 1, 1, 0) == 0);
    fzx_room_set(&room, 1, 1, FZX_CELL_BLOCK, 2, 7, 0);
    assert(fzx_room_is_solid(&room, 1, 1, 0) == 1);
    assert(fzx_room_is_solid(&room, 1, 1, 1) == 1);
    assert(fzx_room_is_solid(&room, 1, 1, 2) == 0);
    assert(fzx_room_is_solid(&room, -1, 1, 0) == 1);
    assert(fzx_room_is_solid(&room, 4, 1, 0) == 1);

    fzx_room_set(&room, 2, 1, FZX_CELL_PLATFORM, 1, 6, 0);
    assert(fzx_room_is_solid(&room, 2, 1, 0) == 1);
    assert(fzx_room_is_solid(&room, 2, 1, 1) == 0);

    puts("FZX logic tests: OK");
    return 0;
}
