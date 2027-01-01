// vc5flags: /Oa
/* Pk_O18a: fun_005c7870 (O18a_sonnet) */
#ifndef U9_JP
#define ZP1(a) typedef int a##0; typedef int a##1; typedef int a##2; typedef int a##3; typedef int a##4; typedef int a##5; typedef int a##6; typedef int a##7; typedef int a##8; typedef int a##9;
#define ZP2(a) ZP1(a##0) ZP1(a##1) ZP1(a##2) ZP1(a##3) ZP1(a##4) ZP1(a##5) ZP1(a##6) ZP1(a##7) ZP1(a##8) ZP1(a##9)
#define ZP3(a) ZP2(a##0) ZP2(a##1) ZP2(a##2) ZP2(a##3) ZP2(a##4) ZP2(a##5) ZP2(a##6) ZP2(a##7) ZP2(a##8) ZP2(a##9)
#define ZP4(a) ZP3(a##0) ZP3(a##1) ZP3(a##2) ZP3(a##3) ZP3(a##4) ZP3(a##5) ZP3(a##6) ZP3(a##7) ZP3(a##8) ZP3(a##9)
ZP4(z_0_)
ZP4(z_1_)
ZP4(z_2_)
ZP4(z_3_)
ZP4(z_4_)
ZP4(z_5_)
ZP3(z_6_)
ZP3(z_7_)
ZP3(z_8_)
ZP3(z_9_)
ZP3(z_10_)
ZP2(z_11_)
ZP2(z_12_)
ZP2(z_13_)
ZP1(z_14_)
ZP1(z_15_)
ZP1(z_16_)
ZP1(z_17_)
ZP1(z_18_)
ZP1(z_19_)
ZP1(z_20_)
typedef int z_u0;
typedef int z_u1;
#endif
#include "ui/TextLine_5C7870.h"
#ifdef U9_JP
#include "ui/FontJP.h"
// 260 unused names: operand order depends on the number of declarations in front
#define ZJ(a) typedef int a##0,a##1,a##2,a##3,a##4,a##5,a##6,a##7,a##8,a##9;
#define ZJ2(a) ZJ(a##0) ZJ(a##1) ZJ(a##2) ZJ(a##3) ZJ(a##4) ZJ(a##5) ZJ(a##6) ZJ(a##7) ZJ(a##8) ZJ(a##9)
ZJ2(zja) ZJ2(zjb) ZJ(zjc) ZJ(zjd) ZJ(zje) ZJ(zjf) ZJ(zjg) ZJ(zjh)
inline int bottom_5C7870(State_5C7870 *st, int f) { return f + st->r.y0; }
int __fastcall Font_CannotBeginLine(unsigned c);    // jp 5CAEE0
int __fastcall Font_CannotEndLine(unsigned c);      // jp 5CAF20
inline int fits_5C7870(State_5C7870 *st, int c) { return Font_GetCharWidth(c) + st->x < st->r.x1; }

