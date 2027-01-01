// vc5flags: /Oa
#ifdef U9_JP
typedef int zj0,zj1,zj2,zj3,zj4,zj5,zj6,zj7,zj8,zj9,zj10,zj11,zj12,zj13,zj14,zj15,zj16,zj17,zj18,zj19,zj20,zj21,zj22,zj23,zj24,zj25,zj26,zj27,zj28,zj29,zj30,zj31,zj32,zj33,zj34,zj35,zj36,zj37,zj38,zj39,zj40,zj41,zj42,zj43,zj44,zj45,zj46,zj47,zj48,zj49,zj50,zj51,zj52,zj53,zj54,zj55,zj56,zj57,zj58,zj59,zj60,zj61,zj62,zj63,zj64,zj65,zj66,zj67,zj68,zj69,zj70,zj71,zj72,zj73,zj74,zj75,zj76,zj77,zj78,zj79,zj80,zj81,zj82,zj83,zj84,zj85,zj86,zj87,zj88,zj89,zj90,zj91,zj92,zj93,zj94,zj95,zj96,zj97,zj98,zj99,zj100,zj101,zj102,zj103,zj104,zj105,zj106,zj107,zj108,zj109;      // padding: only the number of symbols counts
#include "ui/TextLayout_5C5C00_jp.h"
// jp 5C6B90 Font::DrawChar: Draws one letter with soft edges and, where the font has one, a shadow one dot to the right and below; returns its width.
int FG_5C62C0::DrawChar(int x, int y, int ch, unsigned short color) {
    FontGlyph *g = Font_GetLetter(ch);
    int h = g->h;
    int w = g->w;
    int top = y + g->y - Font_GetAscent(ch);
    for (int row = 0; row < h; row++) {
        int off = row * g->pitch;
        int i;
        for (i = 0; i < w / 2; i++) {
            unsigned char b = g->bits[off + i];
            int hi = b >> 4;
            int lo = b % 16;
            if (g_shadow_jp != 0xffff) {
                if (hi) g_org_5C5B10->PutPixel(x + g->x + i * 2 + 1, top + row + 1, g_shadow_jp, 4);
                if (lo) g_org_5C5B10->PutPixel(x + g->x + i * 2 + 2, top + row + 1, g_shadow_jp, 4);
            }
            if (hi) g_org_5C5B10->PutPixel(x + g->x + i * 2, top + row, color, hi);
            if (lo) g_org_5C5B10->PutPixel(x + g->x + i * 2 + 1, top + row, color, lo);
        }
        if (g->w % 2) {
            int hi = g->bits[off + i] >> 4;
            if (g_shadow_jp != 0xffff) {
                if (hi) g_org_5C5B10->PutPixel(x + g->x + i * 2 + 1, top + row + 1, g_shadow_jp, 4);
            }
            if (hi) g_org_5C5B10->PutPixel(x + g->x + i * 2, top + row, color, hi);
        }
    }
    return g->advance;
}
// 5C5C00 TextLayout::DrawText: (Japanese) Draws a text of one-byte and two-byte letters; the number of the font now only gives the colour, except for the two rune fonts 17 and 18.
void Lx_5C62C0::DrawText_5C5C00(const char *s, int end) {
    switch (w) {
    case 2: g_color_jp = g_pal_jp[6]; g_shadow_jp = g_pal_jp[0]; break;
    case 3: case 4: g_color_jp = g_pal_jp[9]; g_shadow_jp = g_pal_jp[0]; break;
    case 6: g_color_jp = g_pal_jp[4]; g_shadow_jp = g_pal_jp[0]; break;
    case 0: case 1: case 5: case 7: g_color_jp = g_pal_jp[8]; g_shadow_jp = g_pal_jp[0]; break;
    case 8: g_color_jp = g_pal_jp[1]; g_shadow_jp = g_pal_jp[0]; break;
    case 9: g_color_jp = g_pal_jp[0]; g_shadow_jp = g_pal_jp[8]; break;
    case 10: g_color_jp = g_pal_jp[6]; g_shadow_jp = 0xffff; break;
    case 11: case 12: g_color_jp = 0xb7; g_shadow_jp = 0xffff; break;
    case 13: case 14: case 15: case 16: case 17: case 18:
    default: g_color_jp = g_pal_jp[8]; g_shadow_jp = g_pal_jp[0]; break;
    }
    while (s < (const char *)end) {
        switch (*(unsigned char *)s) {
        case 10: {
            FG_5C62C0 *f = fnt_5C5C00(w);
            y += f->height() + f->c; x = g_org_5C5B10->x;
            s++;
            break;
        }
        case 11: case 13:
x = g_org_5C5B10->x; y = g_org_5C5B10->y;
            s++;
            break;
        case 7:
            s += 2;
            break;
        case 12: {
            int k = (unsigned char)s[1];
            switch (k) {
            case 0: case 1: case 5: case 7:
                g_color_jp = g_pal_jp[8]; g_shadow_jp = g_pal_jp[0]; break;
            case 2: g_color_jp = g_pal_jp[6]; g_shadow_jp = g_pal_jp[0]; break;
            case 3: g_color_jp = g_pal_jp[9]; g_shadow_jp = g_pal_jp[0]; break;
            case 4: g_color_jp = 0x43; g_shadow_jp = g_pal_jp[0]; break;
            case 6: g_color_jp = g_pal_jp[4]; g_shadow_jp = g_pal_jp[0]; break;
            case 8: g_color_jp = g_pal_jp[1]; g_shadow_jp = g_pal_jp[0]; break;
            case 9: g_color_jp = g_pal_jp[0]; g_shadow_jp = g_pal_jp[8]; break;
            case 10: g_color_jp = g_pal_jp[6]; g_shadow_jp = 0xffff; break;
            case 11: case 12: g_color_jp = 0xb7; g_shadow_jp = 0xffff; break;
            case 13: case 14: case 15: case 16: case 17: case 18:
            default: g_color_jp = g_pal_jp[8]; g_shadow_jp = g_pal_jp[0]; break;
            }
            w = k; s += 2; break;
        }
        case 9:
            x += fnt_5C5C00(w)->tab4();
            s++;
            break;
        default: {
            int k = w;
            if (k >= 17 && k <= 18) {
                char *g = fnt_5C5C00(k)->DrawGlyph(x, y, *s);
                if (!g) Debug_Print_556480_10_556480_11(s_Bad_5C5C00);
                x = x + fnt_5C5C00(k)->glyphWidth(g);
            } else {
                int c = *(unsigned char *)s;
                if (Font_IsTwoBytes(c)) {
                    s++;
                    c = c << 8 | *(unsigned char *)s;
                    x += fnt_5C5C00(k)->DrawChar(x, y, c, g_color_jp);
                } else
                    x += fnt_5C5C00(k)->DrawChar(x, y, c, g_color_jp);
            }
            s++;
            break;
        }
        case 0:
            return;
        }
    }
}
// 5C5E50 TextLayout::MeasureText: (Japanese) Returns the rectangle of a one-line text relative to its base line.
void Lx_5C62C0::MeasureText(Rc_5C62C0 *r, const char *s, int end) {
    r->c = 0;
    r->b = 0;
    r->a = 0;
    r->d = 0;
    while (s < (const char *)end) {
        int c = *(unsigned char *)s;
        switch (c) {
        case 7:
            s += 2;
            break;
        case 10: case 11:
        case 13:
            s++;
            break;
        case 12:
            w = (unsigned char)s[1]; s += 2; break;
        default: {
            s++;
            if (Font_IsTwoBytes(c)) c = c << 8 | *(unsigned char *)s++;
            r->c += Font_GetCharWidth(c);
            int h = Font_GetLineHeight(c);
            int top = -Font_GetAscent(c);
            if (r->b > top) r->b = top;
            if (r->d < r->b + h) r->d = r->b + h;
            break;
        }
        case 0:
            return;
        }
    }
}
#endif
