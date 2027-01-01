#include "render/Camera_5613D0.h"
typedef int zp0;
typedef int zp1;
typedef int zp2;
typedef int zp3;
typedef int zp4;
typedef int zp5;
typedef int zp6;
typedef int zp7;
typedef int zp8;
#if U9_VER < 118    // padding: symbol numbers decide the operand order of 1.07
typedef int zp0_is, zp1_is, zp2_is, zp3_is, zp4_is, zp5_is, zp6_is, zp7_is, zp8_is, zp9_is, zp10_is, zp11_is;
#endif
#if U9_VER < 107    // padding: 4 more for 1.05
typedef int zq0, zq1, zq2, zq3;
#endif
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7;
#endif
int Frus_5629C0::IsSphereVisible(V3_5629C0 *pos, float r) {
    if (!(g_guard_5629C0 & 1)) { g_guard_5629C0 |= 1; atexit(tcf_562b10_5629C0); }
    f44.TransformPointTo(pos, &g_v_5629C0);
    if (r + g_v_5629C0.y < f168) return 0;
    if (g_v_5629C0.y - r > f16c) return 0;
    if (f180 * g_v_5629C0.x + f184 * g_v_5629C0.y + r < 0.0f) return 0;
    if (f190 * g_v_5629C0.x + f194 * g_v_5629C0.y + r < 0.0f) return 0;
    if (f1a4 * g_v_5629C0.y + f1a8 * g_v_5629C0.z + r < 0.0f) return 0;
    if (f1b4 * g_v_5629C0.y + f1b8 * g_v_5629C0.z + r < 0.0f) return 0;
    return 1;
}
