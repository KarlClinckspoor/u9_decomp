// vc5flags: /Oa
/* Pk_O6e: fun_005e1e40 (O6e_sonnet) */
#include "math/Rect.h"
#include "render/Surface_754348.h"
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
#ifdef U9_JP   // symbol-number padding
typedef int zj0,zj1,zj2,zj3,zj4,zj5,zj6,zj7,zj8,zj9,zj10,zj11,zj12,zj13,zj14,zj15,zj16,zj17,zj18,zj19,zj20,zj21,zj22,zj23,zj24,zj25,zj26,zj27,zj28,zj29,zj30,zj31,zj32,zj33,zj34,zj35,zj36,zj37,zj38,zj39,zj40,zj41,zj42,zj43,zj44,zj45,zj46,zj47,zj48,zj49,zj50,zj51,zj52,zj53,zj54,zj55,zj56,zj57,zj58,zj59,zj60,zj61,zj62,zj63,zj64,zj65,zj66,zj67,zj68,zj69,zj70,zj71,zj72,zj73,zj74,zj75,zj76,zj77,zj78,zj79,zj80,zj81,zj82,zj83,zj84,zj85,zj86,zj87,zj88,zj89,zj90,zj91,zj92,zj93,zj94,zj95,zj96,zj97,zj98,zj99,zj100,zj101,zj102,zj103,zj104,zj105,zj106,zj107,zj108,zj109,zj110,zj111,zj112,zj113,zj114,zj115,zj116,zj117,zj118,zj119,zj120,zj121,zj122,zj123,zj124,zj125,zj126,zj127,zj128,zj129,zj130,zj131,zj132,zj133,zj134,zj135,zj136,zj137,zj138,zj139,zj140,zj141,zj142,zj143,zj144,zj145,zj146,zj147,zj148,zj149,zj150,zj151,zj152,zj153,zj154,zj155,zj156,zj157,zj158,zj159,zj160,zj161,zj162,zj163,zj164,zj165,zj166,zj167,zj168,zj169,zj170,zj171,zj172,zj173,zj174,zj175,zj176,zj177,zj178,zj179,zj180,zj181,zj182,zj183,zj184,zj185,zj186,zj187,zj188,zj189,zj190,zj191;
#endif
extern u8 *g_pal_5E1E40;
unsigned __fastcall Surface_PackColor(unsigned char r, unsigned char g, unsigned char b, struct PixFmt_5E1340 *f);
struct Surf_5E1E40 : public Surface_754348 {
    void blit(Surf_5E1E40 *d, int x, int y, Rect_5E11C0 *r);
};
// 5E1E40 Surface::Blit: Copies a rectangle of another picture, changing 8-bit pixels to 16-bit ones if needed.
void Surf_5E1E40::blit(Surf_5E1E40 *d, int x, int y, Rect_5E11C0 *r)
{
    if (!r) r = (Rect_5E11C0 *)&m04;
    Rect_5E11C0 s = *r;
    s.x1++;
    s.y1++;
    s.ClipTo((Rect_5E11C0 *)&m04);
    Rect_5E11C0 t;
    t.x1 = s.x1 + x - s.x0;
    t.x0 = x;
    t.y0 = y;
    t.y1 = s.y1 + y - s.y0;
    t.ClipTo((Rect_5E11C0 *)&d->m04);
    u8 *sp = pix + ((t.y0 + s.y0 - y) * w + t.x0 + s.x0 - x) * bytespp;
    u8 *dp = d->pix + (t.y0 * d->w + t.x0) * d->bytespp;
    int n = t.x1 - t.x0;
    int ss = (w - n) * bytespp;
    int ds = (d->w - n) * d->bytespp;
    int rows = t.y1 - t.y0;
    if (n <= 0) return;
    if (bytespp == d->bytespp) {
        n *= bytespp;
        ss += n;
        ds += n;
        for (int j = 0; j < rows; j++) {
            memcpy(dp, sp, n);
            sp += ss;
            dp += ds;
        }
    } else if (bytespp <= d->bytespp) {
        if (m1c == 8) {
            if (d->m1c == 16) {
                u16 tab[256];
                u16 *q = tab;
                u8 *p = g_pal_5E1E40;
                for (int i = 0; i < 256; i++) {
                    *q++ = Surface_PackColor(p[0], p[1], p[2], (struct PixFmt_5E1340 *)d);
                    p += 4;
                }
                for (int j = 0; j < rows; j++) {
                    u8 *a = sp;
                    u16 *b = (u16 *)dp;
                    for (int k = 0; k < n; k++) { *b = tab[(char)*a]; a++; b++; }
                    sp += ss;
                    dp += ds;
                }
            } else {
                for (int j = 0; j < rows; j++) {
                    u8 *a = sp;
                    u8 *b = dp;
                    for (int k = 0; k < n; k++) {
                        u8 *c = g_pal_5E1E40 + (char)*a * 4;
                        *b++ = c[0];
                        *b++ = c[1];
                        *b++ = c[2];
                        a++;
                    }
                    sp += ss;
                    dp += ds;
                }
            }
        }
    }
}
