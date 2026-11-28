#ifndef FZX_H
#define FZX_H
typedef signed int fzx_i16; typedef unsigned int fzx_u16; typedef unsigned char fzx_u8;
#define FZX_ROOM_MAX_W 10
#define FZX_ROOM_MAX_H 10
#define FZX_SPRITE_MAX 8
#define FZX_CELL_EMPTY 0
#define FZX_CELL_BLOCK 1
#define FZX_CELL_PLATFORM 2
#define FZX_INK_WHITE 7
#define FZX_INK_BLACK 0
typedef struct { fzx_i16 x,y,z; } FZX_Vec3;
typedef struct { fzx_i16 x,y; } FZX_Point2;
typedef struct { FZX_Vec3 pos,size; } FZX_Box3;
typedef struct { fzx_u8 type,height,ink,paper; } FZX_Cell;
typedef struct { fzx_u8 width,height; FZX_Cell cells[FZX_ROOM_MAX_H][FZX_ROOM_MAX_W]; } FZX_Room;
/* Row-major MSB-first. Mask bit 1 preserves destination. */
typedef struct { fzx_u8 width,height; const fzx_u8 *pixels,*mask; } FZX_Bitmap;
typedef struct { FZX_Vec3 pos; const FZX_Bitmap *bitmap; fzx_u8 enabled; } FZX_Sprite;
void fzx_init(void); void fzx_clear(fzx_u8 ink,fzx_u8 paper);
void fzx_set_origin(fzx_i16 x,fzx_i16 y); FZX_Point2 fzx_project(FZX_Vec3 p);
void fzx_plot(fzx_i16 x,fzx_i16 y,fzx_u8 set);
void fzx_line(fzx_i16 x0,fzx_i16 y0,fzx_i16 x1,fzx_i16 y1);
void fzx_attr_set(fzx_i16 x,fzx_i16 y,fzx_u8 ink,fzx_u8 paper);
void fzx_draw_block(FZX_Vec3 pos,fzx_u8 height);
void fzx_draw_block_color(FZX_Vec3 pos,fzx_u8 height,fzx_u8 ink,fzx_u8 paper);
void fzx_room_init(FZX_Room *r,fzx_u8 w,fzx_u8 h);
void fzx_room_set(FZX_Room *r,fzx_u8 x,fzx_u8 y,fzx_u8 type,fzx_u8 height,fzx_u8 ink,fzx_u8 paper);
void fzx_room_draw(const FZX_Room *r);
void fzx_sprite_draw(const FZX_Sprite *s); void fzx_sprites_draw(FZX_Sprite *s,fzx_u8 n);
fzx_u8 fzx_box_intersects(FZX_Box3 a,FZX_Box3 b);
fzx_u8 fzx_room_is_solid(const FZX_Room *r,fzx_i16 x,fzx_i16 y,fzx_i16 z);
#endif
