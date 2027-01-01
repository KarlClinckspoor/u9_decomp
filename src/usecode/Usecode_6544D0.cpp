// vc5flags: /Ob2
/* Pk_D4e: fun_006544d0, fun_00654670, fun_006546c0, fun_006547b0, fun_00654890, fun_00655290, fun_006552a0, fun_006556d0, fun_00655700, fun_00655b70, fun_00656000, fun_006560b0, fun_00657fb0 (D4e_sonnet) */
/* D4e: unused functions 6544D0-657FB0: sextant and telescope coordinates, start of the clock / mortar processes, pig on a spit, hinge */
// 72 typedefs in front: operand order in 655700 (48-96 and 192 fit, 0-32 and 128 do not)
#if U9_VER >= 105   // 1.03 fits without them
typedef int pad0_D4e;
typedef int pad1_D4e;
typedef int pad2_D4e;
typedef int pad3_D4e;
typedef int pad4_D4e;
typedef int pad5_D4e;
typedef int pad6_D4e;
typedef int pad7_D4e;
typedef int pad8_D4e;
typedef int pad9_D4e;
typedef int pad10_D4e;
typedef int pad11_D4e;
typedef int pad12_D4e;
typedef int pad13_D4e;
typedef int pad14_D4e;
typedef int pad15_D4e;
typedef int pad16_D4e;
typedef int pad17_D4e;
typedef int pad18_D4e;
typedef int pad19_D4e;
typedef int pad20_D4e;
typedef int pad21_D4e;
typedef int pad22_D4e;
typedef int pad23_D4e;
typedef int pad24_D4e;
typedef int pad25_D4e;
typedef int pad26_D4e;
typedef int pad27_D4e;
typedef int pad28_D4e;
typedef int pad29_D4e;
typedef int pad30_D4e;
typedef int pad31_D4e;
typedef int pad32_D4e;
typedef int pad33_D4e;
typedef int pad34_D4e;
typedef int pad35_D4e;
typedef int pad36_D4e;
typedef int pad37_D4e;
typedef int pad38_D4e;
typedef int pad39_D4e;
typedef int pad40_D4e;
typedef int pad41_D4e;
typedef int pad42_D4e;
typedef int pad43_D4e;
typedef int pad44_D4e;
typedef int pad45_D4e;
typedef int pad46_D4e;
typedef int pad47_D4e;
typedef int pad48_D4e;
typedef int pad49_D4e;
typedef int pad50_D4e;
typedef int pad51_D4e;
typedef int pad52_D4e;
typedef int pad53_D4e;
typedef int pad54_D4e;
typedef int pad55_D4e;
typedef int pad56_D4e;
typedef int pad57_D4e;
typedef int pad58_D4e;
typedef int pad59_D4e;
typedef int pad60_D4e;
typedef int pad61_D4e;
typedef int pad62_D4e;
typedef int pad63_D4e;
typedef int pad64_D4e;
typedef int pad65_D4e;
typedef int pad66_D4e;
typedef int pad67_D4e;
typedef int pad68_D4e;
typedef int pad69_D4e;
typedef int pad70_D4e;
typedef int pad71_D4e;
#endif
#include "usecode/Usecode_6544D0.h"
// 6544D0 SextantReading::SextantReading: Constructor from degrees, minutes and letters.
Coord_D4e::Coord_D4e(int a, int b, char c, int d, int e, char f) { m0 = a; m4 = b; m8 = c; mc = d; m10 = e; m14 = f; }
// 654670 Sextant_CreateFromAngles: Creates a reading from degrees, minutes and letters.
Coord_D4e *__fastcall Sextant_CreateFromAngles(int a, int b, char c, int d, int e, char f) { return new Coord_D4e(a, b, c, d, e, f); }
// 6546C0 Sextant_ToPosition: Turns a reading back into a place in the world.
V3_D4e __fastcall Sextant_ToPosition(Coord_D4e *c)
{
    int w = g_Avatar_D4e->cc->w << 7;
    int h = g_Avatar_D4e->cc->h << 7;
    V3_D4e mid(h / 2, w / 2, 0);
    V3_D4e r(0, 0, 0);
    int lon = c->mc * 60 + c->m10;
    int lat = c->m0 * 60 + c->m4;
    if (c->m14 == 'W') lon = -lon;
    if (c->m8 == 'S') lat = -lat;
    r.y = (float)(lat * w / 10800);
    r.x = (float)(lon * h / 21600);
    r.z = 0;
    r.Add(mid);
    return r;
}
// 6547B0 Usecode_UseSextant: Use handler of the sextant: shows the position of the user; with flag 0x4000 it prints a packed value for a telescope instead.
void Use_D4e::Usecode_UseSextant()
{
    P3_D4e p;
    s4.obj()->posp(&p);
    if (s0.obj()->flags & 0x4000) {
#if U9_VER >= 107
        trace_D4e(this, s_telescope_D4e, ((unsigned)p.y >> 2) | ((p.x & ~3) << 14));
#else
        trace_D4e(this, s_telescope_D4e, ((p.x & ~3) * 0x4000) | ((unsigned)p.y >> 2));
#endif
        return;
    }
    Coord_D4e *c = Sextant_CreateFromPoint(p);
#ifdef U9_JP          // Shift-JIS as numbers: "north/south latitude %d degrees %d minutes, east/west longitude ..."
    const char *ns = c->m8 == 'N' ? "\226k\210\334" : "\223\354\210\334";
    const char *ew = c->m14 == 'E' ? "\223\214\214o" : "\220\274\214o";
    sprintf(m1c, "%s%d\223x%d\225\252, %s%d\223x%d\225\252", ns, c->m0, c->m4, ew, c->mc, c->m10);
#else
    sprintf(m1c, s_degfmt_D4e, c->m0, c->m4, c->m8, c->mc, c->m10, c->m14);
#endif
    Subtitle_ShowReplacing(g_Recs_D4e[s4.v].id, s_sextant_D4e, m1c, 2, 1);
}
// 654890 Usecode_ClockAppear: Appear handler of the clock: starts the process that moves hands and pendulum.
void Use_D4e::Usecode_ClockAppear() { if (mc) new ClockProc_D4e(this); }
// 655290 Usecode_UseSpit: Use handler of the spit: the same as its trigger handler.
void Use_D4e::Usecode_UseSpit() { Usecode_TriggerSpit(); }
// 6552A0 Usecode_TriggerSpit: Trigger handler of the spit: switches the turning over (0), on (1) or off (2).
void Use_D4e::Usecode_TriggerSpit()
{
    Obj_D4e *o = g_Recs_D4e[s0.v].id;
    int on = (s0.obj()->flags & 0x4000) == 0x4000;
    P3_D4e p;
    V3_D4e pos(o->posp(&p));
    QRaw_D4e q;
    o->rotp(&q);
    switch (mc & 3) {
    case 2:
        s0.obj()->MaskFlags(~0x4000);
        break;
    case 1:
        s0.obj()->AddFlags(0x4000);
        ((Pig_D4e *)this)->Spit_StartTurning(s0);
        break;
    case 0:
        if (on) {
            s0.obj()->MaskFlags(~0x4000);
        } else {
            s0.obj()->AddFlags(0x4000);
            ((Pig_D4e *)this)->Spit_StartTurning(s0);
        }
        break;
    }
}
// 6556D0 Usecode_SpitAppear: Appear handler of the spit: starts the turning.
void Use_D4e::Usecode_SpitAppear() { if (mc) ((Pig_D4e *)this)->Spit_StartTurning(s0); }
// 655700 Telescope_StoreTarget: Unused: writes the place of a fixed reading (0 degrees N, 0 degrees E) in packed form to property 0x3D of a telescope.
void Use_D4e::Telescope_StoreTarget()
{
    if (s0.obj()->flags & 0x4000) {
        V3_D4e v = Sextant_ToPosition(Sextant_CreateFromAngles(0, 0, 'N', 0, 0, 'E'));
        s0.snd(0x3d, ((unsigned)(int)v.y >> 2) | (((int)v.x & ~3) << 14));
    }
    {
        P3_D4e p;
        V3_D4e pos(s4.obj()->posp(&p));
        s0.getprop(0x3d);
    }
}
// 655B70 Usecode_UseMortar: Use handler of mortar and pestle: starts the process.
void Use_D4e::Usecode_UseMortar() { new MortarProc_D4e(this); }
// 656000 not named: Empty function without a caller after the bellows code.
void Use_D4e::f656000() {}
// 6560B0 Map_GetCurrentNumber: Unused: returns the number of the current map.
int Map_GetCurrentNumber() { return g_Avatar_D4e->cc->m20; }
// 657FB0 Usecode_ContainerAppear: Appear handler of chests and boxes: turns the lid up if the container is open.
void Use_D4e::Usecode_ContainerAppear()
{
    if (mc == 1 && s0.obj()->flags & 0x4000) {
        Quat_D4e q;
        int i = g_Names_D4e->FindId(s_hinge_D4e);
        Model_D4e *m = s0.obj()->GetAppearance();
        Node_D4e *n = m->FindElement(i, 0, 0);
        q.SetAxisAngle_Copy2(V3_D4e(-1, 0, 0), 1.5707964f);
        n->SetRotation(q);
    }
}
