// vc5flags: /Oa
#include "ui/Gump_5C4FB0.h"
#include "ui/Gump_5C5040.h"
#include "ui/TextLayout_5C5060.h"
#ifdef U9_JP
#include "ui/FontJP.h"
#endif

// 5C4FB0 Gump::WantsKey: Returns 1 if a key is in the list of wanted keys.
int Wid_5C4FB0::WantsKey(Ev_5C4FB0 *e) {
    int *p = ids;
    if (p) {
        int v = *p;
        if (v == -1) return 1;
        while (v) {
            p++;
            if (e->id == v) return 1;
            v = *p;
        }
    }
    return 0;
}

// 5C50B0 not named: Asks the children through slot 024, which no class implements; returns 1 if one answers. No caller found.
int Wid_5C4FB0::f50b0(int a) {
    Wid_5C4FB0 *n = 0;
    while (1) {
        n = (n == 0) ? kids : n->nxt;
        int t = n != 0;
        if (!(t & 0xff)) break;
        if (n->vf024(a) != 0) return 1;
    }
    return 0;
}

// 5C5160 Gump::TakeRedrawFlag: Returns 1 if the gump or a child has to be drawn again and clears the marks.
int Wid_5C4FB0::TakeRedrawFlag() {
    int r = 0;
    if (mark != 0) {
        mark = 0;
        r = 1;
    } else {
        Wid_5C4FB0 *n = 0;
        while (1) {
            n = (n == 0) ? kids : n->nxt;
            int t = n != 0;
            if (!(t & 0xff)) break;
            if (n->mark != 0) { r = 1; break; }
        }
    }
    if (r != 0) {
        Wid_5C4FB0 *n = 0;
        while (1) {
            n = (n == 0) ? kids : n->nxt;
            int t = n != 0;
            if (!(t & 0xff)) break;
            n->mark = 0;
        }
    }
    if (r == 0) return vf058();
    return r;
}

// 5C5590 JournalButton::Flash: Starts one of the two flash animations with a given speed and raises the button.
void Wid_5C4FB0::Flash(int a, char c) {
    if (flags & 1) {
        f78 = 1;
        f79 = c;
        unsigned t = g_GetTickCount_5C4FB0();
        f7c = a;
        f80 = t;
        mgr->RaiseChild(this);
    }
}

// 5C58B0 TextLayout::CenterLine: Measures a text and places it in the middle of a width; returns the height. No caller found.
int Txt_5C58B0::CenterLine(int, int, unsigned w) {
    S_5C58B0 s(x);
    Rect_5C58B0 r;
    s.MeasureText(&r, text, -1);
    off4 = (w - r.r) >> 1;
    off8 = -r.t;
    return r.b - r.t;
}

// 5C5AD0 TextLayout::Printf: Formats a text (at most 1023 characters, no check) and prints it at the present place.
void Printf(S_5C58B0 *s, const char *fmt, ...) {
    char buf[0x400];
    vsprintf(buf, fmt, (char *)&fmt + 4);
    s->DrawText_5C5C00(buf, -1);
}

// 5C5A80 Font::DrawGlyph: Draws one character at a place and returns its picture, or null for a control character.
char *Face_5C5A80::DrawGlyph(int a, int b, int c) {
    if ((unsigned char)c >= 0x20) {
        char *p = fd == 0 ? 0 : (char *)fd + fd->g[(unsigned char)c - 0x1e].off;
        if ((unsigned char)c > 0x20) g_objG_5C5940->DrawSprite((int)p, a, b);
        return p;
    }
    return 0;
}

// 5C5FE0 Font::GetAscent: Returns the height of the font above the base line.
int Face_5C5A80::GetAscent() {
#ifdef U9_JP
    return Font_GetAscent(' ');
#else
    char *p = fd == 0 ? 0 : (char *)fd + fd->g[0x5e].off;
    return ((Gl_5C5FE0 *)p)->f10;
#endif
}

// 5C6030 TextPaginator::UndoToEvent: Takes back layout steps until one of the given kind.
void Lex_5C6030::UndoToEvent(int c) {
    for (;;) {
#ifdef U9_JP                    // buf and pos have their names the wrong way round: +34 is the list, +2c the index
        unsigned char *b = (unsigned char *)pos;
        int v = b[(int)buf];
#else
        unsigned char *b = (unsigned char *)buf;
        int v = b[pos];
#endif
        if (v == c) break;
        UndoStep();
    }
}

// 5C6070 TextPaginator::UndoToIndex: Takes back layout steps until the list has the given length.
void Lex_5C6030::UndoToIndex(int n) {
    while ((int)buf > n) UndoStep();
}

/* Pk_O12f: fun_005c5040 (O12f_sonnet) */
// 5C5040 Gump::PostEvent: Puts an event into the queue of the dispatcher.
int Win_O12f_5C5040::PostEvent(Ev_O12f_5C5040 *e) { return g_Mgr_O12f_5C5040->PostEvent(e); }

/* Pk_D3e: fun_005c5060, fun_005c5b70 (D3e_sonnet) */
// 5C5060 Gump::PostUnhandledEvent: Unused. Passes an event to the empty function of the dispatcher.
void __stdcall PostUnhandledEvent(int a, int b) { g_mg_D3e->OnUnhandledEvent(a, b); }
// 5C5B70 TextLayout::DrawLinesClipped: Unused. Like DrawLines, but only between an upper and a lower edge.
void Tx_D3e::DrawLinesClipped(Run_D3e *p, Run_D3e *e, int top, int bottom)
{
    int ox = x, oy = y;
    while (y < top && p < e) { x = p->dx + ox; y = p->dy + oy; p++; }
    for (; p < e; p++) {
        x = p->dx + ox;
        y = p->dy + oy;
        if (y > bottom) break;
        w = p->w;
        DrawText_5C5C00(p->s, p->end);
    }
    x = ox;
    y = oy;
}
