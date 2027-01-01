#ifndef O18A_5C7870_H
#define O18A_5C7870_H
// O11a: line scanner of the UI text layout, 0x5C7870 (TL_5C7840 in Area_5C7840.h, Line_5C7E50 in 5C7E50.h: same object)
struct Glyph_5C7870 { int info; };
struct GlyphRow_5C7870 { int off, pad; };
struct FontFile_5C7870 { int _0; unsigned short h; short _6; int _8[2]; GlyphRow_5C7870 tab[1]; };
Glyph_5C7870 *__fastcall Font_GetGlyph(FontFile_5C7870 *f, int i);        // 0x5C8390
struct Font_5C7870 {
    FontFile_5C7870 *data;
    int spacing;
    int c;
    Glyph_5C7870 *glyph(int i) { return data == 0 ? 0 : (Glyph_5C7870 *)((char *)data + data->tab[i].off); }
    int GetAscent();
    int full() { return data->h + c; }
    int adv(unsigned char ch) {
        int w;
        if (ch >= 0x20) w = (glyph(ch - 0x20)->info & 0xff) + spacing;
        else w = ((glyph(0)->info & 0xff) + spacing) * 4;
        return w;
    }
    int adv1(unsigned char ch) {
        int w;
        if (ch >= 0x20) w = (Font_GetGlyph(data, ch - 0x20)->info & 0xff) + spacing;
        else w = ((Font_GetGlyph(data, 0)->info & 0xff) + spacing) * 4;
        return w;
    }
};
extern Font_5C7870 *g_fnt_5C7870;            // 0x1325A60
extern int g_nfnt_5C7870;                    // 0x1325A64
inline Font_5C7870 &fnt__(int k) { return k < g_nfnt_5C7870 ? g_fnt_5C7870[k] : g_fnt_5C7870[0]; }
inline Font_5C7870 *fnt_5C7870(int k) { return &fnt__(k); }
#ifdef U9_JP
struct Rect_5C7870 { int x0, y0, x1, y1; };
#else
struct Rect_5C7870 { int x0; volatile int y0; int x1, y1; };
#endif
struct State_5C7870 {                       // 40-byte scan state
    unsigned char *p;
    int x, y, font;
    Rect_5C7870 r;                          // +10
    unsigned char col;                      // +20
    int m24;
};
struct Ent_5C7870 { char _0[0x14]; };
struct Line_5C7870 {
    unsigned char *end;
    State_5C7870 s;                         // +4
    State_5C7870 brk[4];                    // +2c, possible break positions
    void mark(int k, State_5C7870 *st) { brk[k] = *st; while (k > 0) { k--; brk[k] = *st; } }
    void UseBreak(State_5C7870 *);              // 0x5C7840
    void scan(State_5C7870 *st, Rect_5C7870 *clip, Ent_5C7870 *ents, int n);
};
void __fastcall TextLine_ShrinkAroundObstacles(Rect_5C7870 *, Ent_5C7870 *, int);
void __cdecl Debug_Print_556480_10_556480_11_556480_12_556480_13_556480_14(const char *);
#endif
