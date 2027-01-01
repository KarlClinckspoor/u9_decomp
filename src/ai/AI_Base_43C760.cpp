#ifdef U9_JP   // symbol-number padding
typedef int zjp0;
#endif
#include "ai/AI.h"
#include "ai/AI_Base_43D700.h"

// load: version <= 5, same fields as the save routine, then look up object record and slot values
struct Vec3_io { float x, y, z; };
struct Raw128_io { char b[128]; };
struct Stream_io {
    void Write(void *p, int size, int n, int f);   // 0x522160
    void Read(void *p, int size, int n, int f);   // 0x5221B0
};
extern Stream_io *g_AD126C;
struct Inner_43C760 { char _0[0x28]; int m_28; char _2c[0xbc]; int m_e8; };
struct Holder_43C760 {
    Inner_43C760 *getb();   // 0x4BF7B0
    Inner_43C760 *GetActorControl();   // 0x4BF7E0
};
struct Rec12_43C760 { int _0; int _4; Holder_43C760 *m_8; };
struct Found_43C760 { int v; };
struct Rec316_43C760 { char b[316]; Found_43C760 *Find(); };   // 0x4F1D90
struct ElemSlot_43C760 {
    int v;
    void Release(int);   // 0x4C3B90
    int acquire(Found_43C760 *);   // 0x4C3910
    void AssertValid();   // 0x4C4E30
};
extern Rec316_43C760 *g_98F31C;
extern Rec12_43C760 *g_8515D0;
struct Io_43C760 {
    char _0[0xc];
    Rec316_43C760 *m_c;
    int m_10;
    int m_14;
    ElemSlot_43C760 m_18;
    Inner_43C760 *m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    char _44[0x4];
    Vec3_io m_48;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    char m_6c;
    char m_6d;
    char _6e[0x2];
    int m_70;
    int m_74;
    Raw128_io m_78;
    char _f8[0xc];
    int m_104;
    char _108[0x31];
    char m_139;
    short m_13a;
    char m_13c;
    char _13d[0x1];
    short m_13e;
    int m_140;
    char _144[0x4];
    int m_148;
    int m_14c;
    int m_150;
    int m_154;
    int m_158;
    Vec3_io m_15c;
    int m_168;
    int m_16c;
    int Load(int f);
};


// 43C760 AI_Base::Load: Reads the fields back (returns 0 if the version is above 5) and rebuilds the pointers to NPC record, object, movement and animation controller; returns the version.
int Io_43C760::Load(int f)
{
    int h = f;
    g_AD126C->Read(&f, 4, 1, h);
    if (f > 5) return 0;
    g_AD126C->Read(&m_20, 4, 1, h);
    g_AD126C->Read(&m_24, 4, 1, h);
    g_AD126C->Read(&m_28, 4, 1, h);
    g_AD126C->Read(&m_2c, 4, 1, h);
    g_AD126C->Read(&m_30, 4, 1, h);
    g_AD126C->Read(&m_34, 4, 1, h);
    g_AD126C->Read(&m_38, 4, 1, h);
    g_AD126C->Read(&m_3c, 4, 1, h);
    g_AD126C->Read(&m_40, 4, 1, h);
    g_AD126C->Read(&m_48, 12, 1, h);
    g_AD126C->Read(&m_54, 4, 1, h);
    g_AD126C->Read(&m_58, 4, 1, h);
    g_AD126C->Read(&m_5c, 4, 1, h);
    g_AD126C->Read(&m_60, 4, 1, h);
    g_AD126C->Read(&m_64, 4, 1, h);
    g_AD126C->Read(&m_68, 4, 1, h);
    g_AD126C->Read(&m_6c, 1, 1, h);
    g_AD126C->Read(&m_6d, 1, 1, h);
    g_AD126C->Read(&m_70, 4, 1, h);
    g_AD126C->Read(&m_74, 4, 1, h);
    g_AD126C->Read(&m_78, 128, 1, h);
    g_AD126C->Read(&m_104, 4, 1, h);
    g_AD126C->Read(&m_139, 1, 1, h);
    g_AD126C->Read(&m_13a, 2, 1, h);
    g_AD126C->Read(&m_13c, 1, 1, h);
    g_AD126C->Read(&m_13e, 2, 1, h);
    g_AD126C->Read(&m_148, 4, 1, h);
    g_AD126C->Read(&m_14c, 4, 1, h);
    g_AD126C->Read(&m_150, 4, 1, h);
    g_AD126C->Read(&m_154, 4, 1, h);
    g_AD126C->Read(&m_158, 4, 1, h);
    g_AD126C->Read(&m_15c, 12, 1, h);
    g_AD126C->Read(&m_168, 4, 1, h);
    g_AD126C->Read(&m_16c, 4, 1, h);
    g_AD126C->Read(&m_140, 4, 1, h);
    m_c = &g_98F31C[m_20];
    Found_43C760 *r = m_c->Find();
    m_18.Release(m_18.v);
    m_18.v = m_18.acquire(r);
    m_18.AssertValid();
    m_1c = g_8515D0[m_18.v].m_8->getb();
    m_10 = m_1c->m_28;
    m_18.AssertValid();
    m_14 = g_8515D0[m_18.v].m_8->GetActorControl()->m_e8;
    return f;
}

