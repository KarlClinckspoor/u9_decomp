// 5A3BC0: gradient setup of a triangle (mean of a, b, c; and z). The typedef counts and the unused local only set
// the symbol numbers: they decide the operand order of the float sums. The function is the same in all versions, only the numbers differ.
#if U9_VER >= 107
extern float g_afc398_5A3980;
typedef int sp0, sp1, sp2;
extern float g_afc39c_5A3980;
typedef int sp3, sp4, sp5;
extern float g_afc3a4_5A3980;
typedef int sp6, sp7, sp8;
extern float g_afc3a0_5A3980;
typedef int sp9, sp10, sp11;
#else
extern float g_afc3a4_5A3980;
typedef int sp0, sp1, sp2, sp3, sp4, sp5, sp6;
extern float g_afc3a0_5A3980;
typedef int sp7, sp8, sp9, sp10;
extern float g_afc398_5A3980;
extern float g_afc39c_5A3980;
typedef int sp11;
#endif
#include "render/software/SoftPolygon_5A3BC0.h"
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
typedef int zq0, zq1, zq2, zq3, zq4, zq5, zq6, zq7, zq8, zq9, zq10, zq11, zq12, zq13, zq14, zq15;
typedef int zq16, zq17, zq18, zq19, zq20, zq21, zq22, zq23, zq24, zq25, zq26, zq27, zq28, zq29, zq30, zq31;
typedef int zq32, zq33, zq34, zq35, zq36, zq37, zq38, zq39, zq40, zq41, zq42, zq43, zq44, zq45, zq46, zq47;
typedef int zq48, zq49, zq50, zq51, zq52, zq53, zq54, zq55, zq56, zq57, zq58, zq59, zq60, zq61, zq62, zq63;
typedef int zq64, zq65, zq66, zq67, zq68, zq69, zq70, zq71, zq72, zq73, zq74, zq75, zq76, zq77, zq78, zq79;
typedef int zq80, zq81, zq82, zq83, zq84, zq85, zq86, zq87, zq88, zq89, zq90, zq91, zq92, zq93, zq94, zq95;
typedef int zq96, zq97, zq98, zq99, zq100, zq101, zq102, zq103, zq104, zq105, zq106, zq107, zq108, zq109, zq110, zq111;
typedef int zq112, zq113, zq114, zq115, zq116, zq117, zq118, zq119, zq120, zq121, zq122, zq123, zq124, zq125, zq126, zq127;
typedef int zq128, zq129, zq130, zq131, zq132, zq133, zq134, zq135, zq136, zq137, zq138, zq139, zq140, zq141, zq142, zq143;
typedef int zq144, zq145, zq146, zq147, zq148, zq149, zq150, zq151, zq152, zq153, zq154;
#if U9_VER >= 107 && U9_VER < 119
typedef int zq155, zq156, zq157, zq158, zq159, zq160, zq161, zq162;
#endif
// 5A3BC0 SoftPolygon::SetupShadePacked: Computes start and steps of depth and brightness (mean of the three colors), packed into one word.
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23;
#endif
void E_5A3980::SetupShadePacked(float *p, V6_5A3980 *v2, V6_5A3980 *v3, V6_5A3980 *v4) {
    Gs_5A3BC0 v;
#if U9_VER >= 107
    int unused;
#else
    int un0, un1, un2;
#endif
    Gs_5A3BC0 u;
    int a, b;
    u.set(avg_5A3BC0(v2), avg_5A3BC0(v3), avg_5A3BC0(v4));
    v.set(v2->z, v3->z, v4->z);
    a = fix_5A3980(u.dx, g_131c6b0_5A3980);
    b = fix_5A3980(v.dx, g_131c6b8_5A3980);
    m24 = ((b ^ a) & 0x3fff) ^ b;
    a = fix_5A3980(u.dy, g_131c6b0_5A3980);
    b = fix_5A3980(v.dy, g_131c6b8_5A3980);
    m28 = ((b ^ a) & 0x3fff) ^ b;
    a = fix_5A3980((u.dx * p[0] + u.dy * p[1] - (v2->a + v2->b + v2->c) * -(1.0 / 3.0)), g_131c6b0_5A3980);
    b = fix_5A3980(((v.dx * p[0] + v.dy * p[1]) + (double)v2->z), g_131c6b8_5A3980);
    m4 = ((b ^ a) & 0x3fff) ^ b;
    { int *r = &m4; *r += m24 * -16; }
    unsigned char c = g_131c6bc_5A3980->p->bc;
    m10 = f452ea0_5A3980;
    b0d = c;
}
