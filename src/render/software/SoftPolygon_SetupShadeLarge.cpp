// 5A3E00: gradient setup of a triangle. The typedef counts and the unused local only set the symbol numbers.
extern float g_afc398_5A3980;
typedef int sp980;
typedef int sp981;
typedef int sp982;
extern float g_afc39c_5A3980;
typedef int sp9c0;
typedef int sp9c1;
typedef int sp9c2;
extern float g_afc3a4_5A3980;
typedef int spa40;
typedef int spa41;
typedef int spa42;
extern float g_afc3a0_5A3980;
typedef int spa00;
typedef int spa01;
typedef int spa02;
#include "render/software/SoftPolygon_5A3980.h"
// mean of the three values a, b, c of a vertex (used by 5A3E00)
static inline float avg_5A3E00(V6_5A3980 *v) { return (v->a + v->b + v->c) * (1.0 / 3.0); }
struct Gs_5A3E00 {
    float dx, dy;
    void setu(float a, float b, float c) {
        float d1 = b - a;
        float d2 = c - a;
        dx = M98_5A3980 * d1 + MA0_5A3980 * d2;
        dy = M9C_5A3980 * d1 + MA4_5A3980 * d2;
    }
    void setv(float a, float b, float c) {
        float d1 = b - a;
        float d2 = (c - a);
        dx = M98_5A3980 * d1 + MA0_5A3980 * d2;
        dy = (M9C_5A3980 * d1 + MA4_5A3980 * d2);
    }
};
#define P1_(a) typedef int t##a;
#define P4_(a) P1_(a##0) P1_(a##1) P1_(a##2) P1_(a##3)
#define P16_(a) P4_(a##0) P4_(a##1) P4_(a##2) P4_(a##3)
#define P64_(a) P16_(a##0) P16_(a##1) P16_(a##2) P16_(a##3)
#define P256_(a) P64_(a##0) P64_(a##1) P64_(a##2) P64_(a##3)
#define P1024_(a) P256_(a##0) P256_(a##1) P256_(a##2) P256_(a##3)
#define P4096_(a) P1024_(a##0) P1024_(a##1) P1024_(a##2) P1024_(a##3)
#define P16384_(a) P4096_(a##0) P4096_(a##1) P4096_(a##2) P4096_(a##3)
P16384_(x0_)
P16384_(x1_)
P16384_(x2_)
P4096_(x3_)
P4096_(x4_)
P4096_(x5_)
P1024_(x6_)
P1024_(x7_)
P1024_(x8_)
P256_(x9_)
P256_(x10_)
P256_(x11_)
#if U9_VER < 107   // padding: another count for 1.03 and 1.05
P64_(v0_)
P64_(v1_)
P16_(v2_)
P16_(v3_)
P16_(v4_)
P4_(v5_)
P1_(v6_)
P1_(v7_)
P1_(v8_)
#else
P64_(x12_)
P64_(x13_)
typedef int yz0;
typedef int yz1;
typedef int yz2;
typedef int yz3;
typedef int yz4;
typedef int yz5;
typedef int yz6;
typedef int yz7;
typedef int yz8;
typedef int yz9;
typedef int yz10;
typedef int yz11;
typedef int yz12;
typedef int yz13;
typedef int yz14;
typedef int yz15;
typedef int yz16;
typedef int yz17;
typedef int yz18;
typedef int yz19;
typedef int yz20;
typedef int yz21;
typedef int yz22;
typedef int yy0;
typedef int yy1;
typedef int yy2;
typedef int yy3;
typedef int yy4;
typedef int yy5;
typedef int yy6;
typedef int yy7;
typedef int yy8;
typedef int yy9;
typedef int yy10;
typedef int yy11;
typedef int yy12;
typedef int yy13;
typedef int yy14;
typedef int yy15;
typedef int yy16;
typedef int yy17;
typedef int yy18;
typedef int yy19;
typedef int yy20;
typedef int yy21;
typedef int yy22;
typedef int yy23;
typedef int yy24;
#if U9_VER < 119   // padding: 39 more for 1.18
P16_(y0_)
P16_(y1_)
P4_(y2_)
P1_(y3_)
P1_(y4_)
P1_(y5_)
#endif
#endif
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39,zjp40,zjp41,zjp42,zjp43,zjp44,zjp45,zjp46,zjp47,zjp48,zjp49,zjp50,zjp51,zjp52,zjp53,zjp54,zjp55;
#endif
void E_5A3980::SetupShadeLarge(float *p, V6_5A3980 *v2, V6_5A3980 *v3, V6_5A3980 *v4) {
    Gs_5A3E00 v;
    int unused;
    Gs_5A3E00 u;
    u.setu(avg_5A3E00(v2), avg_5A3E00(v3), avg_5A3E00(v4));
    v.setv(v2->z, v3->z, v4->z);
    m30 = fix_5A3980((u.dx), g_131c6b4_5A3980) & 0x3fffffff;
    m24 = fix_5A3980(v.dx, g_131c6b8_5A3980);
    m34 = fix_5A3980(u.dy, g_131c6b4_5A3980) & 0x3fffffff;
    m28 = fix_5A3980(v.dy, g_131c6b8_5A3980);
    m2c = fix_5A3980(u.dx * p[0] + u.dy * p[1] - (v2->a + v2->b + v2->c) * -(1.0 / 3.0), g_131c6b4_5A3980);
    int *r = &m4;
    int t = fix_5A3980((v.dx * p[0] + v.dy * p[1]) + v2->z, g_131c6b8_5A3980);
    int a = -m30, b = -m24;
    *r = t;
    m2c += a << 4;
    *r += b << 4;
    b0d = g_131c6bc_5A3980->p->bc;
    m10 = f46e0d2_5A3980;
}
