// vc5flags: /Oa
/* Pk_O3b: fun_005cf900, fun_005cf990, fun_005cf9f0, fun_005cfab0, fun_005cfac0 (O3b_sonnet) */
#include "ui/PanelGump.h"
#include "ui/TextInput_5C8500.h"
extern "C" int __cdecl vsprintf(char *, const char *, char *);
struct S_5C58B0;
void __cdecl Printf(S_5C58B0 *, const char *, ...);
// 5CFAC0 PanelGump_PrintTitle: Prints a formatted text at the upper edge of a panel (512 bytes, no check).
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39,zjp40,zjp41,zjp42,zjp43,zjp44,zjp45;
#endif
void __cdecl PanelGump_PrintTitle(PanelGump *p, int a, int b, char *fmt, ...) {
    char buf[0x200];
    M8c_00753950 *m = &p->m8c;
    FeS9 *e = m->a < g_nfontsS9 ? g_fontsS9 + m->a : g_fontsS9;
    int y = p->f30;
    m->b = p->f2c + a;
    y += e->c8;
    m->c = e->f->w4 + (b + y);
    vsprintf(buf, fmt, (char *)(&fmt + 1));
    Printf((S_5C58B0 *)m, buf);
}
/* Pk_S9e: fun_005cf990, fun_005cfab0 (S9e_sonnet) */
/* PanelGump: fun_005cfab0 (Z22k_sonnet) */

// 5CFAB0 PanelGump::OnMouse: Runs the base function (dragging).
int PanelGump::vf008(Msg_DraggableGump *m) { return DraggableGump::vf008(m); }

// 5CF990 PanelGump::~PanelGump: Destructor: frees the text part.
PanelGump::~PanelGump() {}
// 5CF900 PanelGump::PanelGump: Constructor: draggable gray panel with a color, base of simple windows.
PanelGump::PanelGump(Id_007536A0 id, Obj90_007536A0 *o, V4_00753950 r, char e)
    : DraggableGump(id, o)
{
    *(int *)((char *)this + 0x28) |= 0x100000;
    *(V4_00753950 *)((char *)this + 0x2c) = r;
    f80 = e;
    f88 = 0;
    m8c.a = 0;
}
struct Rq_5CF9F0 { int l, t, r, b; };
struct Bev_5CF9F0 { void Panel_DrawFlat(Rq_5CF9F0, char); void f760(Rq_5CF9F0, char); };
struct Vt_5CF9F0 {
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
    virtual void s30(); virtual void s34(int, int, int);
};
// 5CF9F0 PanelGump::Draw: Draws the panel raised or flat, then its children.
void PanelGump::Draw_5CF9F0(int a, int b, int c) {
    Bev_5CF9F0 t;
    Rq_5CF9F0 r = *(Rq_5CF9F0 *)&f2c;
    ((Rect5D *)&r)->MoveTo(b, c);
    if (f88) t.Panel_DrawFlat(r, f80);
    else t.f760(r, f80);
    ((Vt_5CF9F0 *)this)->s34(a, b, c);
}
