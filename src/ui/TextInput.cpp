// vc5flags: /Oa
#include "ui/TextInput_7533E8.h"
#include "ui/TextInput_5C8500.h"
#ifdef U9_JP
int __fastcall Font_GetLineHeight(unsigned);        // jp 5CAD90
int __fastcall Font_GetCharWidth(unsigned c);       // jp 5CAD80
#endif

/* Pk_O1j: fun_005c83b0 (O1j_sonnet) */
struct RB_5C83B0 { int a, b, c, d; void set(int a_, int b_, int c_, int d_) { a = a_; b = b_; c = c_; d = d_; } };
// 5C83B0 TextInput::TextInput: Constructor: one-line input field on a given buffer with a largest length.
TextInput::TextInput(int a1, int a2, char *buf, int n, int w, const char *src, int p84, int pa4, int pa0)
    : Base_00753EE0(Cfg_00753EE0(a1 | 0x60000, ~(a1 | 0x60000), 0), a2, 0x3e), m88(0) {
i74 = n; p9c = buf; i84 = p84; b6c = 0x20; ia4 = pa4; ia0 = pa0;
    if (src) strcpy(p9c, src);
#ifdef U9_JP
    m88.a = 0; RB_5C83B0 t; t.d = Font_GetLineHeight('A') + 2;t.c = w;t.b = 0;t.a = 0;
#else
G60_007533E8 *g = g_G60_007533E8; m88.a = 0; RB_5C83B0 t; t.c = w;t.b = 0;t.a = 0;t.d = g->i8 + g->p->w4 + 2;
#endif
 *(RB_5C83B0 *)&r2c = t; TextInput::SetText(1, 0);
    m8940();
    AddWantedKeys(this, -1, 0);
    m8e40();
}

/* Pk_S9e: fun_005c8500, fun_005c8860, fun_005c89b0, fun_005c8a60, fun_005c8e40, fun_005c8f00 (S9e_sonnet) */
/* fun_005c8a60 (promote_one) */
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
typedef int zp16;
typedef int zp17;
typedef int zp18;
typedef int zp19;
typedef int zp20;
typedef int zp21;
typedef int zp22;
typedef int zp23;
typedef int zp24;
typedef int zp25;
typedef int zp26;
typedef int zp27;
typedef int zp28;
typedef int zp29;
typedef int zp30;
typedef int zp31;
typedef int zp32;
typedef int zp33;
typedef int zp34;
typedef int zp35;
typedef int zp36;
typedef int zp37;
typedef int zp38;
typedef int zp39;
typedef int zp40;
typedef int zp41;
typedef int zp42;
typedef int zp43;
typedef int zp44;
int TextInput::vf008(Msg_007533E8 *m) {
    switch (m->code) {
    case 0x10000:
        m89b0(m);
        return 0;
    case 4: {
        TextInput *e = g_Focus_007533E8;
        m8e40();
        if (e && (e->f24->b3c & 1))
            e->v38(&e->r2c);
        f24->s18.m44e0(this);
        m89b0(m);
        return 0;
    }
    case 2:
        f28 &= 0xfffefffe;
        i98 = m8860(m->a - r2c.l);
        Refresh();
        return 0;
    }
    return 0;
}

// 5C8500 TextInput::~TextInput: Destructor: gives the keyboard focus up.
TextInput::~TextInput() {
    if (g_Focus_007533E8 == this) g_Focus_007533E8 = 0;
}

// 5C8860 TextInput::GetIndexAtX: Returns the number of the character next to an x place.
int TextInput::m8860(int x) {
    int acc = 2, prev = 0;
    int i = i80;
    {
        while (acc < x) {
            if (i >= i70) break;
#ifdef U9_JP
            // A fault of the original: the letter itself is used as an address, so a click into the text of a field ends the game (read of 0x20..0xFF).
            int w = Font_GetCharWidth(*(unsigned char *)p9c[i]);
#else
            FeS9 *e = m88.a < g_nfontsS9 ? g_fontsS9 + m88.a : g_fontsS9;
            unsigned char c = p9c[i];
            int w;
            if (c >= 0x20) {
                int *g = e->f == 0 ? 0 : (int *)((char *)e->f + e->f->g[c - 0x20].off);
                w = e->base + (*g & 0xff);
            } else {
                int *g = e->f == 0 ? 0 : (int *)((char *)e->f + e->f->g[0].off);
                w = (e->base + (*g & 0xff)) * 4;
            }
#endif
            prev = acc;
            acc += w;
            i++;
        }
    }
#ifdef U9_JP
    if (i == i70) return i70;
    if (x - prev <= acc - x) i--;
    return ((i < 0) - 1) & i;
#else
    if (i != i70) {
        if (x - prev <= acc - x) i--;
        return ((i < 0) - 1) & i;
    }
    return i70;
#endif
}

