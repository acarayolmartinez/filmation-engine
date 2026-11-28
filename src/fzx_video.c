#include "fzx.h"

static fzx_u16 addr(fzx_i16 y, fzx_i16 bx) {
    return (fzx_u16)(0x4000 + ((y & 0xC0) << 5) +
                     ((y & 7) << 8) + ((y & 0x38) << 2) + bx);
}

void fzx_plot(fzx_i16 x, fzx_i16 y, fzx_u8 set) {
    fzx_u8 *p, bit;

    if (x < 0 || x >= 256 || y < 0 || y >= 192) return;
    p = (fzx_u8 *)addr(y, x >> 3);
    bit = (fzx_u8)(0x80 >> (x & 7));
    if (set) *p |= bit;
    else *p &= (fzx_u8)~bit;
}

void fzx_attr_set(fzx_i16 x, fzx_i16 y, fzx_u8 ink, fzx_u8 paper) {
    fzx_u8 *p;

    if (x < 0 || x >= 256 || y < 0 || y >= 192) return;
    p = (fzx_u8 *)(0x5800 + (y >> 3) * 32 + (x >> 3));
    *p = (fzx_u8)(((paper & 7) << 3) | (ink & 7));
}

void fzx_line(fzx_i16 x0, fzx_i16 y0, fzx_i16 x1, fzx_i16 y1) {
    fzx_i16 dx, dy, sx, sy, e, t;

    dx = (x1 >= x0) ? x1 - x0 : x0 - x1;
    dy = (y1 >= y0) ? y1 - y0 : y0 - y1;
    sx = (x0 < x1) ? 1 : -1;
    sy = (y0 < y1) ? 1 : -1;
    e = dx - dy;

    for (;;) {
        fzx_plot(x0, y0, 1);
        if (x0 == x1 && y0 == y1) break;
        t = e * 2;
        if (t > -dy) { e -= dy; x0 += sx; }
        if (t < dx) { e += dx; y0 += sy; }
    }
}

/* Fill a convex quadrilateral using integer scanlines. */
static void fill_quad(fzx_i16 x0, fzx_i16 y0,
                      fzx_i16 x1, fzx_i16 y1,
                      fzx_i16 x2, fzx_i16 y2,
                      fzx_i16 x3, fzx_i16 y3) {
    fzx_i16 xs[4], ys[4], hits[4];
    fzx_i16 ymin, ymax, y, i, j, count, a, b, swap;

    xs[0] = x0; xs[1] = x1; xs[2] = x2; xs[3] = x3;
    ys[0] = y0; ys[1] = y1; ys[2] = y2; ys[3] = y3;
    ymin = ymax = y0;
    for (i = 1; i < 4; ++i) {
        if (ys[i] < ymin) ymin = ys[i];
        if (ys[i] > ymax) ymax = ys[i];
    }

    if (ymin < 0) ymin = 0;
    if (ymax > 191) ymax = 191;

    for (y = ymin; y <= ymax; ++y) {
        count = 0;
        for (i = 0; i < 4; ++i) {
            j = (i == 3) ? 0 : i + 1;
            if ((ys[i] <= y && y < ys[j]) ||
                (ys[j] <= y && y < ys[i])) {
                a = xs[i] + ((y - ys[i]) * (xs[j] - xs[i])) /
                    (ys[j] - ys[i]);
                hits[count++] = a;
            }
        }
        if (count >= 2) {
            if (hits[0] > hits[1]) {
                swap = hits[0]; hits[0] = hits[1]; hits[1] = swap;
            }
            fzx_line(hits[0], y, hits[1], y);
        }
    }
}

static void diamond(fzx_i16 x, fzx_i16 y) {
    fzx_line(x, y - 4, x + 8, y);
    fzx_line(x + 8, y, x, y + 4);
    fzx_line(x, y + 4, x - 8, y);
    fzx_line(x - 8, y, x, y - 4);
}

void fzx_draw_block_color(FZX_Vec3 p, fzx_u8 h,
                          fzx_u8 ink, fzx_u8 paper) {
    FZX_Point2 q;
    fzx_i16 top, bottom, x, y;

    q = fzx_project(p);
    top = q.y - (fzx_i16)h * 8;
    bottom = q.y;

    /* Left and right vertical faces, then the top face. */
    fill_quad(q.x - 8, top, q.x, top + 4,
              q.x, bottom + 4, q.x - 8, bottom);
    fill_quad(q.x, top + 4, q.x + 8, top,
              q.x + 8, bottom, q.x, bottom + 4);
    fill_quad(q.x, top - 4, q.x + 8, top,
              q.x, top + 4, q.x - 8, top);

    /* Apply ULA attributes to every 8x8 cell touched by the block. */
    for (y = top - 4; y <= bottom + 4; y += 8) {
        for (x = q.x - 8; x <= q.x + 8; x += 8) {
            fzx_attr_set(x, y, ink, paper);
        }
    }

    diamond(q.x, top);
    fzx_line(q.x, top + 4, q.x, bottom + 4);
    fzx_line(q.x + 8, top, q.x + 8, bottom);
    fzx_line(q.x - 8, top, q.x - 8, bottom);
    fzx_line(q.x, bottom + 4, q.x + 8, bottom);
    fzx_line(q.x, bottom + 4, q.x - 8, bottom);
}

void fzx_draw_block(FZX_Vec3 p, fzx_u8 h) {
    fzx_draw_block_color(p, h, FZX_INK_WHITE, FZX_INK_BLACK);
}
