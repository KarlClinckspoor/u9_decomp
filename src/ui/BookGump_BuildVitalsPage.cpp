// vc5flags: /Od /Ox /Gy
/* Area_425480: fun_00425480 (A22c_sonnet) */
#include "ui/BookGump_425480.h"
#define TXT(id, name, fmt) { Obj615c00 *o = MiscText_Get(id, name); sprintf(g_txt_425480 + strlen(g_txt_425480), fmt, o->GetText()); if (o) delete o; }
#define CHAIN(fld, i0, n0, f0, i1, n1, f1, i2, n2, f2, i3, n3, f3) \
    { int v = g_p_425480->fld; \
      if (v < 1) TXT(i0, n0, f0) else if (v < 2) TXT(i1, n1, f1) else if (v < 3) TXT(i2, n2, f2) else TXT(i3, n3, f3) }
// 425480 BookGump::BuildVitalsPage: Writes the page with strength, dexterity, intelligence, health, mana, gold, arrows, combat skills and shrine progress.
void Cls_425480::BuildVitalsPage() {
    char buf[0x40];
    R2_425480 r[2];
    {
        Obj615c00 *o = MiscText_Get(0x19, s_7844fc_425480);
        sprintf(buf, s_784504_425480, o->GetText());
        strcpy(g_txt_425480, buf);
        if (o) delete o;
    }
    TXT(0x1e, s_784510_425480, s_78451c_425480)
    CHAIN(f28, 0x1f, s_784524_425480, s_78452c_425480, 0x20, s_784530_425480, s_784538_425480, 0x21, s_78453c_425480, s_784548_425480, 0x22, s_78454c_425480, s_784554_425480)
    TXT(0x23, s_784558_425480, s_784564_425480)
    CHAIN(f2c, 0x24, s_78456c_425480, s_784574_425480, 0x25, s_784578_425480, s_784580_425480, 0x26, s_784584_425480, s_784590_425480, 0x27, s_784594_425480, s_78459c_425480)
    TXT(0x28, s_7845a0_425480, s_7845b0_425480)
    CHAIN(f30, 0x29, s_7845b8_425480, s_7845bc_425480, 0x2a, s_7845c0_425480, s_7845c8_425480, 0x2b, s_7845cc_425480, s_7845d8_425480, 0x2c, s_7845dc_425480, s_7845e4_425480)
    {
        Obj615c00 *o = MiscText_Get(0x2d, s_7845e8_425480);
        char *tx = o->GetText();
        sprintf(g_txt_425480 + strlen(g_txt_425480), s_7845f4_425480, tx, g_p_425480->f34, g_p_425480->f38);
        if (o) delete o;
    }
    {
        Obj615c00 *o = MiscText_Get(0x30, s_784600_425480);
        char *tx = o->GetText();
        sprintf(g_txt_425480 + strlen(g_txt_425480), s_784608_425480, tx, g_p_425480->f3a);
        if (o) delete o;
    }
#ifdef U9_JP
    strcat(g_txt_425480, "\t\t---\n");       // the Japanese font has no line of three special letters
#else
    strcat(g_txt_425480, "\t\t\xbc\xbd\xbe\n");
#endif
    {
        Obj615c00 *o = MiscText_Get(0x112, s_784618_425480);
        char *tx = o->GetText();
        sprintf(g_txt_425480 + strlen(g_txt_425480), s_784620_425480, tx, Gold_GetAvatarAmount_4AD2F0_2());
        if (o) delete o;
    }
    {
        Obj615c00 *o = MiscText_Get(0x113, s_784628_425480);
        char *tx = o->GetText();
        sprintf(g_txt_425480 + strlen(g_txt_425480), s_784630_425480, tx, Arrows_GetQuiverCount_4AD710());
        if (o) delete o;
    }
    TXT(0x31, s_784638_425480, s_784640_425480)
    for (int i = 0; i < 5; i++) {
        TXT(0x36 + i, g_tab1_425480[i], s_784648_425480)
        int v = 0;
        switch (i) {
        case 0: v = g_p_425480->f124; break;
        case 1: v = g_p_425480->f128; break;
        case 2: v = g_p_425480->f12c; break;
        case 3: v = g_p_425480->f130; break;
        case 4: v = g_p_425480->f134; break;
        }
        if (v < 1) TXT(0x32, s_784650_425480, s_784658_425480) else if (v < 2) TXT(0x33, s_78465c_425480, s_784668_425480) else if (v < 3) TXT(0x34, s_78466c_425480, s_784678_425480) else TXT(0x35, s_78467c_425480, s_784684_425480)
    }
    TXT(0x3b, s_784688_425480, s_784690_425480)
    {
        Obj615c00 *o = MiscText_Get(g_tab2_425480[g_p_425480->Virtue_CountRestored()], g_tab3_425480[g_p_425480->Virtue_CountRestored()]);
        sprintf(g_txt_425480 + strlen(g_txt_425480), s_784698_425480, o->GetText());
        if (o) delete o;
    }
    r[0].x0 = 0x41; r[0].y0 = 0x36; r[0].x1 = 0xdc; r[0].y1 = 0xd2;
    r[0].c0 = 0; r[0].c1 = 0xff; r[0].c2 = 5;
    r[1].x0 = 0x2d; r[1].y0 = 0x36; r[1].x1 = 0xc3; r[1].y1 = 0xd2;
    r[1].c0 = 0; r[1].c1 = 0xff; r[1].c2 = 9;
    fcc.P_425480::P_425480(r, 2);
    fd4.f0 = 0xb;
    char *s = g_txt_425480;
#if U9_VER >= 118
    if (fc8) { f7108e0_425480(fc8); fc8 = 0; }
#else
    if (fc8) f7108e0_425480(fc8);
    fc8 = 0;
#endif
    if (s) { fc8 = (char *)f7108f0_425480(strlen(s) + 1); strcpy(fc8, s); }
    fd4.Paginate(&fcc, &fc8, 1, 0);
    int t = fd4.f1c + 1;
    fd4.f68 = t; fd4.f6c = t;
    fd4.Rewind();
    f7c = 1;
}
