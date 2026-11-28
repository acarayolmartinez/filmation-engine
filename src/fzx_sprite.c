#include "fzx.h"
void fzx_sprite_draw(const FZX_Sprite*s){
 const FZX_Bitmap*b;FZX_Point2 p;fzx_i16 l,t,r,c,stride,sx,sy;fzx_u8 bit,data,mask;
 if(!s->enabled||!s->bitmap)return;b=s->bitmap;if(!b->pixels||!b->mask)return;
 p=fzx_project(s->pos);l=p.x-(b->width>>1);t=p.y-b->height;stride=(b->width+7)>>3;
 for(r=0;r<b->height;++r)for(c=0;c<b->width;++c){fzx_u16 i=(fzx_u16)(r*stride+(c>>3));bit=(fzx_u8)(0x80>>(c&7));data=b->pixels[i];mask=b->mask[i];
 if(!(mask&bit)){sx=l+c;sy=t+r;if(sx>=0&&sx<256&&sy>=0&&sy<192)fzx_plot(sx,sy,(data&bit)?1:0);}}
}
void fzx_sprites_draw(FZX_Sprite*s,fzx_u8 n){
 fzx_u8 i,j;FZX_Sprite tmp;if(n>FZX_SPRITE_MAX)n=FZX_SPRITE_MAX;
 for(i=1;i<n;++i){tmp=s[i];j=i;while(j>0&&(s[j-1].pos.x+s[j-1].pos.y)>(tmp.pos.x+tmp.pos.y)){s[j]=s[j-1];--j;}s[j]=tmp;}
 for(i=0;i<n;++i)fzx_sprite_draw(&s[i]);
}
