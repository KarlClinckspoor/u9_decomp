#include "ui/TextBlockGump_742368.h"
// 41B100 TextBlockGump::Layout: Computes the rectangle of the visible lines.
void TextBlockGump::Layout() {
    m.MeasureLines(&f2c, &(**m.d)[e], &(**m.d)[f]);
#ifdef U9_JP          // a margin of 4 above and below
    f30 += 4;
    f38 += 8;
#else
    f38 += 2;
#endif
}
// 41B0C0 TextBlockGump::Draw: Prints the visible lines.
void TextBlockGump::Draw_41B0C0(int, int b, int c) {
    M_007423C8 *p = &m;
    p->b = b;
    p->c = c;
    E14_00742368 *lo = **m.d + f;
    E14_00742368 *hi = **m.d + e;
    p->DrawLines(hi, lo);
}
// 41B010 TextBlockGump::TextBlockGump: Second constructor that calls an empty wrap function. Unused.
TextBlockGump::TextBlockGump(Cfg_00753EE0 cfg, int w3, int w6, int w7, int w8, int w9, int w10, int w11, int w12, int w13)
    : Base_00753EE0(cfg, w3, -2), m(w6) {
    m.Wrap2(w7, w8, w9, w10, w11, w12, w13);
}
