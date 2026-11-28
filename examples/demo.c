#include "fzx.h"
static FZX_Room room;
void main(void){
 fzx_u8 x,y;fzx_init();fzx_set_origin(128,64);fzx_room_init(&room,8,6);
 for(x=0;x<8;++x){fzx_room_set(&room,x,0,FZX_CELL_BLOCK,1,6,1);fzx_room_set(&room,x,5,FZX_CELL_BLOCK,1,6,1);}
 for(y=1;y<5;++y){fzx_room_set(&room,0,y,FZX_CELL_BLOCK,1,6,1);fzx_room_set(&room,7,y,FZX_CELL_BLOCK,1,6,1);}
 fzx_room_set(&room,3,2,FZX_CELL_PLATFORM,2,2,1);fzx_room_set(&room,4,3,FZX_CELL_PLATFORM,1,4,1);
 fzx_room_draw(&room);for(;;){}
}
