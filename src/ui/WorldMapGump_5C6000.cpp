// vc5flags: /Oa
/* Pk_D3f: fun_005c6000, fun_005c7570, fun_005c75c0, fun_005c92f0, fun_005c9340, fun_005cf9e0, fun_005d0860, fun_005d2e50, fun_005d2e60, fun_005d3ce0, fun_005d5180 (D3f_sonnet) */
#include "ui/WorldMapGump_5C6000.h"
// 88 filler declarations: they set the operand order in 5D0860 and 5D3CE0 (85-91 fit)
typedef int zp0_D3f, zp1_D3f, zp2_D3f, zp3_D3f, zp4_D3f, zp5_D3f, zp6_D3f, zp7_D3f, zp8_D3f, zp9_D3f, zp10_D3f;
typedef int zp11_D3f, zp12_D3f, zp13_D3f, zp14_D3f, zp15_D3f, zp16_D3f, zp17_D3f, zp18_D3f, zp19_D3f, zp20_D3f, zp21_D3f;
typedef int zp22_D3f, zp23_D3f, zp24_D3f, zp25_D3f, zp26_D3f, zp27_D3f, zp28_D3f, zp29_D3f, zp30_D3f, zp31_D3f, zp32_D3f;
typedef int zp33_D3f, zp34_D3f, zp35_D3f, zp36_D3f, zp37_D3f, zp38_D3f, zp39_D3f, zp40_D3f, zp41_D3f, zp42_D3f, zp43_D3f;
typedef int zp44_D3f, zp45_D3f, zp46_D3f, zp47_D3f, zp48_D3f, zp49_D3f, zp50_D3f, zp51_D3f, zp52_D3f, zp53_D3f, zp54_D3f;
typedef int zp55_D3f, zp56_D3f, zp57_D3f, zp58_D3f, zp59_D3f, zp60_D3f, zp61_D3f, zp62_D3f, zp63_D3f, zp64_D3f, zp65_D3f;
typedef int zp66_D3f, zp67_D3f, zp68_D3f, zp69_D3f, zp70_D3f, zp71_D3f, zp72_D3f, zp73_D3f, zp74_D3f, zp75_D3f, zp76_D3f;
typedef int zp77_D3f, zp78_D3f, zp79_D3f, zp80_D3f, zp81_D3f, zp82_D3f, zp83_D3f, zp84_D3f, zp85_D3f, zp86_D3f, zp87_D3f;
#pragma intrinsic(strlen, strcpy)
// 5C6000 TextLayout::TextLayout: Unused constructor that only sets the place.
Sink_5C6000_D3f::Sink_5C6000_D3f(int x, int y)
{
    SetPosition(x, y);
}
// 5C7570 TextPaginator::FindStepWithFlags: Unused. Walks through the steps from one index towards another until a flag fits; returns the index.
int Lx_5C7570_D3f::FindStepWithFlags(int a, int b, int from, int to)
{
    int step = 1;
    if (to < from) step = -1;
    int i = from;
    while (i > to) {
        if (g_ops_5C7570_D3f[ev[i]].flags & (a == b)) break;
        i += step;
    }
    return i;
}
// 5C75C0 TextPaginator::FindStep: Unused. Walks through the steps until one of a given kind; returns the index.
int Lx_5C7570_D3f::FindStep(int c, int from, int to)
{
    int step = 1;
    if (to < from) step = -1;
    while (from > to) {
        if (ev[from] == c) break;
        from += step;
    }
    return from;
}
// 5C92F0 ContainerGump_SaveLayouts: Unused. Writes version 1 and the table of window layouts to the save game.
int __fastcall ContainerGump_SaveLayouts(int f)
{
    int ver = 1;
    g_sv_5C92F0_D3f->Write(&ver, 4, 1, f);
    g_sv_5C92F0_D3f->Write(g_tab_5C92F0_D3f, 0x30, g_ntab_5C92F0_D3f, f);
    return 1;
}
// 5C9340 ContainerGump_LoadLayouts: Unused. Reads what SaveLayouts wrote; returns 0 for a newer version.
int __fastcall ContainerGump_LoadLayouts(int f)
{
    int ver;
    g_sv_5C92F0_D3f->Read(&ver, 4, 1, f);
    if (ver > 1) return 0;
    g_sv_5C92F0_D3f->Read(g_tab_5C92F0_D3f, 0x30, g_ntab_5C92F0_D3f, f);
    return 1;
}
// 5CF9E0 PanelGump::SetFont: Unused. Sets the number of the font for the title.
void Set_5CF9E0_D3f::SetFont(int v) { m8c = v; }
#if U9_VER < 118                // padding: 6 unused names, only for the operand order of 1.07
typedef int zp107_0; typedef int zp107_1; typedef int zp107_2; typedef int zp107_3; typedef int zp107_4; typedef int zp107_5;
#endif
#if U9_VER < 107             // padding: nine unused names give the order of 1.05
typedef int zq0; typedef int zq1; typedef int zq2; typedef int zq3; typedef int zq4; typedef int zq5; typedef int zq6; typedef int zq7; typedef int zq8;
#endif
// 5D0860 WorldMapGump::DrawPlaceName: Unused. Writes a text centered at a place of the world on the map.
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8;
#endif
void Map_5D0860_D3f::DrawPlaceName(int x, int y, const char *text)
{
    Fn_5D0860_D3f *g = font_D3f(m9c.a);
    int h = g->c + g->fd->h;
    int x0 = m88->x0, y0 = m88->y0, x1 = m88->x1, y1 = m88->y1;
    float w = x1 - x0;
    float t = y1 - y0;
    float fx = (x - x0) / w;
    float fy = (0x20000 - y0 - y) / t;
    fx *= 540.0f;
    fy *= 413.0f;
    int sx = (int)fx + 50;
    int sy = (int)fy + 33;
    int tw = font_D3f(m9c.a)->GetTextWidth(text);
    M_5D0860_D3f *m = &m9c;
    m->x = m2c - tw / 2 + sx;
    m->y = m30 + sy + h;
    Printf(m, text);
}
// 5D2E50 ListBox::EnableScrollEvents: Unused. The list then reports scrolling to its parent.
void Flg_5D2E50_D3f::EnableScrollEvents() { m88 = 1; }
// 5D2E60 ListBox::DisableScrollEvents: Unused. Switches that report off.
void Flg_5D2E50_D3f::DisableScrollEvents() { m88 = 0; }
// 5D3CE0 TextButton::SetText: Unused. Changes the text and centers it.
void Btn_5D3CE0_D3f::SetText_5D3CE0(const char *s)
{
    R4_D3f r, q;
    strcpy(buf7c, s);
    r.r = r2c.r - r2c.l;
    r.b = r2c.b - r2c.t;
    r.t = 0;
    r.l = 0;
    p90 = buf7c;
    m.Wrap(&p90, 1, &r, 1, 0, 0, 1);
    int **d = *m.d;
    m.MeasureLines(&q, (int)*d, *d[-1]);
    m.e = ((r.r - q.r) - (r.l - q.l)) >> 1;
    m.f = ((r.b - q.b) - (r.t - q.t)) >> 1;
}
// 5D5180 ButtonGump::ButtonGump: Constructor of a button with a pressed look. Unused.
Drag_5D5180_D3f::Drag_5D5180_D3f(unsigned char c, int o) : Mid_5D5180_D3f(c, o)
{
    g_flag_5D5180_D3f = 0;
}
