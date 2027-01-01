// vc5flags: /Oa
/* Pk_SWEEP: fun_005c5c00, fun_005c6190 (SWEEP_sonnet) */
#include "ui/TextLayout_5C5C00_2.h"
#if U9_VER < 107        // paddings: only the number of symbols counts
typedef int zq0; typedef int zq1; typedef int zq2; typedef int zq3;
#endif
#ifndef U9_JP           // the Japanese one is in TextLayout_jp.cpp
// 5C5C00 TextLayout::DrawText: Draws a text up to an end pointer and follows line ends, tabs and font changes.
void Lx_5C62C0::DrawText_5C5C00(const char *s, int end) {
    while (s < (const char *)end) {
        switch (*(unsigned char *)s) {
        case 10: {
            FG_5C62C0 *f = fnt_5C5C00(w);
#if U9_VER >= 107
            int t = g_org_5C5B10->x; y += f->height() + f->c; x = t;
#else
            y += f->height() + f->c; x = g_org_5C5B10->x;
#endif
            s++;
            break;
        }
        case 11: case 13:
x = g_org_5C5B10->x; y = g_org_5C5B10->y;
            s++;
            break;
        case 7:
            s += 2;
            break;
        case 12:
            w = (unsigned char)s[1]; s += 2; break;
        case 9:
            x += fnt_5C5C00(w)->tab4();
            s++;
            break;
        default: {
            int k = w;
            FG_5C62C0 *f = fnt_5C5C00(k);
            char *g = f->DrawGlyph(x, y, *s);
            if (!g) Debug_Print_556480_10_556480_11(s_Bad_5C5C00);
            x += fnt_5C5C00(k)->spacing + (*(int *)g & 0xff);
            s++;
            break;
        }
        case 0:
            return;
        }
    }
}
#endif

#include "ui/TextLayout_5C6190.h"
// 5C6190 Text_LookUpMacro: Replaces a word such as "avatarname", "he" or "lord" by its form for the Avatar; returns NO TRANSLATION if unknown.
void *__stdcall Text_LookUpMacro(unsigned char **pp) {
    unsigned char *p = *pp;
    int k = p[1];
    p += 2;
    *pp = p;
    Tab_5C6190 *t = &g_tab_5C6190[k];
    int stride = t->n + 1;
    int len = 0;
    while (f712540_5C6190(p[len])) len++;
    void **e = t->ents;
void *r; for (;;) { if (!e[0]) { r = g_def_5C6190; break; } if (!_strnicmp((const char *)e[0], (const char *)p, len)) { r = e[t->off]; break; } e += stride; } *pp = p + len; return r; }

