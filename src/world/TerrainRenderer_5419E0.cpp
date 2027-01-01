// 200 unused declarations: operand order of "add" in the wave table index (window about 160-260, period 512)
#define T10(p) typedef int p##0, p##1, p##2, p##3, p##4, p##5, p##6, p##7, p##8, p##9;
#define T100(p) T10(p##0) T10(p##1) T10(p##2) T10(p##3) T10(p##4) T10(p##5) T10(p##6) T10(p##7) T10(p##8) T10(p##9)
T100(q541e60_0) T100(q541e60_1)
#if U9_VER >= 107 && U9_VER < 118
// padding: 50 more unused declarations: operand order of the wave table index in 1.07 (1.05 is as 1.18) (window 32-68, period 512)
T10(q541e60_2) T10(q541e60_3) T10(q541e60_4) T10(q541e60_5) T10(q541e60_6)
#endif
#include "world/TerrainRenderer_5419E0.h"
#define W g_wv_5419E0
#define L 0.005f
#define H 0.995f
static inline int ftoi_5419E0(float f)
{
    int i;
    unsigned short cw, cw2;
    
#ifdef U9_NO_MSASM
    i = (int)f;
#else
    __asm {
        fld f
        fstcw cw
        fwait
        mov ax, cw
        or ah, 0Ch
        mov cw2, ax
        fldcw cw2
        fistp i
        fldcw cw
    }
#endif

    return i;
}
inline float Map_5419E0::hgt(float x, float y)
{
    int iy = ftoi_5419E0((ftoi_5419E0(y) / 128 + fe8) * 8.0f);
    int ix = ftoi_5419E0((ftoi_5419E0(x) / 128 + fe4) * 8.0f);
    float s = GetWaveHeight(x, y) * g_wave_5419E0[iy & 63][ix & 63];
    return GetWaterHeight(x, y) + s;
}
static inline bool nx_5419E0(int k, Cell_5419E0 *&c)
{
    if (!c) c = g_root_5419E0->l[k + 3].head;
    else c = c->next;
    return c != 0;
}
#ifdef U9_JP  // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39;
#endif
// 541E60 TerrainRenderer::DrawTerrain: Draws the ground of all visible chunks cell by cell with rotated textures and the animated water surface. No caller found, replaced by Terrain_BuildMesh.
void Anon_5419E0::DrawTerrain(int, unsigned flags)
{
    int opt = g_opt_5419E0; *(unsigned char *)&g_waterCol_5419E0 = opt;
    int kinds[4] = { 0x31, 0x16, 0x2b, 0x31 };
    m32c->fe4 += g_tick_5419E0 * 0.0025f;
    m32c->fe8 += g_tick_5419E0 * 0.0031415f;
    g_wphase_5419E0 += g_tick_5419E0 * 0.006f;
    int k = g_root_5419E0->m18;
    Cell_5419E0 *c = 0;
    while (nx_5419E0(k, c)) {
        if ((flags & 1) && !(c->m1c & 8)) continue;
        F3_5419E0 rgb; rgb.x = c->m224.x; rgb.y = c->m224.y; rgb.z = c->m224.z;
        c->m1c &= ~0x208;
        int x0 = c->mc * 8, y0 = c->m10 * 8;
        int x1 = x0 + 7, y1 = y0 + 7;
        Math_HighestBit(g_root_5419E0->m4c);
        for (int y = y0; y <= y1; y++) {
            int yn = y < m32c->m2c - 1 ? y + 1 : 0;
            unsigned short *p0 = m32c->GetCell(x0, y);
            unsigned short *p1 = m32c->GetCell(x0, yn);
            for (int x = x0; x <= x1; x++) {
                V3_5419E0 pos(x * 128, y * 128, 0);
                for (int i = 0; i < 4; i++) {
                    W[i].p = pos;
                    W[i].a = 255.0f;
                }
                int xn = x < m32c->m30 - 1 ? x + 1 : 0;
                unsigned short *q0 = m32c->GetCell(xn, y);
                unsigned short *q1 = m32c->GetCell(xn, yn);
                int w = p0[1];
                int v = p0[0];
                g_wtex_5419E0 = w >> 6;
                int draw = ~flags & 1;
                if (!(v & 0x1000)) {
                int rot = (v >> 13) & 3;
                float h0 = (v & 0xfff) * 4.0f;
                float h1 = (*q0 & 0xfff) * 4.0f;
                float h2 = (*p1 & 0xfff) * 4.0f;
                float h3 = (*q1 & 0xfff) * 4.0f;
                float w0 = m32c->hgt(x * 128.0f, y * 128.0f);
                float w1 = m32c->hgt((x + 1) * 128.0f, y * 128.0f);
                float w2 = m32c->hgt(x * 128.0f, (y + 1) * 128.0f);
                float w3 = m32c->hgt((x + 1) * 128.0f, (y + 1) * 128.0f);
                int kind = kinds[m32c->GetWaterType(x * 128.0f, y * 128.0f)];
                if (h0 < w0 && h1 < w1 && h2 < w2 && h3 < w3) {
                    c->m1c |= 8;
                    if (!(flags & 2)) {
                        h0 = w0; h1 = w1; h2 = w2; h3 = w3;
                        int fr = 0;
                        if (kind == 0x16) fr = w & 0xf;
                        else {
                            g_wtex_5419E0 = kind;
#if U9_VER >= 105
                            if (kind == 0x31) { do { fr = (int)g_wphase_5419E0 - y * 5; } while (0); do { fr += x * 7; } while (0); fr &= 0xf; }
#else
                            if (kind == 0x31) fr = (x * 7 - y * 5 + (int)g_wphase_5419E0) & 0xf;
#endif
                        }
                        w = (g_wtex_5419E0 << 6) + fr;
                        draw = 1;
                    }
                } else if (h0 < w0 || h1 < w1 || h2 < w2 || h3 < w3) {
                    c->m1c |= 8;
                    if (!(flags & 2)) {
                    int tex = g_wtex_5419E0;
                    int kind = kinds[m32c->GetWaterType(x * 128.0f, y * 128.0f)];
                    int fr = 0;
                    if (kind == 0x16) fr = w & 0xf;
                    else {
                        g_wtex_5419E0 = kind;
#if U9_VER >= 105
                        if (kind == 0x31) { do { fr = (int)g_wphase_5419E0 - y * 5; } while (0); do { fr += x * 7; } while (0); fr &= 0xf; }
#else
                        if (kind == 0x31) fr = (x * 7 - y * 5 + (int)g_wphase_5419E0) & 0xf;
#endif
                    }
                    W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                    W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y;
                    W[2].p.x = pos.x; W[2].p.y = pos.y;
                    W[2].p.z = w0;
                    W[1].p.z = w1;
                    W[0].p.z = w2;
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = H;
                    W[0].u = L; W[0].v = L;
                    W[0].r = W[1].r = W[2].r = (float)((int)rgb.x & 0xff);
                    W[0].g = W[1].g = W[2].g = (float)((int)rgb.y & 0xff);
                    W[0].b = W[1].b = W[2].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 0, 0, g_wtex_5419E0, fr);
                    W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                    W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y + 128.0f;
                    W[2].p.x = pos.x + 128.0f; W[2].p.y = pos.y;
                    W[2].p.z = w1;
                    W[1].p.z = w3;
                    W[0].p.z = w2;
                    W[2].u = H; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = L;
                    W[0].r = W[1].r = W[2].r = (float)((int)rgb.x & 0xff);
                    W[0].g = W[1].g = W[2].g = (float)((int)rgb.y & 0xff);
                    W[0].b = W[1].b = W[2].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 2, 0, g_wtex_5419E0, fr);
                    g_wtex_5419E0 = tex;
                    }
                }
                if (h0 == h1 && h0 == h2 && h0 == h3) {
                    W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                    W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y + 128.0f;
                    W[2].p.x = pos.x + 128.0f; W[2].p.y = pos.y;
                    if (draw) {
                    W[3].p.z = h0; W[2].p.z = h1; W[1].p.z = h3; W[0].p.z = h2;
                switch (rot) {
                case 0:
                    W[3].u = L; W[3].v = H;
                    W[2].u = H; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = L;
                    break;
                case 1:
                    W[3].u = H; W[3].v = H;
                    W[2].u = H; W[2].v = L;
                    W[1].u = L; W[1].v = L;
                    W[0].u = L; W[0].v = H;
                    break;
                case 2:
                    W[3].u = H; W[3].v = L;
                    W[2].u = L; W[2].v = L;
                    W[1].u = L; W[1].v = H;
                    W[0].u = H; W[0].v = H;
                    break;
                case 3:
                    W[3].u = L; W[3].v = L;
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = H;
                    W[0].u = H; W[0].v = L;
                    break;
                }
                    W[3].r = W[2].r = W[1].r = W[0].r = (float)((int)rgb.x & 0xff);
                    W[3].g = W[2].g = W[1].g = W[0].g = (float)((int)rgb.y & 0xff);
                    W[3].b = W[2].b = W[1].b = W[0].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 0, 1, g_wtex_5419E0, w & 0xf);
                    }
                } else if (v & 0x8000) {
                W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y;
                W[2].p.x = pos.x; W[2].p.y = pos.y;
                W[2].p.z = h0;
                W[1].p.z = h1;
                W[0].p.z = h2;
                switch (rot) {
                case 0:
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = H;
                    W[0].u = L; W[0].v = L;
                    break;
                case 1:
                    W[2].u = H; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = H;
                    break;
                case 2:
                    W[2].u = H; W[2].v = L;
                    W[1].u = L; W[1].v = L;
                    W[0].u = H; W[0].v = H;
                    break;
                case 3:
                    W[2].u = L; W[2].v = L;
                    W[1].u = L; W[1].v = H;
                    W[0].u = H; W[0].v = L;
                    break;
                }
                W[2].r = (float)((int)rgb.x & 0xff);
                W[2].g = (float)((int)rgb.y & 0xff);
                W[2].b = (float)((int)rgb.z & 0xff);
                W[1].r = (float)((int)rgb.x & 0xff); W[1].g = (float)((int)rgb.y & 0xff); W[1].b = (float)((int)rgb.z & 0xff);
                W[0].r = (float)((int)rgb.x & 0xff); W[0].g = (float)((int)rgb.y & 0xff); W[0].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 0, 0, g_wtex_5419E0, w & 0xf);
                W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y + 128.0f;
                W[2].p.x = pos.x + 128.0f; W[2].p.y = pos.y;
                W[2].p.z = h1;
                W[1].p.z = h3;
                W[0].p.z = h2;
                switch (rot) {
                case 0:
                    W[2].u = H; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = L;
                    break;
                case 1:
                    W[2].u = H; W[2].v = L;
                    W[1].u = L; W[1].v = L;
                    W[0].u = L; W[0].v = H;
                    break;
                case 2:
                    W[2].u = L; W[2].v = L;
                    W[1].u = L; W[1].v = H;
                    W[0].u = H; W[0].v = H;
                    break;
                case 3:
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = H;
                    W[0].u = H; W[0].v = L;
                    break;
                }
                W[2].r = (float)((int)rgb.x & 0xff); W[2].g = (float)((int)rgb.y & 0xff); W[2].b = (float)((int)rgb.z & 0xff);
                W[0].r = (float)((int)rgb.x & 0xff); W[0].g = (float)((int)rgb.y & 0xff); W[0].b = (float)((int)rgb.z & 0xff);
                W[1].r = (float)((int)rgb.x & 0xff); W[1].g = (float)((int)rgb.y & 0xff); W[1].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 2, 0, g_wtex_5419E0, w & 0xf);
                } else {
                W[0].p.x = pos.x + 128.0f; W[0].p.y = pos.y + 128.0f;
                W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y;
                W[2].p.x = pos.x; W[2].p.y = pos.y;
                W[2].p.z = h0;
                W[1].p.z = h1;
                W[0].p.z = h3;
                switch (rot) {
                case 0:
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = H;
                    W[0].u = H; W[0].v = L;
                    break;
                case 1:
                    W[2].u = H; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = L;
                    break;
                case 2:
                    W[2].u = H; W[2].v = L;
                    W[1].u = L; W[1].v = L;
                    W[0].u = L; W[0].v = H;
                    break;
                case 3:
                    W[2].u = L; W[2].v = L;
                    W[1].u = L; W[1].v = H;
                    W[0].u = H; W[0].v = H;
                    break;
                }
                W[2].r = (float)((int)rgb.x & 0xff);
                W[2].g = (float)((int)rgb.y & 0xff);
                W[2].b = (float)((int)rgb.z & 0xff);
                W[1].r = (float)((int)rgb.x & 0xff); W[1].g = (float)((int)rgb.y & 0xff); W[1].b = (float)((int)rgb.z & 0xff);
                W[0].r = (float)((int)rgb.x & 0xff); W[0].g = (float)((int)rgb.y & 0xff); W[0].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 4, 0, g_wtex_5419E0, w & 0xf);
                W[0].p.x = pos.x; W[0].p.y = pos.y + 128.0f;
                W[1].p.x = pos.x + 128.0f; W[1].p.y = pos.y + 128.0f;
                W[2].p.x = pos.x; W[2].p.y = pos.y;
                W[2].p.z = h0;
                W[1].p.z = h3;
                W[0].p.z = h2;
                switch (rot) {
                case 0:
                    W[2].u = L; W[2].v = H;
                    W[1].u = H; W[1].v = L;
                    W[0].u = L; W[0].v = L;
                    break;
                case 1:
                    W[2].u = H; W[2].v = H;
                    W[1].u = L; W[1].v = L;
                    W[0].u = L; W[0].v = H;
                    break;
                case 2:
                    W[2].u = H; W[2].v = L;
                    W[1].u = L; W[1].v = H;
                    W[0].u = H; W[0].v = H;
                    break;
                case 3:
                    W[2].u = L; W[2].v = L;
                    W[1].u = H; W[1].v = H;
                    W[0].u = H; W[0].v = L;
                    break;
                }
                W[2].r = (float)((int)rgb.x & 0xff); W[2].g = (float)((int)rgb.y & 0xff); W[2].b = (float)((int)rgb.z & 0xff);
                W[1].r = (float)((int)rgb.x & 0xff); W[1].g = (float)((int)rgb.y & 0xff); W[1].b = (float)((int)rgb.z & 0xff);
                W[0].r = (float)((int)rgb.x & 0xff); W[0].g = (float)((int)rgb.y & 0xff); W[0].b = (float)((int)rgb.z & 0xff);
                    DrawTriangles(x, y, 6, 0, g_wtex_5419E0, w & 0xf);
                }
                }
                p0 = q0;
                p1 = q1;
            }
        }
    }
}
#undef W
#undef L
#undef H
#define A (&g_wv_5419E0[0])
#define B (&g_wv_5419E0[1])
#define C (&g_wv_5419E0[2])
#define D (&g_wv_5419E0[3])
// 5419E0 TerrainRenderer::DrawTriangles: Draws one or two clipped triangles of a ground cell; in grid mode also the lines, with the chunk borders in another color.
void Anon_5419E0::DrawTriangles(int x, int y, int part, int quad, int tex, int frame)
{
    Col_5419E0 grid, hl, col;
    grid.a = 0xff; grid.r = 0x80; grid.g = 0x80; grid.b = 0x80;
    unsigned g = g_waterCol_5419E0.b;
    *(unsigned *)&col = (((((0xffffff00 | g) << 8) | g) << 8) | g);
    hl.a = 0xff; hl.r = 0; hl.g = 0xff; hl.b = 0xff;
    Gfx_5419E0 *o = m320;
    int old = o->dev->m04;
    Col_5419E0 c4, c1, c2, c3;
    if (o->m260) {
        c4 = c1 = c2 = c3 = col;
        if (!(y & 7)) c1 = hl;
        if (!((y + 1) & 7)) c3 = hl;
        if (!(x & 7)) c4 = hl;
        if (!((x + 1) & 7)) c2 = hl;
    }
    Mat_5419E0 m;
    m.tex = tex;
    m.w4 = 0;
    m.w8 = 0;
    m.wa = (quad != 0) + 1;
    m.bc = 0xff;
    m.bd = 0xff;
    m.be = 0;
    m.bf = 0;
    m.b10 = frame;
    m.b11 = 0;
    m.b12 = 0;
    m.b13 = 0;
    m.f14 = 0;
    o->dev->setMat(&m);
    if (o->m278) {
        if (x & 1) {
            if (y & 1) o->dev->m08 = 0xa0;
            else o->dev->m08 = 0;
        } else {
            if (y & 1) o->dev->m08 = 0;
            else o->dev->m08 = 0xa0;
        }
    }
    if (quad) {
        int r = m320->dev->clip(A, B, C, 0x20);
        if (r) m320->dev->tri(A, B, C, r);
        r = m320->dev->clip(A, C, D, 0x20);
        if (r) m320->dev->tri(A, C, D, r);
        if (o->m260) {
            o->dev->line(A, B, c3, 0);
            o->dev->line(B, C, c2, 0);
            o->dev->line(C, D, c1, 0);
            o->dev->line(D, A, c4, 0);
        }
    } else {
        int r = m320->dev->clip(A, B, C, 0x20);
        if (r) m320->dev->tri(A, B, C, r);
        if (o->m260) {
            switch (part & 6) {
            case 0:
                o->dev->line(C, B, c1, 0);
                o->dev->line(C, A, c4, 0);
                o->dev->line(B, A, grid, 0);
                break;
            case 2:
                o->dev->line(C, A, grid, 0);
                o->dev->line(C, B, c2, 0);
                o->dev->line(B, A, c3, 0);
                break;
            case 4:
                o->dev->line(C, B, c1, 0);
                o->dev->line(C, A, grid, 0);
                o->dev->line(B, A, c2, 0);
                break;
            case 6:
                o->dev->line(C, B, grid, 0);
                o->dev->line(C, A, c4, 0);
                o->dev->line(B, A, c3, 0);
                break;
            }
        }
    }
    o->dev->m04 = old;
}
