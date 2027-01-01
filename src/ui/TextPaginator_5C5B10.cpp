// vc5flags: /Oa
/* Pk_N3e: fun_005c5b10, fun_005c5da0, fun_005c67d0, fun_005c69b0, fun_005c7040 (N3e_sonnet) */
/* Pk_N1a: fun_005c5b10, fun_005c5da0, fun_005c69b0, fun_005c7040 (N1a_sonnet) */
/* Area_5C62C0: fun_005c69b0 (A12i_sonnet) */
#include "ui/TextPaginator_5C62C0.h"
// 5C69B0 PageAreaList::CountColumns: Returns the number of text columns on a page.
int Ls_5C69B0::CountColumns(int m) {
    int c = 0;
    En_5C6970 *p = e;
    En_5C6970 *end = p + n;
    for (; p < end; p++) {
        if ((p->fl & 1) && p->IsOnPage(m)) c++;
    }
    return c;
}
// 5C5B10 TextLayout::DrawLines: Draws a range of wrapped lines, each at its own place.
void Lx_5C62C0::DrawLines(It_5C5B10 *it, It_5C5B10 *end) {
    int ox = x;
    int oy = y;
    for (; it < end; it++) {
        x = it->x + ox;
        y = it->y + oy;
        w = it->w;
        DrawText_5C5C00(it->s, it->end);
    }
    x = ox;
    y = oy;
}
// 5C5DA0 TextLayout::MeasureLines: Returns the rectangle around a range of wrapped lines.
void Lx_5C62C0::MeasureLines(Rc_5C62C0 *r, It_5C5B10 *it, It_5C5B10 *end) {
    r->c = -10000;
    r->d = -10000;
    r->a = 10000;
    r->b = 10000;
    for (; it < end; it++) {
        Rc_5C62C0 t;
        MeasureText(&t, it->s, it->end);
        t.a += it->x;
        t.b += it->y;
        t.c += it->x;
        t.d += it->y;
        if (r->a > t.a) r->a = t.a;
        if (r->b > t.b) r->b = t.b;
        if (r->c < t.c) r->c = t.c;
        if (r->d < t.d) r->d = t.d;
    }
}
// 5C7040 TextPaginator::DrawPage: Draws all text of one page.
void Lx_5C62C0::DrawPage(int a) {
    if (n1c >= a) Rewind();
    while (n1c < a) if (!PlayStep(0)) break;
    while (n1c <= a) if (!PlayStep(1)) break;
}

#include "u9assert.h"
typedef int zp0;
typedef int zp1;
typedef int zp2;
typedef int zp3;
typedef int zp4;
typedef int zp5;
typedef int zp6;
typedef int zp7;
typedef int zp8;
typedef int zp9;
typedef int zp10;
typedef int zp11;
typedef int zp12;
typedef int zp13;
typedef int zp14;
typedef int zp15;
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8;
#endif
extern "C" char s_Undo_5C67D0[];
// 5C67D0 TextPaginator::UndoStep: Takes the last layout step back.
void Lx_5C62C0::UndoStep()
{
    int k = ev[idx];
    col -= g_ops_5C62C0[k].c;
    switch (k) {
    case 14:
        col -= *GetStepData();
        break;
    case 1: case 2:
        n1c--;
        break;
    case 5: case 6:
        n20--;
        break;
    case 7:
        line--;
        col = *(int *)GetUndoData();
        break;
    case 3: case 4:
        break;
    case 9:
        w = *GetUndoData();
        break;
    default:
        Debug_Print_556480_10_556480_11(s_Undo_5C67D0);
        ASSERT(0);
        return;
    }
    idx--;
    Op_5C62C0 *o = &g_ops_5C62C0[ev[idx]];
    f30 -= o->a;
    f4c -= o->b;
}
