// vc5flags: /Oa
/* Pk_O12f: fun_005c5e50 (O12f_sonnet) */
#include "ui/TextLayout_5C5C00.h"
#if U9_VER < 107        // 18 paddings: only the number of symbols counts
#define ZQ6(a) typedef int zq##a##0; typedef int zq##a##1; typedef int zq##a##2; typedef int zq##a##3; typedef int zq##a##4; typedef int zq##a##5;
ZQ6(a) ZQ6(b) ZQ6(c)
#endif
#ifndef U9_JP           // the Japanese one is in TextLayout_jp.cpp
// 5C5E50 TextLayout::MeasureText: Returns the rectangle of a one-line text relative to its base line.
void Lx_5C62C0::MeasureText(Rc_5C62C0 *r, const char *s, int end) {
    r->c = 0;
    r->b = 0;
    r->a = 0;
    r->d = 0;
    while (s < (const char *)end) {
        switch (*(unsigned char *)s) {
        case 10: case 11:
            s++;
            break;
        case 13:
            s++;
            break;
        case 7:
            s += 2;
            break;
        case 12:
            w = (unsigned char)s[1]; s += 2; break;
        default: {
            int k = w;
            int top = -fnt_5C5C00(k)->GetAscent();
            FG_5C62C0 *f = fnt_5C5C00(k);
            int bot = f->height() + f->c + top;
            if (r->b > top) r->b = top;
            if (r->d < bot) r->d = bot;
            f = fnt_5C5C00(k);
r->c += f->adv(*s); s++;
            break;
        }
        case 0:
            return;
        }
    }
}
#endif