// 5C89B0 TextInput::DragCaret: Moves the caret to the mouse and lengthens the selection when a shift key is down.
void TextInput::m89b0(Msg_007533E8 *m) {
    int e = i98;
    if (IsPointInRect(m)) {
        e = m8860(m->a - r2c.l);
    } else if (m->a > r2c.r) {
        if (e < i70) {
            e++;
            if (!m87e0(e)) i80++;
        }
    } else if (m->a < r2c.l) {
        if (e > 0) {
            e--;
            if (e < i80) i80 = e;
        }
    } else
        return;
    if (m->f14 & 4) goto fl;
    if (m->f14 & 0x1800) {
fl:
        if (e < i7c) i78 = e;
        else i7c = e;
    } else {
        i78 = e;
        i7c = e;
    }
    i98 = e;
    Refresh();
}

// 5C8E40 TextInput::TakeFocus: Makes this field the one that gets the keys.
void TextInput::m8e40() {
    g_Focus_007533E8 = this;
    f24->s18.m44e0(this);
    f28 |= 0x820000;
}

// 5C8F00 TextInput::Refresh: Marks the field to be drawn again.
void TextInput::Refresh() { v38(&r2c); }

/* Pk_O1j: fun_005c85d0 (O1j_sonnet) */
typedef int zp0;
typedef int zp1;
typedef int zp2;
inline int rw_5C85D0(Rect_007533E8 *r) { return r->r - r->l; }
inline int rh_5C85D0(Rect_007533E8 *r) { return r->b - r->t; }
inline int rwv_5C85D0(int l, int r) { return r - l; }
#define W rw_5C85D0(&r2c)
#define H rh_5C85D0(&r2c)
inline void mv_5C85D0(M_007423C8 *m, int x, int y) { m->b = x; m->c = y; }
inline void mz_5C85D0(M_007423C8 *m, int x, int y, int s) { m->b = x; m->c = y; Printf(m, s); }
struct RB_5C85D0 { int a, b, c, d; };
// 5C85D0 TextInput::Draw: Draws frame, selection, text and caret.
void TextInput::Draw(int a, int b, int c) {
    switch (ia0) {
    case 1:
        g_objG->rect20(R4_007533E8(b, c, W + b - 1, H + c - 1), (unsigned short)g_pcol5D[5]);
        break;
    case 0:
        g_objG->rect20(R4_007533E8(b, c, W + b - 1, H + c - 1), (unsigned short)g_pcol5D[0]);
{ RB_5C85D0 t; t.c = W + b - 2;t.a = b + 1;t.b = c + 1;t.d = H + c - 2; g_objG->rect24(*(R4_007533E8 *)&t, (unsigned short)g_pcol5D[5]);}
        break;
    }
    m8940();
    if (g_Focus_007533E8 == this && i78 < i7c) {
int x1 = m87e0(i78); int x2 = m87e0(i7c); { RB_5C85D0 t; t.c = x2 + b;t.a = x1 + b + 1;t.b = c + 1;t.d = H + c - 2; g_objG->rect24(*(R4_007533E8 *)&t, (unsigned short)g_pcol5D[8]);}
    }
#ifdef U9_JP
mv_5C85D0(&m88, b + 3, H + c - 3);
#else
mv_5C85D0(&m88, b + 3, H + c - 1);
#endif
    Printf(&m88, i80 + (int)p9c);
    if (g_Focus_007533E8 == this) {
        int x = m87e0(i98) + b;
#ifdef U9_JP                    // the caret has the colour of the frame
        g_objG->line(x, c + 2, x, H + c - 2, (unsigned short)g_pcol5D[5]);
#else
        g_objG->line(x, c + 2, x, H + c - 2, (unsigned short)g_pcol5D[0]);
#endif
    }
}
