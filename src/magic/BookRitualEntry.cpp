#include "magic/BookRitualEntry.h"

// 421B10 BookRitualEntry::Draw: Draws icon, name and description of a ritual.
void BookRitualEntry::vf010()
{
    int t = g_ActiveBitmapFlx_0084F7F4->LoadFrame(g_Mgr_00742D90->GetSpellIconShape(f24) & 0xffff, 0);
    g_objG->DrawSprite(t, rc.l, rc.t);
    operator delete((void *)t);
    S_00742D90 s(0xc);
    Obj615c00 *o = MiscText_Get(f24 + 0xd, g_sA_00742D90[f24]);
    strcpy(g_buf_00742D90, o->GetText());
    delete o;
#ifdef U9_JP
    int w = Font_GetTextWidth(g_buf_00742D90) / 2;
#else
    Font_00742D90 *fp = s.a < g_nfonts_00742D90 ? g_fonts_00742D90 + s.a : g_fonts_00742D90;
    int w = fp->GetTextWidth(g_buf_00742D90) / 2;
#endif
    if (w <= 0x32) {
        s.b = 200 - w;
        s.c = 0x50;
        s.DrawText_5C5C00(g_buf_00742D90, -1);
    } else {
        R_00742CF8 r;
        r.l = 0x96; r.t = 0x4b; r.r = 0xfa; r.b = 0x96;
        r.c0 = 0; r.c1 = 255; r.c2 = 1;
        P_00742CF8 p(&r, 1);
        Strm_00742C30 s1;
        s1.f0 = 0xc;
        int v1 = (int)g_buf_00742D90;
        s1.Paginate(&p, &v1, 1, 0);
        s1.Rewind();
        s1.DrawPage(0);
    }
        R_00742CF8 r2;
        r2.l = 0x28; r2.t = 0x96; r2.r = 0xf0; r2.b = 0xff;
        r2.c0 = 0; r2.c1 = 255; r2.c2 = 1;
        P_00742CF8 p2(&r2, 1);
        Strm_00742C30 s2;
        s2.f0 = 0xb;
        Obj615c00 *o2 = MiscText_Get(f24 + 0x16, g_sB_00742D90[f24]);
        strcpy(g_buf_00742D90, o2->GetText());
        delete o2;
        int v2 = (int)g_buf_00742D90;
        s2.Paginate(&p2, &v2, 1, 0);
        s2.Rewind();
        s2.DrawPage(0);
}

// 427F20 BookRitualEntry::GetType: Returns 8.
int BookRitualEntry::GetType() { return 8; }

// 42BE30 BookRitualEntry::BookRitualEntry: Constructor: ritual number at a fixed place.
BookRitualEntry::BookRitualEntry(Own_00742BC8 *o, int id, int p)
    : BookElement(o, id)
{
    rc.l = 0x29;
    rc.r = 0x64;
    rc.b = 0x64;
    rc.t = 0x20;
    f24 = p;
}
