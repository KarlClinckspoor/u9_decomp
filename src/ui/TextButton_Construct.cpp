// vc5flags: /Oa
/* Pk_O4d: fun_005d3ad0 (O4d_sonnet) */
// declaration padding: symbol numbers decide the operand order (4 names before 1.07, 55 since)
typedef int zz0, zz1, zz2, zz3;
#if U9_VER >= 107
typedef int zz4, zz5, zz6, zz7, zz8, zz9, zz10, zz11, zz12, zz13, zz14, zz15, zz16, zz17;
typedef int zz18, zz19, zz20, zz21, zz22, zz23, zz24, zz25, zz26, zz27, zz28, zz29, zz30, zz31;
typedef int zz32, zz33, zz34, zz35, zz36, zz37, zz38, zz39, zz40, zz41, zz42, zz43, zz44, zz45;
typedef int zz46, zz47, zz48, zz49, zz50, zz51, zz52, zz53, zz54;
#endif
#include "ui/TextButton.h"
struct Rect_TB : Rect4 {
    Rect_TB() {}
    Rect_TB(int l, int t, int r, int b) { x1 = r; y0 = t; x0 = l; y1 = b; }
    int Width() const { return x1 - x0; }
    int Height() const { return y1 - y0; }
};
#ifdef U9_JP  // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3;
#endif
// 5D3AD0 TextButton::TextButton: Constructor: button with a centered text.
TextButton::TextButton(T3_00753E20 t, int a, int b, int c, char c1, char c2, const char *s, int x)
    : PictureButton(t, a, b, c, c1, c2), m(0)
{
    strcpy(buf7c, s);
    Rect_TB r(0, 0, r2c.x1 - r2c.x0, r2c.y1 - r2c.y0);
    p90 = buf7c;
    m.a = x;
    m.Wrap((int)&p90, 1, (int)&r, 1, 0, 0, 1);
    int **q = *m.d;
    Rect_TB e;
    m.MeasureLines(&e, (int)*q, *q[-1]);
    m.e = (r.Width() - e.Width()) >> 1;
    m.f = (r.Height() - e.Height()) >> 1;
}
