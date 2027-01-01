#include "ui/ShopTotalRow.h"
// 42D280 ShopTotalRow::GetType: Returns 12.
int ShopTotalRow::GetType() { return 0xc; }
// 422080 ShopTotalRow::Draw: Prints the total cost and the gold that would be left, or the total value when selling.
void ShopTotalRow::vf010()
{
    int total = 0;
    for (int i = 0; i < f1b4; i++)
        total += items[i]->f30 * items[i]->f2c;
    S_00742EA0 s(0xc);
    if (f1b8) {
#ifdef U9_JP
        s.SetPosition(rc.l + 0x22, rc.t + 0xe);
#else
        s.b = rc.l + 0x22;
        s.c = rc.t + 0xe;
#endif
        Obj615c00 *m = MiscText_Get(0x5d, g_tc_00742EA0);
        { char *t = m->GetText(); s.DrawText_5C5C00(t, -1); }
        delete m;
#ifdef U9_JP
        s.SetPosition(rc.l + 0x22, rc.t + 0x20);
#else
        s.b = rc.l + 0x22;
        s.c = rc.t + 0x20;
#endif
        m = MiscText_Get(0xfd, g_ag_00742EA0);
        { char *t = m->GetText(); s.DrawText_5C5C00(t, -1); }
        delete m;
    } else {
#ifdef U9_JP
        s.SetPosition(rc.l + 0x22, rc.t + 0xe);
#else
        s.b = rc.l + 0x22;
        s.c = rc.t + 0xe;
#endif
        Obj615c00 *m = MiscText_Get(0x61, g_tv_00742EA0);
        { char *t = m->GetText(); s.DrawText_5C5C00(t, -1); }
        delete m;
    }
    char buf[12];
    sprintf(buf, g_s0_00742EA0, total);
#ifdef U9_JP
    s.SetPosition(rc.l - Font_GetTextWidth(buf) + 200, rc.t + 0xe);
#else
    Font_00742EA0 *fp = s.a < g_nfonts_00742EA0 ? g_fonts_00742EA0 + s.a : g_fonts_00742EA0;
    s.b = rc.l - fp->GetTextWidth(buf) + 200;
    s.c = rc.t + 0xe;
#endif
    s.DrawText_5C5C00(buf, -1);
    if (f1b8) {
        sprintf(buf, g_s1_00742EA0, f1bc - total);
#ifdef U9_JP
        s.SetPosition(rc.l - Font_GetTextWidth(buf) + 200, rc.t + 0x20);
#else
        fp = s.a < g_nfonts_00742EA0 ? g_fonts_00742EA0 + s.a : g_fonts_00742EA0;
        s.b = rc.l - fp->GetTextWidth(buf) + 200;
        s.c = rc.t + 0x20;
#endif
        s.DrawText_5C5C00(buf, -1);
    }
}
