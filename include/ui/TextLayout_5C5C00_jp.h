/* as TextLayout_5C5C00_2.h, for the Japanese version */
#pragma once
#include "ui/FontJP.h"
struct FontGlyph {                // 12 bytes, 0x1328C18
    signed char x, y;           // place of the picture relative to the pen
    signed char w, h;
    signed char advance;        // to the next letter
    signed char pitch;          // bytes per row; one byte holds two dots
    unsigned char *bits;        // +8
};

/* small local view of Lx_5C62C0 (Area_5C62C0.h has too many declarations for these functions) */
struct Gq_5C5C00 { unsigned info; };
struct Tq_5C5C00 { int off, pad; };
struct Dq_5C5C00 { int _0; unsigned short h; short _6; int _8[2]; Tq_5C5C00 tab[1]; };
struct FG_5C62C0 {
    Dq_5C5C00 *data;
    int spacing;
    int c;
    int GetAscent();
    char *DrawGlyph(int, int, unsigned char);
    int DrawChar(int x, int y, int ch, unsigned short color);
    Gq_5C5C00 *glyph(int i) { return data == 0 ? 0 : (Gq_5C5C00 *)((char *)data + data->tab[i].off); }
    int height() { return data->h; }
    int glyphWidth(char *g) { return spacing + (*(int *)g & 0xff); }
    int tab4() { return ((glyph(0)->info & 0xff) + spacing) * 4; }
    int adv(unsigned char ch) {
        int w;
        if (ch >= 0x20)
            w = (glyph(ch - 0x20)->info & 0xff) + spacing;
        else
            w = ((glyph(0)->info & 0xff) + spacing) * 4;
        return w;
    }
};
extern FG_5C62C0 *auto_01325a60;
extern int auto_01325a64;
inline FG_5C62C0 *fnt_5C5C00(int k) { return k < auto_01325a64 ? &auto_01325a60[k] : auto_01325a60; }
struct Rc_5C62C0 { int a, b, c, d; };
struct Org_5C5B10 {            // the surface that is drawn on
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void PutPixel(int x, int y, unsigned short color, int cover);       // +3c
    int x, y;
};
extern Org_5C5B10 *g_org_5C5B10;            // 0x1336AF4
extern unsigned char *g_pal_jp;              // 0x7A4648, numbers of the text colours
extern unsigned short g_color_jp;                     // 0x13283B0
extern unsigned short g_shadow_jp;                    // 0x7A3EF0, 0xFFFF: none
extern char s_Bad_5C5C00[];
void Debug_Print_556480_10_556480_11(char *);
struct Lx_5C62C0 {
    int w, x, y;            // +0 +4 +8
    void DrawText_5C5C00(const char *, int);
    void MeasureText(Rc_5C62C0 *, const char *, int);
};