// 43CB80 AI_Base::OnAnimEvent: Notification of an animation event (animation id, event number); empty in the base.
void AI_43B8C0::OnAnimEvent(int, int) {}

// 43CB90 AI_Base::OnAnimLoop: Notification that a looping animation jumps back to its start (animation id, position); empty in the base.
void AI_43B8C0::OnAnimLoop(int, int) {}

// 43CBA0 AI_Base::OnAnimEnd: Notification that an animation has ended (animation id); empty in the base.
void AI_43B8C0::OnAnimEnd(int) {}

// 43CC00 AI_Base::OnMoveEnded: Notification that a movement has ended (move mode, move kind, 1 = blocked, 0 = arrived); empty in the base.
void AI_43B8C0::OnMoveEnded(int, int, int) {}

// 43DC90 AI_Base::StartBlock: Raises the shield or weapon to block; empty in the base.
void __stdcall StartBlock() {}
// 43FA00 AI_Base::OnKill: Notification that this creature killed its victim; empty in the base.
void __stdcall OnKill() {}
// 43F660 AI_Base::OnBlockedHit: Notification that this creature blocked a hit (attacker, side, damage); empty in the base.
void __stdcall OnBlockedHit_43F660(int, int, int) {}
// 43F680 not named: Empty virtual function with one argument.
void __stdcall f43F680(int) {}
// 43F970 AI_Base::OnNpcDied: Notification that another NPC has died; empty in the base and never overridden.
void __stdcall OnNpcDied(int) {}
// 43F9A0 not named: Empty notification about an NPC (its twin takes an object); never overridden.
void __stdcall f43F9A0(int) {}
// 43F9D0 not named: Empty notification about an NPC (its twin takes an object); never overridden.
void __stdcall f43F9D0(int) {}
// 43E4C0 AI_Base::GetRadius: Body radius of the creature in world units.
float AI_Base_43D700::GetRadius() { return ent->e0B8() * f3c; }
// 43EFD0 AI_Base::SuspendCombat: Ends the fight and stops the creature from noticing enemies again. No caller found.
void AI_Base_43D700::vf138() { f158 = 1; vf0F0(); }
struct O_43F3D0 { char _p[0xa]; unsigned short w0a; };
extern int g_43F3D0_tab;
// 43F3D0 Object_GetUsecodeId: Returns the usecode id (class number) of the type of an object.
unsigned short __fastcall Object_GetUsecodeId(O_43F3D0 *o) { int i = o->w0a * 16; return *(unsigned short *)(i + g_43F3D0_tab + 4); }
// 43DA90 AI_Base::SpawnDeathBlood: Scatters five blood decals at the first point (and at the second if farther than 256) and optional debris objects.
void AI_Base_43D700::SpawnDeathBlood(Pt3_43D700 a, Pt3_43D700 b, char c1, char c2, float a8, float a9, Tgt_43D700 *a10)
{
    if (b45) {
        int n = 5;
        do { SpawnScatteredDebris(a, g_7856a0[Random_Below_5DDDC0_6(3)], 0, 1, 0x1000, a8, 0); } while (--n);
        Point3i_43D700 d;
        d.x = a.x - b.x; d.y = a.y - b.y; d.z = (short)(a.z - b.z);
        Vec3_43D700 v;
        v.Vector3(*(Vec3_43D700 *)&d);
        if (v.GetLength() > 256.0f) {
            n = 5;
            do { SpawnScatteredDebris(b, g_7856a0[Random_Below_5DDDC0_6(3)], 0, 1, 0x1000, a8, 0); } while (--n);
        }
    }
    if (c1) {
        SpawnScatteredDebris(b, 0xeaf, 0, 0, 0, a9, a10);
        b.x += (int)((float)Random_Range_5E88A0_5(1, 10) * a9);
        b.y += (int)((float)Random_Range_5E88A0_5(1, 10) * a9);
        SpawnScatteredDebris(b, 0xeaf, 0, 0, 0, a9, a10);
        if (c2) SpawnScatteredDebris(b, g_785690[Random_Below_5DDDC0_6(3)], 0, 0, 0, a9, a10);
    }
}
inline int ftoi(float f)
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
// 43EC70 AI_Base::WanderStep: Makes one random walking step between two distances, with curves and a turn-around when stuck.
void AI_Base_43D700::WanderStep(float a, float b, int c, char d)
{
    if (vf11C()) {
        if (!d) f16c = 0;
        float f1, f2;
        ent->e0B0(&f1, &f2);
        Vec3_43D700 w(ent->eD4());
        Vec3_43D700 *p = &f15c;
        w.Subtract(*p);
        if (w.GetLength() > f1 + f1) f168++; else f168 = 0;
        if (f16c == 0 && Random_Range_5E88A0_5(0, 8) == 0 && d) f16c = 4;
        float t, r;
        if (f168 > 4 && d) {
            t = (float)(180 - Random_Range_5E88A0_5(0, 50)) * 0.0174532924f;
            if (Random_Range_5E88A0_5(0, 1) == 0) t = t * -1.0f;
            r = a;
        } else if (f16c) {
            t = 0.785398185f;
            r = a;
            f16c--;
        } else {
            t = (float)Random_Range_5E88A0_5(0, 25) - -25.0f;
            t = (Random_Range_5E88A0_5(0, 1) == 0 ? t * -1.0f : t) * 0.0174532924f;
            r = (float)Random_Range_5E88A0_5((int)a, (int)b);
        }
        Hmtx_43D700 m;
        m.SetIdentity();
        m.Rotate(0x7a, ent->e0CC() + t);
        Vec3_43D700 v2(m.w[1], m.w[5], m.w[9]);
        v2.Scale(r);
        Vec3_43D700 v3(*ent->eD4());
        v3.Add(v2);
        if (f150) {
            int y = ftoi(v3.y);
            int x = ftoi(v3.x);
            BeeLine_Create(f20, x, y, c, 0, 0, 0, 1, f60);
        } else {
            new Obj_43EC70(f20, v3, c, 0, 0, 0, 1, f60, -1, *(int *)&b, 0, 0xc, 3, 0x14);
        }
        *p = v3;
    }
}
// 43D700 AI_Base::SpawnDeathDebris: Drops blood pieces and body debris (types and counts from the config block +1E8) at a point, or at the creature if the null vector is given.
void AI_Base_43D700::SpawnDeathDebris(Vec3_43D700 v)
{
    ElemSlot_43D700 A;
    if (v.EqualsRounded(g_131f6a8)) v = *ent->eD4();
    if (b45 && w1ee) {
        for (int i = 0; i < w1ee; i++) {
            A = SpawnBloodDecal(Point3i_43D700((const float *)&v), g_785388[Random_Below_5DDDC0_6(3)], 0x1000);
            A.obj()->SetScale(g_84e560.Times(f1f0), 1);
            A.obj()->AddFlags(2);
        }
    }
    if (b1f4 && w1fc) {
        for (int j = 0; j < w1fc; j++) {
            A = SpawnBloodDecal(Point3i_43D700((const float *)&v), f1f8, 0);
            A.obj()->SetScale(g_84e560.Times(f200), 1);
            if (b20e) A.obj()->AddFlags(0x1000);
            if (p208) FadeInItem_Start(A, p208, w20c);
        }
    }
    if (b204) {
        A = SpawnBloodDecal(Point3i_43D700((const float *)&v), g_785680[Random_Below_5DDDC0_6(1)], 0);
        A.obj()->SetScale(g_84e560.Times(f200), 1);
        if (p208) FadeInItem_Start(A, p208, w20c);
    }
}

