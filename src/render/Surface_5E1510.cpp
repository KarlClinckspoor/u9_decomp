// vc5flags: /Oa
/* Pk_O3h: fun_005e1510, fun_005e1670, fun_005e3120 (O3h_sonnet) */
/* Surface_754348 (software surface), second file: fun_005e1510, fun_005e1670, fun_005e3120 (O3h) */
#include "render/Surface_754348.h"
void *operator new(unsigned);
extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
unsigned __fastcall Surface_PackColor(unsigned char r, unsigned char g, unsigned char b, struct PixFmt_5E1340 *f);
// 5E1510 Surface::BuildColorTable: Builds the table from palette numbers to 16-bit colors.
void Surface_754348::BuildColorTable()
{
    if (bytespp == 2) {
        if (!tbl) tbl = (unsigned char *)new u16[256];
#if U9_VER >= 118    // 1.18 also handles 555 screens; 1.07 always builds 565 words
        if (m30 < m38 ? m38 == 11 : m30 == 11) {
            for (int i = 0; i < 256; i++)
                ((u16 *)tbl)[i] = Surface_PackColor(pal[i][0], pal[i][1], pal[i][2], (struct PixFmt_5E1340 *)this);
        } else {
            short *t = (short *)tbl;
            for (int i = 0; i < 256; i++) { u8 *c = pal[i]; t[i] = 0x8000 | ((c[0] >> 3) << 10) | ((c[1] >> 3) << 5) | (c[2] >> 3); }
            t[254] &= 0x7fff;
        }
#else
            for (int i = 0; i < 256; i++)
                ((u16 *)tbl)[i] = Surface_PackColor(pal[i][0], pal[i][1], pal[i][2], (struct PixFmt_5E1340 *)this);
#endif
    }
}
#if U9_VER < 118    // padding: the loop left out above took symbols that Fill needs for its operand order
typedef int zps1; typedef int zps2;
#endif
#ifdef U9_JP
struct PixFmt_5E1340;
typedef int zpj1;              // padding: one symbol more, for the operand order in Surface_PackShade
extern u8 *g_pcol5D;              // 0x7A4648: numbers of the colors of the interface
// jp 5E3780 Surface_PackShade: The 16-bit color of text for a color number and a brightness of 1 to 4 quarters.
// Only red, yellow, black, blue and dark blue are known; every other number gives white.
u16 __fastcall Surface_PackShade(u16 c, PixFmt_5E1340 *f, int brightness)
{
    u8 r, g, b;
    if (c == g_pcol5D[6]) { r = 0xe0; g = 0x20; b = 0x20; }
    else if (c == g_pcol5D[9]) { r = 0xf0; g = 0xf0; b = 8; }
    else if (c == g_pcol5D[0]) { r = 8; g = 8; b = 8; }
    else if (c == g_pcol5D[1]) { r = 8; g = 8; b = 0xf0; }
    else if (c == 0xb7) { r = 8; g = 8; b = 0x40; }
    else { r = 0xf0; g = 0xf0; b = 0xf0; }
    switch (brightness) {
    case 1: r >>= 2; g >>= 2; b >>= 2; break;
    case 2: r >>= 1; g >>= 1; b >>= 1; break;
    case 3: r = (r >> 1) + (r >> 2); g = (g >> 1) + (g >> 2); b = (b >> 1) + (b >> 2); break;
    }
    return Surface_PackColor(r, g, b, f);
}
// jp 5E36D0 Surface::SetPixelShaded: Writes one pixel; on 16-bit pictures with a brightness of 1 to 4 quarters.
void Surface_754348::SetPixelShaded(int x, int y, int c, int brightness)
{
    int px = m04 + x;
    if (px < 0 || px >= w) return;
    int py = m08 + y;
    if (py < 0 || py >= h) return;
    switch (bytespp) {
    case 3: {
        unsigned char *p = pix + (py * w + px) * 3;
        unsigned char *q = pal[(u16)c];
        *p++ = q[0];
        *p++ = q[1];
        *p++ = q[2];
        break; }
    case 2: {
        u16 *p = (u16 *)pix + (py * w + px);
        *p = Surface_PackShade(c, (struct PixFmt_5E1340 *)this, brightness);
        break; }
    case 1:
        pix[py * w + px] = c;
        break;
    }
}
#endif
// 5E1670 Surface::SetPixel: Writes one pixel in the depth of the picture.
void Surface_754348::SetPixel(int x, int y, int c)
{
    int px = m04 + x;
    if (px < 0 || px >= w) return;
    int py = m08 + y;
    if (py < 0 || py >= h) return;
    switch (bytespp) {
    case 3: {
        unsigned char *p = pix + (py * w + px) * 3;
        unsigned char *q = pal[(u16)c];
        *p++ = q[0];
        *p++ = q[1];
        *p++ = q[2];
        break; }
    case 2: {
#ifdef U9_JP          // full brightness of the color of text, not the color from the palette
        u16 *p = (u16 *)pix + (py * w + px);
        *p = Surface_PackShade(c, (struct PixFmt_5E1340 *)this, 4);
#else
        unsigned char *q = pal[(u16)c];
        u16 *p = (u16 *)pix + (py * w + px);
        *p = Surface_PackColor(q[0], q[1], q[2], (struct PixFmt_5E1340 *)this);
#endif
        break; }
    case 1:
        pix[py * w + px] = c;
        break;
    }
}
// 5E3120 Surface::Fill: Fills the whole picture with one color.
void Surface_754348::Fill_5E3120(int c)
{
    switch (bytespp) {
    case 3: {
        int n = h * w;
        unsigned char *q = pal[(u16)c];
        unsigned char *p = pix;
        while (n--) {
            *p++ = q[0]; *p++ = q[1]; *p++ = q[2];
        }
        break; }
    case 2: {
        unsigned char *q = pal[(u16)c];
        int v = (short)Surface_PackColor(q[0], q[1], q[2], (struct PixFmt_5E1340 *)this);
        int k = v << 16 | v;
        int *p = (int *)pix;
        int n = (h * w) >> 1;
        while (n--) *p++ = k;
        break; }
    case 1:
        memset(pix, (u16)c, h * w);
        break;
    }
}
