#pragma once
#ifdef U9_JP
#include "ui/FontJP.h"
#endif
// O11a: text layout scanner of 0x5C6B10 (same object as Lx_5C62C0 in Area_5C62C0.h: never include both)
struct Gq_f { unsigned info; };
struct Tq_f { int off, pad; };
struct Dq_f { int _0; unsigned short h; short _6; int _8[2]; Tq_f tab[1]; };
struct Fnt_5C6090 {
    Dq_f *data;
    int spacing;
    int c;
    Gq_f *glyph(int i) { return data == 0 ? 0 : (Gq_f *)((char *)data + data->tab[i].off); }
    int GetAscent();
    int full() { return data->h + c; }
    int Text_LookUpMacro(unsigned char **);
    int GetTextWidth(const unsigned char *);
    int adv(unsigned char ch) {
        int w;
        if (ch >= 0x20)
            w = (glyph(ch - 0x20)->info & 0xff) + spacing;
        else
            w = ((glyph(0)->info & 0xff) + spacing) * 4;
        return w;
    }
};
extern Fnt_5C6090 *g_fnt_5C6090;            // 0x1325A60
extern int g_nfnt_5C6090;                   // 0x1325A64
inline Fnt_5C6090 *fnt_5C6090(int k) { return k < g_nfnt_5C6090 ? &g_fnt_5C6090[k] : g_fnt_5C6090; }
struct Rt_5C62C0 { int x0, y0, x1, y1; void set(int v) { y1 = v; } };
struct Ls_5C69B0 {
    int n;
    int CountColumns(int);
    void GetColumnOrigin(int *, int *, int, int);
    int FitLine(Rt_5C62C0 *, int, int);
};
struct Rs_5C62C0 { int w; char *p; int a; char *b; };
struct Lx_5C62C0 {
    int w, x, y;            // +0 +4 +8
    int _0c; Ls_5C69B0 *ls; int nl;        // +c +10 +14
    char **lines;           // +18
    int n1c, n20, line, col; // +1c +20 +24 +28
    Rs_5C62C0 MeasureSpaces();
    Rs_5C62C0 MeasureWord();
    unsigned char *AddStep(int);
    unsigned char *GetUndoData();
    void AddTextRun(unsigned char, int);
    void UndoToEvent(int);
    void LayoutLine();
};