static inline unsigned short tw(Ob14_43D700 *o) { int i = o->w0a * 16; return *(unsigned short *)(i + g_ae7c7c + 4); }
// 43E200 AI_Base::IsFriendly: The faction test: 1 if the other creature is not an enemy (charm leader, team, link number, type).
char AI_Base_43D700::IsFriendly(AI_Base_43D700 *n0)
{ AI_Base_43D700 *n = *(AI_Base_43D700 *volatile *)&n0;
    char r = 0;
    if (this == n) return 1;
    Holder_43D700 *ni = n->info;
    if (ni->f44 == 0x36) return 1;
    if (info->flags48 & 0x1000) {
        int s = f140;
        AI_Base_43D700 *p = 0;
        if (s >= 0) p = (AI_Base_43D700 *)g_98f324->GetAI_4F7260(s);
        else p = n0;
        if (p) {
            if (n == p) goto ok;
            r = p->IsFriendly(n);
        }
        return r;
    }
    if (ni->f44 == 0 && (info->fc4 & 0x2000)) return 1;
    if (c108.Contains_5DDF00(n->f20)) return 0;
    if (b139 == 3) { if (n->info->f44 == 0) goto ok; }
    if (b139 == 2) { if (w13a == n->slot18.obj()->GetLinkNumber()) goto ok; }
    if (b139 == 1) {
#if U9_VER >= 118
        Ob14_43D700 *a = slot18.obj();
        Ob14_43D700 *b = n->slot18.obj();
        if (a->GetLinkNumber() == b->GetLinkNumber()) goto ok;
#else
        if (slot18.obj()->GetLinkNumber() == n->slot18.obj()->GetLinkNumber()) goto ok;
#endif
    }
    if (b139 == 0) {
        unsigned short x = tw(slot18.obj());
        if (x == tw(n->slot18.obj())) goto ok;
    }
    if (slot18.obj()->f14 & 0x100) {
        if (n->slot18.obj()->f14 & 0x100) goto ok;
        unsigned short x = tw(n->slot18.obj());
        if (x == 0x12e || x == 0x3d || x == 0x51) goto ok;
        if (x == 0x4a) r = 1;
        return r;
    } else {
        if (info->f44 == 0 && (n->info->flags48 & 0x8000000)) { r = 0; goto end; }
        if (n->info->f44) { if (n->slot18.obj()->GetLinkNumber() == 0) { ok: r = 1; } }
    }
end:
    return r;
}
