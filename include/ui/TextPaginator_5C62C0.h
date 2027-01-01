#pragma once
#ifdef U9_JP
#include "ui/FontJP.h"
#endif
struct Rt_5C62C0 { int x0, y0, x1, y1; char ov(const Rt_5C62C0 *); };
struct Op_5C62C0 { int a, b, c, d; };
extern Op_5C62C0 g_ops_5C62C0[];            // 0x7A1770, 16-byte records
struct Gl_5C62C0 { int off, pad; };
struct Org_5C5B10 { int a, x, y; };
extern Org_5C5B10 *g_org_5C5B10;
extern char s_Bad_5C5C00[];
extern char s_Inv_5C7090[];
extern char s_Inv_5C7420[];
struct Fd_5C62C0 { Gl_5C62C0 g[1]; };
struct FG_5C62C0 { Fd_5C62C0 *fd; int b; int c; int GetTextWidth(const unsigned char *); int GetAscent();
    char *DrawGlyph(int, int, unsigned char);
    int adv(unsigned char ch) {
        if (ch >= 0x20) return b + (*(int *)glyph(ch) & 0xff);
        return (b + (*(int *)tabGlyph() & 0xff)) * 4;
    }
    int height() { return *(unsigned short *)((char *)fd + 4); }
    unsigned char *tabGlyph() { return !fd ? 0 : (unsigned char *)fd + *(int *)((char *)fd + 0x10); }
    unsigned char *glyph(unsigned char ch) { return !fd ? 0 : (unsigned char *)fd + *(int *)((char *)fd + ch * 8 - 0xf0); }
};
extern FG_5C62C0 *auto_01325a60;
extern int auto_01325a64;
void *operator new(unsigned);
void operator delete(void *);
void Debug_Print_556480_10_556480_11(char *);
struct Rc_5C62C0 { int a, b, c, d; };
struct Ls_5C69B0;
struct Rs_5C62C0 { int w; char *p; int a, b; };
extern char s_Inv_5C6680[];
extern char s_Inv_5C7230[];
struct It_5C5B10 { int end; const char *s; int x, y, w; };
struct Lx_5C62C0 {
    int w;              // +0
    int x, y;           // +4 +8
    char _0c[4];
    Ls_5C69B0 *ls;     // +10
    int nl;            // +14
    char **lines;       // +18
    int n1c, n20;       // +1c +20
    int line;           // +24
    int col;            // +28
    int idx;            // +2c
    int f30;            // +30
    unsigned char *ev;  // +34
    unsigned char *b38; // +38
    unsigned char *b3c; // +3c
    int cap40, cap44, cap48;
    int f4c;
    unsigned char *GetUndoData();
    unsigned char *GetStepData();
    void MeasureWord(int *);
    unsigned char *AddStep(int);
    int PlayStep(int);
    int GetCharAtPoint(unsigned, int, int, int *);
    void DrawText_5C5C00(const char *, int);
    void MeasureText(Rc_5C62C0 *, const char *, int);
    void Rewind();
    void UndoStep();
    void DrawLines(It_5C5B10 *, It_5C5B10 *);
    void MeasureLines(Rc_5C62C0 *, It_5C5B10 *, It_5C5B10 *);
    void DrawPage(int);
    int GetCharPosition(int, int *, int *, int *);
    int CountLines();
    Rs_5C62C0 MeasureSpaces();
    void UndoToEvent(int);
    void AddTextRun(unsigned char, int);
};
struct En_5C6970 {
    Rt_5C62C0 r;
    unsigned char lo, hi, fl, pad;
    int IsOnPage(int);
};
struct Ls_5C69B0 {
    int n;
    En_5C6970 *e;
    int CountColumns(int);
    En_5C6970 *GetColumn(int, int);
    void GetColumnOrigin(int *, int *, int, int);
    int FitLine(Rt_5C62C0 *, int, int);
};
void __fastcall TextLine_ShrinkAroundObstacles(Rt_5C62C0 *, En_5C6970 *, int);
void __fastcall f6b10_5C62C0(Lx_5C62C0 *);
struct Pt_5C62C0 { long x, y; Pt_5C62C0(long a, long b) { x = a; y = b; } };
extern unsigned char (__stdcall *g_PtInRect_5C62C0)(const Rc_5C62C0 *, Pt_5C62C0);
void __stdcall f6190_5C62C0(unsigned char **);
inline FG_5C62C0 *font_5C5B10(int k) { return k < auto_01325a64 ? &auto_01325a60[k] : auto_01325a60; }
