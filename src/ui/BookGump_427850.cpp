#include "ui/BookGump_427850.h"

// 427850 BookGump::BuildSpellPages: 18 pages with linear spells and the eight circles, four spells each.
void Win_427850::BuildSpellPages() {
    int tab[9];
    f13c = 0x12; f7c = 0;
    tab[0] = 0x8c; tab[1] = 0x8d; tab[2] = 0x8e; tab[3] = 0x8f; tab[4] = 0x90;
    tab[5] = 0x91; tab[6] = 0x92; tab[7] = 0x93; tab[8] = 0x94;
    int k = 1;
    int *p = &g_tab_427850[1];
    int *t = tab;
    do {
#ifdef U9_JP
        Obj615c00_427850 *o3, *o2, *o1;     // VC5 adds up in the order of the declarations
#elif U9_VER >= 119 || (U9_VER >= 105 && U9_VER < 118)
        Obj615c00_427850 *o1, *o2, *o3;
#else
        Obj615c00_427850 *o3, *o1, *o2;     // VC5 adds up in the order of the declarations
#endif
        o1 = MiscText_Get(0x8b, s427850_a);
        o2 = MiscText_Get(*t, s427850_b);
        o3 = MiscText_Get(0x95, s427850_c);
        char *buf = FUN_007108f0(strlen(o1->GetText()) + strlen(o2->GetText()) + strlen(o3->GetText()) + 3);
        sprintf(buf, s427850_d, o1->GetText(), o2->GetText(), o3->GetText());
        l168.PushFront(new D2_427850((Own_427850 *)this, k - 1, 0x18, 0x82, 0xf4, 0xac, buf, 0xc));
        FUN_007108e0(buf);
        if (o1) delete o1;
        if (o2) delete o2;
        if (o3) delete o3;
        l168.PushFront(new D3_427850((Own_427850 *)this, k - 1, 0x1b, 0xb0, 0x3b, 0xd0, p[-1], g_Npc_427850->KnowsSpell(p[-1])));
        l168.PushFront(new D3_427850((Own_427850 *)this, k, 0x1b, 0x18, 0x3b, 0x38, p[0], g_Npc_427850->KnowsSpell(p[0])));
        l168.PushFront(new D3_427850((Own_427850 *)this, k, 0x1b, 0x64, 0x3b, 0x84, p[1], g_Npc_427850->KnowsSpell(p[1])));
        l168.PushFront(new D3_427850((Own_427850 *)this, k, p[2], g_Npc_427850->KnowsSpell(p[2]), 0));
        t++; p += 4; k += 2;
    } while ((int)p <= (int)&g_tab_427850[33]);
}

// 428820 BookGump::BuildMoongatePages: Section 5 of the spellbook with book text 0x154.
void Win_427850::BuildMoongatePages() {
    R_427850 r[3];
    r[0].l = 0x23; r[0].t = 0x23; r[0].r = 0xf0; r[0].b = 0xff; r[0].c0 = 0; r[0].c1 = 0xff; r[0].c2 = 1;
    r[1].l = 0x23; r[1].t = 0x23; r[1].r = 0x32; r[1].b = 0x32; r[1].c0 = 0; r[1].c1 = 0xff; r[1].c2 = 2;
    r[2].l = 0xdc; r[2].t = 0xf0; r[2].r = 0xf0; r[2].b = 0xff; r[2].c0 = 0; r[2].c1 = 0xff; r[2].c2 = 2;
    pp.Init(r, 3);
    s.f0 = 0xb;
    char *t = Books_GetText_42E560_3(0x154);
#if U9_VER >= 118
    if (txt) { FUN_007108e0(txt); txt = 0; }
#else
    if (txt) FUN_007108e0(txt);
#endif
#if U9_VER < 118
    txt = 0;
#endif
    if (t) { txt = FUN_007108f0(strlen(t) + 1); strcpy(txt, t); }
    FUN_007108e0(t);
    s.Paginate(&pp, &txt, 1, 0);
    int e = s.f1c + 1; f13c = e; f140 = e;
    s.Rewind();
    f7c = 1;
}
inline void sdup_427850(char **dst, const char *s) {
#if U9_VER < 118
    *dst = 0;
#endif
    if (s) { *dst = FUN_007108f0(strlen(s) + 1); strcpy(*dst, s); }
}
// 4281F0 BookGump::BuildReagentPages: Pages with the eight reagents and their description.
void Win_427850::BuildReagentPages() {
    R_427850 r[3];
#ifdef U9_JP
    r[0].l = 0x50; r[0].t = 0x32; r[0].r = 0xe1; r[0].b = 0xff; r[0].c0 = 0; r[0].c1 = 0xff; r[0].c2 = 1;     // a narrower column for the text
#else
    r[0].l = 0x50; r[0].t = 0x23; r[0].r = 0xf5; r[0].b = 0xff; r[0].c0 = 0; r[0].c1 = 0xff; r[0].c2 = 1;
#endif
    r[1].l = 0xd2; r[1].t = 0x23; r[1].r = 0xf5; r[1].b = 0x32; r[1].c0 = 0; r[1].c1 = 0xff; r[1].c2 = 6;
    r[2].l = 0xd2; r[2].t = 0xe1; r[2].r = 0xf5; r[2].b = 0xff; r[2].c0 = 0; r[2].c1 = 0xff; r[2].c2 = 0xa;
    pp.Init(r, 3);
    s.f0 = 0xb;
    Obj615c00_427850 *o;
    o = MiscText_Get(0xdc, s784794_4281F0);
    sprintf(g_txt_427850, s7847A4_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf0, s7847AC_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7847E8_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xdd, s7847F0_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7847FC_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf1, s784804_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784840_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xde, s784848_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784858_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf2, s784860_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784888_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xdf, s784890_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7848A0_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf3, s7848A8_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7848DC_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xe0, s7848E4_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7848EC_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf4, s7848F4_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784938_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xe1, s784940_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784948_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf5, s784950_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784980_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xe2, s784988_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784994_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf6, s78499C_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7849D8_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xe3, s7849E0_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s7849EC_4281F0, o->GetText());
    if (o) delete o;
    o = MiscText_Get(0xf7, s7849F4_4281F0);
    sprintf(g_txt_427850 + strlen(g_txt_427850), s784A30_4281F0, o->GetText());
    if (o) delete o;
#if U9_VER >= 118
    if (txt) { FUN_007108e0(txt); txt = 0; }
#else
    if (txt) FUN_007108e0(txt);
#endif
    sdup_427850(&txt, g_txt_427850);
    s.Paginate(&pp, &txt, 1, 0);
    int e = s.f1c + 1; f13c = e; f140 = e;
    s.Rewind();
    f7c = 1;
}