// 5C7870 TextLine::Scan: (Japanese) Reads characters until the line is full and remembers the last places for a break: also in front of every
// two-byte letter that may begin a line, unless the letter before it may not end one.
void Line_5C7870::scan(State_5C7870 *st, Rect_5C7870 *clip, Ent_5C7870 *ents, int n)
{
    int i;
    int full = Font_GetLineHeight('A');
    int hold = 0;
    int kanji = 0;
    s = *st;
    s.x = s.r.x0;
    for (;;) {
        *st = s;
        for (i = 0; i < 4; i++) brk[i].p = 0;
        for (;;) {
            int c = *st->p;
            switch (c) {
            case 7:
                st->col = st->p[1];
                st->p += 2;
                continue;
            case 12:
                st->font = st->p[1];
                st->p += 2;
                continue;
            case 9:
            case 32:
                brk[0] = *st;
                break;
            case 8:
                if (fits_5C7870(st, '-')) {
                    st->p++;
                    brk[0] = *st;
                    st->p--;
                }
                break;
            case 44:
            case 45:
            case 58:
                if (fits_5C7870(st, c)) {
                    st->p++;
                    mark(1, st);
                    st->p--;
                }
                break;
            case 33:
            case 46:
            case 59:
            case 63:
                if (fits_5C7870(st, c)) {
                    st->p++;
                    mark(2, st);
                    st->p--;
                }
                break;
            case 0:
            case 5:
            case 10:
                if (st->p == s.p) {
                    if (st->r.y1 < bottom_5C7870(st, full)) {
                        st->r.y1 = bottom_5C7870(st, full);
                        if (bottom_5C7870(st, full) > clip->y1) *st = s;
                    }
                }
            case 11:
            case 13:
                mark(3, st);
                UseBreak(st);
                return;
            default:
                if (Font_IsTwoBytes(c)) {
                    kanji = c << 8 | st->p[1];
                    if (Font_CannotBeginLine(kanji)) hold = 0;
                    else {
                        if (!hold) brk[0] = *st;
                        hold = Font_CannotEndLine(kanji);
                    }
                }
                break;
            }
            if (st->r.y1 < bottom_5C7870(st, full)) {
                st->r.y1 = bottom_5C7870(st, full);
                if (bottom_5C7870(st, full) > clip->y1) {
                    *st = s;
                    return;
                }
                int old = st->r.x0;
                TextLine_ShrinkAroundObstacles(&st->r, ents, n);
                int a = Font_GetAscent('A');
                st->y = a + st->r.y0;
                st->x += st->r.x0 - old;
                if (st->x >= st->r.x1) {
                    s.x = s.r.x0;
                    s.y = st->y;
                    s.r = st->r;
                    break;
                }
            }
            if (!(kanji ? fits_5C7870(st, kanji) : fits_5C7870(st, *st->p))) {
                if (brk[0].p == 0) brk[0] = *st;
                UseBreak(st);
                return;
            }
            if (kanji) {
                st->x += Font_GetCharWidth(kanji);
                st->p += 2;
                kanji = 0;
            } else {
                st->x += Font_GetCharWidth(*st->p);
                st->p++;
            }
        }
    }
}
#else
inline int cmp_5C7870(int a, int b)
{
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

// 5C7870 TextLine::Scan: Reads characters until the line is full and remembers the last places for a break.
void Line_5C7870::scan(State_5C7870 *st, Rect_5C7870 *clip, Ent_5C7870 *ents, int n)
{
    int i;
    s = *st;
    s.x = s.r.x0;
    for (;;) {
        *st = s;
        for (i = 0; i < 4; i++) brk[i].p = 0;
        for (;;) {
            int c = *st->p;
            switch (c) {
            case 7:
                st->col = st->p[1];
                st->p += 2;
                continue;
            case 12:
                st->font = st->p[1];
                st->p += 2;
                continue;
            case 9:
            case 32:
                brk[0] = *st;
                break;
            case 8: {
                Font_5C7870 *f = fnt_5C7870(st->font);
                if ((int)((Font_GetGlyph(f->data, 13)->info & 0xff) + f->spacing + st->x) < st->r.x1) {
                    st->p++;
                    brk[0] = *st;
                    st->p--;
                }
                break;
            }
            case 44:
            case 45:
            case 58:
                if (st->x + fnt_5C7870(st->font)->adv1(*st->p) < st->r.x1) {
                    st->p++;
                    mark(1, st);
                    st->p--;
                }
                break;
            case 33:
            case 46:
            case 59:
            case 63:
                if (st->x + fnt_5C7870(st->font)->adv1(*st->p) < st->r.x1) {
                    st->p++;
                    mark(2, st);
                    st->p--;
                }
                break;
            case 0:
            case 5:
            case 10:
                if (st->p == s.p) {
                    int h = fnt_5C7870(st->font)->full() + st->r.y0;
                    if (st->r.y1 < h) {
                        st->r.y1 = h;
                        if (h > clip->y1) *st = s;
                    }
                }
            case 11:
            case 13:
                mark(3, st);
                UseBreak(st);
                return;
            default:
                if (*st->p < 0x20) {
                    Debug_Print_556480_10_556480_11_556480_12_556480_13_556480_14("Invalid character encountered in scanLine().");
                    return;
                }
                break;
            }
            int h = fnt_5C7870(st->font)->full() + st->r.y0;
            if (cmp_5C7870(st->r.y1, h) < 0) {
                st->r.y1 = h;
                if (h > clip->y1) {
                    *st = s;
                    return;
                }
                int old = st->r.x0;
                TextLine_ShrinkAroundObstacles(&st->r, ents, n);
                int a = fnt_5C7870(st->font)->GetAscent();
                st->y = a + st->r.y0;
                st->x += st->r.x0 - old;
                if (st->x >= st->r.x1) {
                    s.x = s.r.x0;
                    s.y = st->y;
                    s.r = st->r;
                    break;
                }
            }
            int w = fnt_5C7870(st->font)->adv(*st->p);
            w += st->x;
            if (w >= st->r.x1) {
                if (brk[0].p == 0) brk[0] = *st;
                UseBreak(st);
                return;
            }
            int w2 = fnt_5C7870(st->font)->adv(*st->p);
            w2 += st->x;
            st->x = w2;
            st->p++;
        }
    }
}
#endif
