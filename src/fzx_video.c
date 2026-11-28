#include "fzx.h"
static fzx_u16 addr(fzx_i16 y,fzx_i16 bx){return (fzx_u16)(0x4000+((y&0xC0)<<5)+((y&7)<<8)+((y&0x38)<<2)+bx);}
void fzx_plot(fzx_i16 x,fzx_i16 y,fzx_u8 set){
 fzx_u8 *p,bit;if(x<0||x>=256||y<0||y>=192)return;p=(fzx_u8*)addr(y,x>>3);bit=(fzx_u8)(0x80>>(x&7));
 if(set)*p|=bit;else *p&=(fzx_u8)~bit;
}
void fzx_line(fzx_i16 x0,fzx_i16 y0,fzx_i16 x1,fzx_i16 y1){
 fzx_i16 dx=(x1>=x0)?x1-x0:x0-x1,dy=(y1>=y0)?y1-y0:y0-y1;
 fzx_i16 sx=(x0<x1)?1:-1,sy=(y0<y1)?1:-1,e=dx-dy,t;
 for(;;){fzx_plot(x0,y0,1);if(x0==x1&&y0==y1)break;t=e*2;if(t>-dy){e-=dy;x0+=sx;}if(t<dx){e+=dx;y0+=sy;}}
}
static void diamond(fzx_i16 x,fzx_i16 y){fzx_line(x,y-4,x+8,y);fzx_line(x+8,y,x,y+4);fzx_line(x,y+4,x-8,y);fzx_line(x-8,y,x,y-4);}
void fzx_draw_block(FZX_Vec3 p,fzx_u8 h){
 FZX_Point2 q=fzx_project(p);fzx_i16 ty=q.y-(fzx_i16)h*8;diamond(q.x,ty);
 fzx_line(q.x,ty-4,q.x,q.y-4);fzx_line(q.x+8,ty,q.x+8,q.y);
 fzx_line(q.x,ty+4,q.x,q.y+4);fzx_line(q.x-8,ty,q.x-8,q.y);
 fzx_line(q.x,q.y+4,q.x+8,q.y);fzx_line(q.x,q.y+4,q.x-8,q.y);
}
