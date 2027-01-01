/* 0x60CBE0 Effect_Factory (35,956 B) with 0x60CAC0 in front: C2 sizes shared endings of the first function of a file one byte short. */
#include "effects/Effect_60CBE0.h"
typedef int pad0; typedef int pad1; typedef int pad2; typedef int pad3;   // name count: order of a product in the prologue
extern int g_991940;
extern int g_991948;
extern unsigned char g_991950;
extern int g_991970;
extern int g_991974;
extern int g_9919b0;
extern int g_9919b8;
extern int g_9919dc;
extern unsigned char g_9919ec;
extern int g_9919f0;
extern unsigned char g_9919f8;
extern unsigned char g_9919fc;
extern int g_991a00;
extern int g_991a0c;
extern int g_992130;
extern int g_993144;
extern int g_993158;
extern unsigned char g_99322c;
extern char g_991658[];
extern "C" char *strncpy(char *, const char *, unsigned);
extern "C" int _stricmp(const char *, const char *);
#define LEN(v) (((float)sqrt(((v).x * (v).x + (v).y * (v).y + (v).z * (v).z))))
#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MAX3(a, b, c) MAX2(a, MAX2(b, c))
// 60CAC0 Effect_SpawnPointToPoint: Creates a general effect between two points, no objects.
Ent_O16a *__fastcall Effect_SpawnPointToPoint(int type, int dur, V3_O16a p1, V3_O16a p2,
    float p4, float p5, float p6, float p7, float p8, float p9, float p10, float p11, float p12, float p13, float p14, float p15)
{
    Slot_O16a s1, s2;
    return Effect_Build(type, dur, s1, p1, s2, p2, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);
}
#ifdef U9_JP  // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3;
#endif
// 60CBE0 Effect_Build: Builds and starts the particle effect of a general effect id (1-47, 1001-1010, 6001) with variants and 12 number parameters; returns the effect object or null.
Ent_O16a *__fastcall Effect_Build(int type, int dur, Slot_O16a s1, V3_O16a p1, Slot_O16a s2, V3_O16a p2,
    float p4, float p5, float p6, float p7, float p8, float p9, float p10, float p11, float p12, float p13, float p14, float p15)
{
    unsigned char c30[3];
    unsigned char c14[3];
    V3_O16a v80, v74, v68;
    int tab[10];
    int n;
    unsigned char a22, a23;
    int i;
    c30[0] = 0; c30[1] = 0; c30[2] = 0;
    c14[0] = 0; c14[1] = 0; c14[2] = 0;
    v80.x = 1.0f; v80.y = 1.0f; v80.z = 1.0f;
    v74.x = 1.0f; v74.y = 1.0f; v74.z = 1.0f;
    v68.z = 1.0f; v68.y = 1.0f; v68.x = 1.0f;
    n = 1;
    tab[0] = 0x107e; tab[1] = 0x107e; tab[2] = 0x107e; tab[3] = 0x107e; tab[4] = 0x107e;
    tab[5] = 0x107e; tab[6] = 0x107e; tab[7] = 0x107e; tab[8] = 0x107e; tab[9] = 0x107e;
    int count = (int)p4;
    if (count > 0) {
        switch (count) {
        case 1: tab[0] = 0x10df; c14[0] = 107; c14[1] = 150; c14[2] = 41; break;
        case 2: tab[0] = 0x111f; c14[0] = 181; c14[1] = 255; c14[2] = 255; break;
        case 3: tab[0] = 0x10a1; c14[0] = 241; c14[1] = 166; c14[2] = 27; break;
        case 4: tab[0] = 0x10ad; c14[0] = 181; c14[1] = 235; c14[2] = 255; break;
        case 5: n = 3; tab[0] = 0x11ae; tab[1] = 0x11af; tab[2] = 0x11b0; c14[0] = 206; c14[1] = 65; c14[2] = 231; break;
        case 6: n = 3; tab[0] = 0x1361; tab[1] = 0x1362; tab[2] = 0x1363; c14[0] = 255; c14[1] = 25; c14[2] = 0; break;
        }
        if (p7 > 0.0f && s1.live()) {
            tab[0] = s1.obj()->ma;
            v68 = s1.obj()->GetScale();
        }
        c30[0] = c14[0] / 3;
        c30[1] = c14[1] / 3;
        c30[2] = c14[2] / 3;
        if (s1.live()) {
            if (s1.obj()->m14 & 0x10) {
                Inner_O16a *in = s1.obj()->GetAppearance();
#if U9_VER >= 107
                if (in->m144.x * (in->m144.y * in->m144.z) == 1.0f)
#elif U9_VER >= 105
                if ((in->m144.x * in->m144.z) * in->m144.y == 1.0f)
#else
                if ((in->m144.y * in->m144.z) * in->m144.x == 1.0f)
#endif
                {
                    v80.x = 1.0f; v80.y = 1.0f; v80.z = 1.0f;
                    v74.x = (float)(c14[0] / MAX3(c14[0], c14[1], c14[2])) * 5.0f;
                    v74.y = (float)(c14[1] / MAX3(c14[0], c14[1], c14[2])) * 5.0f;
                    v74.z = (float)(c14[2] / MAX3(c14[0], c14[1], c14[2])) * 5.0f;
                } else {
                    v80.x = in->m144.x; v80.y = in->m144.y; v80.z = in->m144.z;
                    v74.x = 1.0f; v74.y = 1.0f; v74.z = 1.0f;
                }
                if (s1.GetProperty(0x20) > 5) { a22 = s1.GetProperty(0x20); a23 = 0; } else { a22 = 0; a23 = 255; }
            }
        }
    }
    switch (type) {
    case 1: {
        int i1 = g_78dd54;
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 25;
        o1->m4c = 1.0f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 41;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 43;
        Cur_O16a *c3 = CreateState(o3);
        Op_O16a *o4 = f50be80();
        o4->m4 = g_78dd54;
        o4->m0 = 0;
        o4->m1c = 2.0f;
        Cur_O16a *c4 = CreateState(o4);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 8;
        d1->m4c.x = 0.5f;
        d1->m4c.y = 0.5f;
        d1->m4c.z = 0.5f;
        d1->m58 = 0.2f;
        d1->m18 = 2;
        d1->m84 = 0;
        d1->m88 = 30;
        d1->m78 = 8.0f;
        d1->m7c = 6.0f;
        d1->mfa[0] = 4257;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 15;
        d2->m68 = 1;
        d2->m3a0.n = 2;
        d2->m3a0.v[0] = 0;
        d2->m3a0.v[1] = 255;
        d2->m3a0.at[0] = 0;
        d2->m3a0.at[1] = 15;
        d2->mb0 = 1;
        d2->mfa[0] = 4306;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(0);
        d3->mc = 8;
        d3->m4c.x = 0.25f;
        d3->m4c.y = 0.25f;
        d3->m4c.z = 0.25f;
        d3->m58 = 0.1f;
        d3->m8c = 1;
        d3->ma4.x = 0.0f;
        d3->ma4.y = 0.0f;
        d3->ma4.z = 1.0f;
        d3->ma0 = 6.0f;
        d3->mfa[0] = 4276;
        d3->md8 = 4;
        Set_O16a *t3 = EffectTemplate_Create(d3, t1, 0, t2, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(0);
        d4->mc = 12;
        d4->m10 = 3;
        d4->m4c.x = 0.01f;
        d4->m4c.y = 0.01f;
        d4->m4c.z = 0.01f;
        d4->m258.n = 2;
        d4->m258.v[0].x = 0.01f;
        d4->m258.v[0].y = 0.01f;
        d4->m258.v[0].z = 0.01f;
        d4->m258.v[1].x = 0.25f;
        d4->m258.v[1].y = 0.25f;
        d4->m258.v[1].z = 0.25f;
        d4->m258.at[0] = 0;
        d4->m258.at[1] = 12;
        d4->m144 = 80;
        d4->m18 = 3;
        d4->m48 = p5;
        d4->mfa[0] = 4275;
        Set_O16a *t4 = EffectTemplate_Create(d4, 0, 0, t3, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->mc = i1;
        d5->m1c = p1;
        d5->me0 = 1;
        d5->me4 = 1;
        d5->me8 = 11;
        d5->mfa[0] = 4239;
        Set_O16a *t5 = EffectTemplate_Create(d5, 0, t4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d6 = CloneForObject(&s1);
        d6->mc = i1;
        d6->m1c = p1;
        d6->me0 = 1;
        d6->me4 = 1;
        d6->me8 = 17;
        d6->mfa[0] = 4239;
        Set_O16a *t6 = EffectTemplate_Create(d6, 0, t4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t5->StartEffect();
        return t6->StartEffect();
    }
    case 2: {
        V3_O16a ld4;
        if (p8 != -1.0f) {
            ld4.x = p8;
            ld4.y = p9;
            ld4.z = p10;
        } else {
            ld4.x = 0.0f;
            ld4.y = 0.0f;
            ld4.z = 0.0f;
        }
        int i1 = g_78dd54;
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 33;
        o1->m4c = -1.0f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 25;
        o2->m4c = -2.0f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 0;
        o3->m1c = -1.0f;
        Cur_O16a *c3 = CreateState(o3);
        Op_O16a *o4 = f50be80();
        o4->m4 = g_78dd54;
        o4->m0 = 8;
        o4->m1c = 0.1f;
        Cur_O16a *c4 = CreateState(o4);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 18;
        d1->m4c.x = 0.5f;
        d1->m4c.y = 0.5f;
        d1->m4c.z = 0.5f;
        d1->mfa[0] = 4470;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 70;
        d2->m4c.x = 0.05f;
        d2->m4c.y = 0.05f;
        d2->m4c.z = 0.05f;
        d2->m58 = 0.02f;
        d2->m18 = 2;
        d2->m48 = p5;
        d2->m78 = 5.0f;
        d2->mfa[0] = 4472;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, t1, 0, 0, 0, 0, c3, c4, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = i1;
        d3->m1c = p1;
        d3->m6c = ld4;
        d3->mfa[0] = 4239;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t3->StartEffect();
    }
    case 3: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 16;
        Cur_O16a *c1 = CreateState(o1);
        c1->m8 = p2;
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 46;
        o2->m1c = 0.5f;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->m8 = 1;
        d1->mc = 5;
        d1->m1c.x = p1.x + (p2.x - p1.x) * 0.5f;
        d1->m1c.y = p1.y + (p2.y - p1.y) * 0.5f;
        d1->m1c.z = p1.z + (p2.z - p1.z) * 0.5f;
        d1->m161 = 1;
        d1->m162 = 206;
        d1->m163 = 203;
        d1->m164 = 222;
        d1->m16c = 1500;
        d1->m171 = 1;
        d1->mfa[0] = 4239;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = 5;
        d2->m4c.x = 0.5f;
        d2->m4c.z = 0.5f;
        d2->mfa[0] = 4354;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = 5;
        d3->m4c.x = 1.0f;
        d3->m4c.z = 1.0f;
        d3->mf8 = 1;
        d3->mf9 = 1;
        d3->mf4 = 9;
        d3->mfa[0] = 4370;
        d3->mfa[1] = 4371;
        d3->mfa[2] = 4372;
        d3->mfa[3] = 4373;
        d3->mfa[4] = 4374;
        d3->mfa[5] = 4375;
        d3->mfa[6] = 4376;
        d3->mfa[7] = 4377;
        d3->mfa[8] = 4378;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(&s1);
        d4->mc = 5;
        d4->m1c = p1;
        d4->m4c.x = 1.0f;
        d4->m4c.z = 1.0f;
        d4->mf8 = 1;
        d4->mf9 = 1;
        d4->mf4 = 7;
        d4->mfa[0] = 4361;
        d4->mfa[1] = 4362;
        d4->mfa[2] = 4363;
        d4->mfa[3] = 4365;
        d4->mfa[4] = 4366;
        d4->mfa[5] = 4367;
        d4->mfa[6] = 4368;
        Set_O16a *t4 = EffectTemplate_Create(d4, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, t3, t2, 0, 0, 0, 0, 0, 0, 0, 0);
        Ent_O16a *e1 = t4->StartEffect();
        t1->StartEffect();
        return e1;
    }
    case 4: {
        int i1 = (int)p6;
        int i2 = (int)p5;
        return Effect_SpawnSpellObjectToObject(140, 3, s1, s1, i2, i1, -1, -1);
    }
    case 5: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 19;
        o2->m50 = s1;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 8;
        d1->m80 = 0;
        d1->m18 = 1;
        d1->m38 = p5;
        d1->m3c = p5;
        d1->m40 = p6;
        d1->m7c = 5.0f;
        d1->mfa[0] = 4319;
        d1->m3a0.n = 4;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 3;
        d1->m3a0.at[2] = 5;
        d1->m3a0.at[3] = 8;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = (int)Poof_RandomSignedInt_50F690_2(4) + 8;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = g_78dd54;
        d3->m1c = p1;
        d3->mfa[0] = 4239;
        d3->me4 = 1;
        d3->me8 = (int)Poof_RandomSignedInt_50F690_2(4) + 12;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t1, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t3->StartEffect();
        return t2->StartEffect();
    }
    case 6: {
        int x1;
        int x2;
        int x3;
        float x4;
        int x5;
        float x6;
        float x7;
        int x8;
        int x10;
        float x12;
        int x13;
        float x14;
        float x15;
        Set_O16a *x17;
        Set_O16a *x19;
        Loc_O16a l158;
        x4 = p5;
        unsigned char b1 = (int)p6 & 1;
        a22 = (int)p7 > 0;
        int i1 = (int)p8;
        int i2 = (int)p9;
        int i3 = (int)p11;
        if ((int)p10 != 0 && a22 == 0 && i3 == -1) a23 = 1;
        else { a23 = 0; if (p10 == 1.0f) a23 = 1; }
        int i4 = (int)(p13 < 0.0f ? 0.0f : p13);
        if (p5 >= 5e+02f) {
            x13 = 8;
            x14 = 1.8f;
            x8 = 30;
            x6 = 4.0f;
            x3 = 800;
            x12 = 6.0f;
            x2 = 50;
            x7 = 4.0f;
            x10 = 200;
            x15 = 2e+02f;
            x1 = 3000;
            x5 = 1000;
        } else if (p5 >= 3e+02f) {
            x13 = 8;
            x14 = 1.2f;
            x8 = 30;
            x6 = 3.0f;
            x3 = 800;
            x12 = 6.0f;
            x2 = 50;
            x7 = 3.0f;
            x10 = 200;
            x15 = 1.5e+02f;
            x1 = 3000;
            x5 = 800;
        } else if (p5 >= 1.7e+02f) {
            x13 = 8;
            x14 = 0.8f;
            x8 = 30;
            x6 = 2.5f;
            x3 = 500;
            x12 = 3.0f;
            x2 = 50;
            x7 = 2.5f;
            x10 = 200;
            x15 = 3e+01f;
            x1 = 2000;
            x5 = 500;
        } else if (p5 >= 9e+01f) {
            x13 = 8;
            x14 = 0.8f;
            x8 = 20;
            x6 = 2.0f;
            x3 = 220;
            x12 = 0.8f;
            x2 = 40;
            x7 = 2.0f;
            x10 = 100;
            x15 = 2e+01f;
            x1 = 1200;
            x5 = 400;
        } else if (p5 >= 4e+01f) {
            x13 = 3;
            x14 = 0.4f;
            x8 = 15;
            x6 = 1.0f;
            x3 = 150;
            x12 = 0.8f;
            x2 = 30;
            x7 = 1.0f;
            x10 = 60;
            x15 = 8.0f;
            x1 = 800;
            x5 = 400;
        } else if (p5 >= 2e+01f) {
            x13 = 3;
            x14 = 0.2f;
            x8 = 10;
            x6 = 0.5f;
            x3 = 140;
            x12 = 0.8f;
            x2 = 25;
            x7 = 0.4f;
            x10 = 40;
            x15 = 6.0f;
            x1 = 500;
            x5 = 350;
        } else if (p5 >= 8.0f) {
            x13 = 3;
            x14 = 0.05f;
            x8 = 15;
            x6 = 0.2f;
            x3 = 70;
            x12 = 0.8f;
            x2 = 30;
            x7 = 0.2f;
            x10 = 25;
            x15 = 4.0f;
            x1 = 100;
            x5 = 350;
        } else {
            x4 = 3.0f;
            x13 = 3;
            x14 = 0.03f;
            x8 = 12;
            x6 = 0.15f;
            x3 = 50;
            x12 = 0.8f;
            x2 = 10;
            x7 = 0.1f;
            x10 = 18;
            x15 = 2.0f;
            x1 = 80;
            x5 = 300;
        }
        if (p12 != -1.0f) {
            x6 = p12;
        }
        if (i1 < 0 && g_8515d0[s1.v].id != 0) {
            Obj_O16a *ob1 = s1.obj();
            if ((ob1->m14 & 16) && s1.v != 0 && ob1 != 0) {
                Loc_O16a *loc1 = MarkerPolygon_FindFirstInObject(&l158, ob1, 50, 0);
                if (loc1->m4 == 50) {
                    p1 = loc1->GetCornerPosition();
                }
            }
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 0;
        o1->m1c = -0.25f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 13;
        o2->m1c = 2e+01f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 7;
        o3->m20 = x1;
        o3->m24 = -1;
        o3->m1c = x12;
        o3->m34 = 10;
        o3->m10.x = p1.x;
        o3->m10.y = p1.y;
        o3->m10.z = (float)x1 + p1.z;
        Cur_O16a *c3 = CreateState(o3);
        Op_O16a *o4 = f50be80();
        o4->m4 = g_78dd54;
        o4->m0 = 7;
        o4->m20 = x3 * 2;
        o4->m24 = -1;
        o4->m1c = x12;
        o4->m34 = 10;
        o4->m10.x = p1.x;
        o4->m10.y = p1.y;
        o4->m10.z = (float)x3 + p1.z;
        Cur_O16a *c4 = CreateState(o4);
        Op_O16a *o5 = f50be80();
        o5->m4 = g_78dd54;
        o5->m0 = 43;
        Cur_O16a *c5 = CreateState(o5);
        Op_O16a *o6 = f50be80();
        o6->m4 = g_78dd54;
        o6->m0 = 54;
        Cur_O16a *c6 = CreateState(o6);
        Op_O16a *o7 = f50be80();
        o7->m4 = g_78dd54;
        o7->m0 = 23;
        o7->m50 = s1;
        o7->m54 = 50;
        CreateState(o7);
        Def_O16a *d1 = CloneForObject(0);
        d1->m4c.x = 0.7f;
        d1->m4c.y = 0.7f;
        d1->m4c.z = 0.7f;
        d1->m58 = 0.2f;
        d1->mfa[0] = 4239;
        d1->m14e = 1;
        d1->m154 = 3204;
        d1->m158 = g_991970;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 10;
        d2->m18 = 3;
        d2->m44 = 0.0f;
        d2->m48 = x4 * 0.5f;
        d2->m64 = 0.4f;
        d2->m8c = 1;
        d2->ma4.x = 0.0f;
        d2->ma4.y = 0.0f;
        d2->ma4.z = 1.0f;
        d2->ma0 = 6.0f;
        d2->mfa[0] = 5158;
        d2->m409 = 1;
        d2->m408 = 1;
        d2->m40c[0] = 822;
        d2->m40c[1] = 823;
        d2->m40c[2] = 824;
        d2->m40c[3] = 825;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = g_78dd54;
        d3->m34 = 0;
        d3->m1c = p1;
        d3->me0 = 0;
        d3->me4 = 1;
        d3->me8 = (int)Poof_RandomIntInRange_50F720_2(21, 31);
        d3->mfa[0] = 4239;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(&s1);
        d4->mc = g_78dd54;
        d4->m34 = 0;
        d4->m1c = p1;
        d4->me0 = 0;
        d4->me4 = 1;
        d4->me8 = (int)Poof_RandomIntInRange_50F720_2(11, 21);
        d4->mfa[0] = 4239;
        EffectTemplate_Create(d4, t3, t2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(0);
        d5->mc = x2;
        d5->m10 = x13;
        d5->m18 = 3;
        d5->m44 = 0.0f;
        d5->m48 = x15;
        d5->m4c.x = x7;
        d5->m4c.y = x7;
        d5->m4c.z = x7;
        d5->m58 = x14;
        d5->m1af = 1;
        d5->m144 = 255;
        d5->m3a0.n = 4;
        d5->m3a0.v[0] = 255;
        d5->m3a0.v[1] = 128;
        d5->m3a0.v[2] = 192;
        d5->m3a0.v[3] = 255;
        d5->mfa[0] = 4494;
        if (x4 == 3.0f) {
            if (i2 == -1) {
                x17 = EffectTemplate_Create(d5, 0, 0, 0, c2, 0, 0, 0, c1, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                x17 = EffectTemplate_Create(d5, 0, 0, 0, c6, c2, 0, 0, c1, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        } else {
            if (i2 == -1) {
                x17 = EffectTemplate_Create(d5, 0, 0, 0, 0, 0, 0, 0, c3, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                x17 = EffectTemplate_Create(d5, 0, 0, 0, c6, 0, 0, 0, c3, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        Def_O16a *d6 = CloneForObject(&s1);
        if (i2 == -1) {
            d6->mc = g_78dd54;
        } else {
            d6->mc = i2;
        }
        d6->m1c = p1;
        d6->m1c.z = (float)x10 + p1.z;
        d6->me4 = 1;
        d6->me8 = 3;
        d6->mfa[0] = 4239;
        if (i1 >= 0 && g_8515d0[s1.v].id != 0) {
            Obj_O16a *ob2 = s1.obj();
            if ((ob2->m14 & 16) && s1.v != 0 && ob2 != 0) {
                d6->m150 = s1;
                d6->m154 = 1206;
                d6->m158 = i1;
            }
        }
        Set_O16a *t8 = EffectTemplate_Create(d6, 0, x17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d7 = CloneForObject(&s1);
        d7->mc = 15;
        d7->mfa[0] = 4239;
        Set_O16a *t9 = EffectTemplate_Create(d7, 0, 0, t8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d8 = CloneForObject(0);
        d8->mc = x8;
        d8->m10 = x13;
        d8->m18 = 3;
        d8->m44 = 0.0f;
        d8->m48 = x4;
        d8->mfa[0] = 4493;
        d8->m4c.x = x6;
        d8->m4c.y = x6;
        d8->m4c.z = x6;
        if (a22 != 0 && s1.live()) {
            d8->mfa[0] = s1.obj()->ma;
            Obj_O16a *ob3 = s1.obj();
            d8->m4c = ob3->GetScale();
            d8->m4c.x *= x6;
            d8->m4c.y *= x6;
            d8->m4c.z *= x6;
        }
        if (i3 != -1) {
            d8->mfa[0] = i3;
            d8->m4c.x = x6;
            d8->m4c.y = x6;
            d8->m4c.z = x6;
        }
        d8->m58 = x14;
        d8->m1af = 1;
        d8->m144 = 255;
        d8->m3a0.n = 7;
        d8->m3a0.v[0] = 255;
        d8->m3a0.v[1] = 128;
        d8->m3a0.v[2] = 128;
        d8->m3a0.v[3] = 128;
        d8->m3a0.v[4] = 128;
        d8->m3a0.v[5] = 128;
        d8->m3a0.v[6] = 255;
        if (i2 != -1) {
            d8->m204.n = 2;
            d8->m204.v[0] = x8;
            d8->m204.v[1] = 0;
            d8->m204.at[0] = 0;
            d8->m204.at[1] = i2;
        }
        if (x4 == 3.0f) {
            if (i2 == -1) {
                x19 = EffectTemplate_Create(d8, 0, 0, 0, c2, 0, 0, 0, c1, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                x19 = EffectTemplate_Create(d8, 0, 0, 0, c6, c2, 0, 0, c1, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        } else if (i2 == -1) {
            x19 = EffectTemplate_Create(d8, 0, 0, 0, 0, 0, 0, 0, c4, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            x19 = EffectTemplate_Create(d8, 0, 0, 0, c6, 0, 0, 0, c4, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        Def_O16a *d9 = CloneForObject(&s1);
        d9->m8 = 1;
        if (i2 == -1) {
            d9->mc = g_78dd54;
        } else {
            d9->mc = i2;
        }
        d9->mdc = 5;
        d9->mf0 = 1;
        d9->m1c = p1;
        if (a23 != 0) {
            d9->m161 = 1;
            d9->m16c = x5;
            if (i3 == 5435) {
                d9->m162 = 0;
                d9->m163 = 192;
                d9->m164 = 255;
            } else {
                d9->m162 = 241;
                d9->m163 = 166;
                d9->m164 = 27;
            }
        }
        d9->mfa[0] = 4239;
        if (i1 >= 0 && g_8515d0[s1.v].id != 0) {
            Obj_O16a *ob4 = s1.obj();
            if ((ob4->m14 & 16) && s1.v != 0 && ob4 != 0) {
                d9->m150 = s1;
                d9->m154 = 1206;
                d9->m158 = i1;
                d9->m15c = i4;
            }
        }
        Set_O16a *t14 = EffectTemplate_Create(d9, 0, x19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Ent_O16a *e1 = t14->StartEffect();
        if (b1 != 0) {
            t9->StartEffect();
        }
        return e1;
    }
    case 7: {
        float sc = 1.0f;
        Set_O16a *x1;
        Set_O16a *x2;
        a22 = (int)p7 > 0;
        int i1 = (int)p8;
        int i2 = (int)p10;
        if ((int)p9 != 0 && a22 == 0 && i2 == -1) {
            a23 = 1;
        } else {
            a23 = 0;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 0;
        o1->m1c = -0.8f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 0;
        o2->m1c = -0.8f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 43;
        Cur_O16a *c3 = CreateState(o3);
        Op_O16a *o4 = f50be80();
        o4->m4 = g_78dd54;
        o4->m0 = 54;
        Cur_O16a *c4 = CreateState(o4);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 40;
        d1->m10 = 8;
        d1->m18 = 1;
        d1->m38 = p5 * 0.8f;
        d1->m3c = p6 * 0.8f;
        d1->m4c.x = sc;
        d1->m4c.y = sc;
        d1->m4c.z = sc;
        d1->m58 = 0.8f;
        d1->m1af = 1;
        d1->m144 = 255;
        d1->m3a0.n = 4;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 128;
        d1->m3a0.v[2] = 192;
        d1->m3a0.v[3] = 255;
        d1->mfa[0] = 4494;
        if (i1 == -1) {
            x1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            x1 = EffectTemplate_Create(d1, 0, 0, 0, c4, 0, 0, 0, c2, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        Def_O16a *d2 = CloneForObject(&s1);
        if (i1 == -1) {
            d2->mc = g_78dd54;
        } else {
            d2->mc = i1;
        }
        d2->m1c = p1;
        d2->m1c.z = p1.z + 100.0f;
        d2->me4 = 1;
        d2->me8 = 3;
        d2->mfa[0] = 4239;
        Set_O16a *t3 = EffectTemplate_Create(d2, 0, x1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = 15;
        d3->mfa[0] = 4239;
        EffectTemplate_Create(d3, 0, 0, t3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(0);
        d4->mc = 20;
        d4->m10 = 8;
        d4->m18 = 1;
        d4->m38 = p5;
        d4->m3c = p6;
        d4->mfa[0] = 4493;
        d4->m4c.x = sc;
        d4->m4c.y = sc;
        d4->m4c.z = sc;
        if (a22 != 0 && s1.live()) {
            d4->mfa[0] = s1.obj()->ma;
            Obj_O16a *ob1 = s1.obj();
            d4->m4c = ob1->GetScale();
            d4->m4c.x *= sc;
            d4->m4c.y *= sc;
            d4->m4c.z *= sc;
        }
        if (i2 != -1) {
            d4->mfa[0] = i2;
            d4->m4c.x = sc;
            d4->m4c.y = sc;
            d4->m4c.z = sc;
        }
        d4->m58 = 0.8f;
        d4->m1af = 1;
        d4->m144 = 255;
        d4->m3a0.n = 7;
        d4->m3a0.v[0] = 255;
        d4->m3a0.v[1] = 128;
        d4->m3a0.v[2] = 128;
        d4->m3a0.v[3] = 128;
        d4->m3a0.v[4] = 128;
        d4->m3a0.v[5] = 128;
        d4->m3a0.v[6] = 255;
        if (i1 != -1) {
            d4->m204.n = 2;
            d4->m204.v[0] = 20;
            d4->m204.v[1] = 0;
            d4->m204.at[0] = 0;
            d4->m204.at[1] = i1;
        }
        if (i1 == -1) x2 = EffectTemplate_Create(d4, 0, 0, 0, 0, 0, 0, 0, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        else x2 = EffectTemplate_Create(d4, 0, 0, 0, c4, 0, 0, 0, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->m8 = 1;
        if (i1 == -1) {
            d5->mc = g_78dd54;
        } else {
            d5->mc = i1;
        }
        d5->mdc = 5;
        d5->m1c = p1;
        if (a23 != 0) {
            d5->m161 = 1;
            d5->m162 = 241;
            d5->m163 = 166;
            d5->m164 = 27;
            d5->m16c = 800;
        }
        d5->mfa[0] = 4239;
        Set_O16a *t7 = EffectTemplate_Create(d5, 0, x2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t7->StartEffect();
    }
    case 8: {
        int x1;
        int x2;
        float x3;
        int x4;
        float x5;
        float x6;
        Set_O16a *x7;
        int x8;
        x3 = p5;
        int i1 = (int)p8;
        if (p5 >= 5e+02f) {
            x1 = 100;
            x2 = 16;
            x5 = 4.0f;
            x6 = 1.8f;
            x4 = 800;
        } else if (p5 >= 3e+02f) {
            x1 = 100;
            x2 = 16;
            x5 = 3.0f;
            x6 = 1.2f;
            x4 = 800;
        } else if (p5 >= 1.7e+02f) {
            x1 = 100;
            x2 = 16;
            x5 = 2.5f;
            x6 = 0.8f;
            x4 = 500;
        } else if (p5 >= 9e+01f) {
            x1 = 80;
            x2 = 16;
            x5 = 2.0f;
            x6 = 0.8f;
            x4 = 220;
        } else if (p5 >= 4e+01f) {
            x1 = 60;
            x2 = 6;
            x5 = 1.0f;
            x6 = 0.4f;
            x4 = 150;
        } else if (p5 >= 2e+01f) {
            x1 = 50;
            x2 = 6;
            x5 = 0.5f;
            x6 = 0.2f;
            x4 = 140;
        } else if (p5 >= 8.0f) {
            x1 = 40;
            x2 = 6;
            x5 = 0.2f;
            x6 = 0.05f;
            x4 = 70;
        } else {
            x3 = 3.0f;
            x1 = 30;
            x2 = 6;
            x5 = 0.15f;
            x6 = 0.03f;
            x4 = 50;
        }
        Op_O16a *o1 = f50be80();
        float f1 = (float)x4;
        o1->m4 = g_78dd54;
        o1->m0 = 7;
        o1->m20 = (int)(f1 * 1.1f);
        o1->m24 = -1;
        o1->m1c = 1.0f;
        o1->m34 = 7;
        o1->m10.x = p1.x;
        o1->m10.y = p1.y;
        o1->m10.z = f1 + p1.z;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 54;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = x1;
        d1->m10 = x2;
        d1->m18 = 3;
        d1->m44 = 0.0f;
        d1->m48 = x3;
        d1->m4c.x = x5;
        d1->m4c.y = x5;
        d1->m4c.z = x5;
        d1->m58 = x6;
        d1->m1af = 1;
        d1->m144 = 255;
        d1->m3a0.n = 4;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 128;
        d1->m3a0.v[2] = 192;
        d1->m3a0.v[3] = 255;
        d1->mfa[0] = 4494;
        if (i1 == -1) {
            Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            x7 = t1;
        } else {
            Set_O16a *t2 = EffectTemplate_Create(d1, 0, 0, 0, c3, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            x7 = t2;
        }
        Def_O16a *d2 = CloneForObject(&s1);
        if (i1 == -1) d2->mc = g_78dd54;
        else d2->mc = i1;
        d2->m8 = 1;
        d2->m1c = p1;
        d2->me4 = 1;
        d2->me8 = 3;
        d2->mfa[0] = 4239;
        Set_O16a *t3 = EffectTemplate_Create(d2, 0, x7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t3->StartEffect();
    }
    case 9: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 0;
        o1->m1c = 1.0f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 8;
        o2->m1c = 0.05f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 47;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 20;
        d1->m10 = 10;
        d1->m18 = 2;
        d1->m44 = 0.0f;
        d1->m48 = 7.0f;
        d1->m78 = 2e+01f;
        d1->m7c = 4.0f;
        d1->m4c = v68;
        d1->m58 = 0.6f;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 20;
        d2->md8 = 30;
        d2->m161 = 1;
        d2->m162 = c14[0];
        d2->m163 = c14[1];
        d2->m164 = c14[2];
        d2->m16c = 1000;
        d2->m171 = 1;
        d2->m484.n = 2;
        d2->m484.v[0].r = c14[0];
        d2->m484.v[0].g = c14[1];
        d2->m484.v[0].b = c14[2];
        d2->m484.v[1].r = c30[0];
        d2->m484.v[1].g = c30[1];
        d2->m484.v[1].b = c30[2];
        d2->m484.at[0] = 0;
        d2->m484.at[1] = 20;
        d2->mfa[0] = 4239;
        Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(0);
        d3->mc = 6;
        d3->m10 = 2;
        d3->m18 = 2;
        d3->m44 = 0.0f;
        d3->m48 = 7.0f;
        d3->m78 = 3.0f;
        d3->m7c = 2.0f;
        d3->m4c = v68;
        d3->m58 = 0.3f;
        d3->mf9 = 1;
        d3->mf4 = n;
        for (i = 0; i <= n; i++) d3->mfa[i] = tab[i];
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(0);
        d4->m8 = 1;
        d4->mc = 30;
        d4->m10 = 5;
        d4->m38 = p5;
        d4->m3c = p5;
        d4->m40 = 0.0f;
        d4->m6c.z = 4e+01f;
        d4->m7c = 5.0f;
        d4->mfa[0] = 4239;
        d4->mdc = 3;
        d4->mf0 = 1;
        d4->m161 = 1;
        d4->m162 = c14[0];
        d4->m163 = c14[1];
        d4->m164 = c14[2];
        d4->m16c = 400;
        Set_O16a *t4 = EffectTemplate_Create(d4, 0, t3, t2, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->mc = g_78dd54;
        d5->m1c = p2;
        d5->me4 = 1;
        d5->me8 = (int)(Poof_RandomSignedInt_50F690_2(7) + p6);
        Set_O16a *t5 = EffectTemplate_Create(d5, 0, t4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t5->StartEffect();
    }
    case 10: {
        float x1;
        int x2;
        x1 = p5;
        if (p5 == 1.0f) {
            x1 = 3.0f;
        } else if (p5 > 1.7e+02f) {
            x1 = 1.7e+02f;
        }
        x2 = 4;
        if (p6 == 8.0f) {
            x2 = 8;
        } else if (p6 == 2e+01f) {
            x2 = 12;
        } else if (p6 == 4e+01f) {
            x2 = 16;
        } else if (p6 == 9e+01f) {
            x2 = 20;
        } else if (p6 == 1.7e+02f) {
            x2 = 24;
        } else if (p6 == 3e+02f) {
            x2 = 28;
        } else if (p6 == 5e+02f) {
            x2 = 32;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 47;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(0);
        d1->m8 = 1;
        d1->mc = 15;
        d1->m4c.x = 2.0f;
        d1->m4c.y = 2.0f;
        d1->m4c.z = 2.0f;
        d1->m58 = 0.5f;
        d1->m18 = 2;
        d1->m44 = 0.0f;
        d1->m48 = x1;
        d1->mfa[0] = 4253;
        d1->md8 = 20;
        d1->m161 = 1;
        d1->m162 = 241;
        d1->m163 = 166;
        d1->m164 = 27;
        d1->m16c = 800;
        d1->m484.n = 3;
        d1->m484.v[0].r = 241;
        d1->m484.v[0].g = 166;
        d1->m484.v[0].b = 27;
        d1->m484.v[1].r = 255;
        d1->m484.v[1].g = 241;
        d1->m484.v[1].b = 100;
        d1->m484.v[2].r = 131;
        d1->m484.v[2].g = 60;
        d1->m484.v[2].b = 11;
        d1->m484.at[0] = 0;
        d1->m484.at[1] = 4;
        d1->m484.at[2] = 15;
        d1->m174 = g_991a0c;
        d1->m178 = g_9919ec;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = x2;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 1;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 11: {
        int x1;
        int x2;
        int x3;
        int x4;
        float x5;
        V3_O16a lb8;
        x3 = 4915;
        x2 = 5000;
        x1 = 5028;
        switch (count) {
        case 1:
            x3 = 4915;
            x2 = 5000;
            x1 = 5028;
            break;
        case 2:
            x3 = 4916;
            x2 = 5001;
            x1 = 5029;
            break;
        case 3:
            x3 = 4914;
            x2 = 4999;
            x1 = 5027;
            break;
        case 4:
            x3 = 4917;
            x2 = 5002;
            x1 = 5030;
            break;
        case 5:
            x3 = 4920;
            x2 = 5003;
            x1 = 5031;
            break;
        case 6:
            x3 = 4912;
            x2 = 4997;
            x1 = 5025;
            break;
        }
        x4 = 0;
        if (p8 != -1.0f) {
            x4 = (int)p8;
        }
        x5 = 6e+01f;
        if (p9 != -1.0f) {
            float f1 = p9 * 4.26f;
            x5 = f1;
        }
        V3_O16a le0(p1);
        if (x4 != 0 && s1.ready()) {
            Inner_O16a *in1 = s1.obj()->GetAppearance();
            Node_O16a *nd1 = in1->FindElement(x4, 0, 0);
            if (nd1 != 0) {
                in1->UpdateMatrices();
                le0 = nd1->GetWorldPosition();
            }
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 47;
        CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 8;
        o2->m1c = 0.1f;
        Cur_O16a *c1 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 3;
        d1->m4c.x = 3.0f;
        d1->m4c.y = 3.0f;
        d1->m4c.z = 3.0f;
        d1->m161 = 1;
        d1->m162 = c14[0];
        d1->m163 = c14[1];
        d1->m164 = c14[2];
        d1->m16c = 1000;
        d1->m171 = 1;
        d1->mfa[0] = x1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 12;
        d2->m10 = 4;
        d2->m4c.x = 0.25f;
        d2->m4c.y = 0.25f;
        d2->m4c.z = 0.25f;
        d2->m58 = 0.15f;
        d2->m18 = 2;
        d2->m44 = 0.0f;
        d2->m48 = 7.0f;
        d2->m7c = 5.0f;
        d2->m4c = v68;
        d2->m58 = 0.3f;
        d2->mfa[0] = x2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->m8 = 1;
        d3->m1c = le0;
        lb8 = p2 - le0;
        float len = LEN(lb8);
        float f2 = x5 / len;
        d3->m6c.x = f2 * lb8.x;
        d3->m6c.y = f2 * lb8.y;
        d3->m6c.z = f2 * lb8.z;
        d3->mc = (int)(len / x5);
        d3->m13c = 1;
        d3->m17c = 60003;
        d3->mfa[0] = x3;
        d3->mdc = 3;
        d3->mf0 = 1;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t3->StartEffect();
    }
    case 12: {
        float f1 = p5 * 0.1f;
        Def_O16a *d1 = CloneForObject(0);
        Obj_O16a *ob1 = s1.obj();
        d1->m4c = ob1->GetScale();
        d1->m14e = 1;
        Obj_O16a *ob2 = s1.obj();
        d1->m154 = ob2->GetAppearanceNumber();
        d1->m158 = g_991974;
        d1->mfa[0] = 4239;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->m8c = 1;
        d2->m90 = s1.obj()->GetRotation();
        d2->m4c.x = f1;
        d2->m4c.y = f1;
        d2->m4c.z = f1;
        d2->mfa[0] = 5131;
        d2->m408 = 1;
        d2->m40c[0] = 1061;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 13: {
        int i1 = g_78dd54;
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 16;
        Cur_O16a *c1 = CreateState(o1);
        c1->m8 = p2;
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 46;
        o2->m1c = 0.5f;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 3;
        d1->m4c.x = 2.0f;
        d1->m4c.y = 2.0f;
        d1->m4c.z = 2.0f;
        d1->mfa[0] = 5031;
        d1->m161 = 1;
        d1->m162 = 206;
        d1->m163 = 203;
        d1->m164 = 222;
        d1->m16c = 1500;
        d1->m171 = 1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = i1;
        d2->m1c.x = p1.x + (p2.x - p1.x) * 0.5f;
        d2->m1c.y = p1.y + (p2.y - p1.y) * 0.5f;
        d2->m1c.z = p1.z + (p2.z - p1.z) * 0.5f;
        d2->m161 = 1;
        d2->m162 = 206;
        d2->m163 = 203;
        d2->m164 = 222;
        d2->m16c = 1500;
        d2->m171 = 1;
        d2->mfa[0] = 4239;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, t1, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = i1;
        d3->m4c.x = 0.5f;
        d3->m4c.z = 0.5f;
        d3->mfa[0] = 4354;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(&s1);
        d4->mc = i1;
        d4->m4c.x = 1.0f;
        d4->m4c.z = 1.0f;
        d4->mf8 = 1;
        d4->mf9 = 1;
        d4->mf4 = 9;
        d4->mfa[0] = 4370;
        d4->mfa[1] = 4371;
        d4->mfa[2] = 4372;
        d4->mfa[3] = 4373;
        d4->mfa[4] = 4374;
        d4->mfa[5] = 4375;
        d4->mfa[6] = 4376;
        d4->mfa[7] = 4377;
        d4->mfa[8] = 4378;
        Set_O16a *t4 = EffectTemplate_Create(d4, t3, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->mc = i1;
        d5->m1c = p1;
        d5->m4c.x = 1.0f;
        d5->m4c.z = 1.0f;
        d5->mf8 = 1;
        d5->mf9 = 1;
        d5->mf4 = 7;
        d5->mfa[0] = 4361;
        d5->mfa[1] = 4362;
        d5->mfa[2] = 4363;
        d5->mfa[3] = 4365;
        d5->mfa[4] = 4366;
        d5->mfa[5] = 4367;
        d5->mfa[6] = 4368;
        Set_O16a *t5 = EffectTemplate_Create(d5, t4, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, t4, t3, 0, 0, 0, 0, 0, 0, 0, 0);
        Ent_O16a *e1 = t5->StartEffect();
        t2->StartEffect();
        return e1;
    }
    case 14: {
        float x1;
        int x2;
        if (p5 == 0.0f) {
            x1 = 1.0f;
        } else {
            float f1 = p5 * 0.25f;
            x1 = f1;
        }
        x2 = 5028;
        if (count > 0) {
            switch (count) {
            case 2:
                x2 = 5029;
                break;
            case 3:
                x2 = 5027;
                break;
            case 4:
                x2 = 5030;
                break;
            case 5:
                x2 = 5032;
                break;
            case 6:
                x2 = 5025;
                break;
            }
        } else {
            x2 = (int)p6;
        }
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 1;
        d1->m1c = p1;
        d1->m4c.x = x1;
        d1->m4c.y = x1;
        d1->m4c.z = x1;
        d1->m161 = 1;
        d1->m162 = 255;
        d1->m163 = 255;
        d1->m164 = 255;
        d1->m16c = 800;
        d1->m171 = 1;
        d1->mfa[0] = x2;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t1->StartEffect();
    }
    case 15: {
        float x1;
        int x2;
        int x3;
        if (p5 == 0.0f) {
            x1 = 1.0f;
        } else {
            float f1 = p5 * 0.25f;
            x1 = f1;
        }
        x3 = 5112;
        x2 = 19;
        switch (count) {
        case 2:
            x3 = 4426;
            x2 = 11;
            break;
        case 3:
            x3 = 4258;
            x2 = 11;
            break;
        case 4:
            x3 = 4271;
            x2 = 11;
            break;
        case 5:
            x3 = 4544;
            x2 = 19;
            break;
        case 6:
            x3 = 5456;
            x2 = 15;
            break;
        }
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = x2;
        d1->m1c = p1;
        d1->m4c.x = x1;
        d1->m4c.y = x1;
        d1->m4c.z = x1;
        d1->mfa[0] = x3;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t1->StartEffect();
    }
    case 16: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 50;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 5;
        d1->m1c = p1;
        d1->m180 = 5.0f;
        d1->m184 = 1e+01f;
        d1->m188 = 80;
        d1->m174 = g_991a00;
        d1->m178 = g_99322c;
        d1->m179 = 1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t1->StartEffect();
        break;
    }
    case 19: {
        return Effect_SpawnSpellOnObject(144, 2, s1, -1, -1, -1, -1);
    }
    case 18: {
        return Effect_SpawnSpellOnObject(144, 5, s1, -1, -1, -1, -1);
    }
    case 20: {
        float x1;
        int i1 = g_78dd54;
        x1 = 5e+01f;
        if (s1.ready()) {
            Obj_O16a *ob1 = s1.obj();
            x1 = ob1->GetAppearance()->mc8;
        }
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 1;
        d1->mfa[0] = 4239;
        char i2 = (int)Poof_RandomSignedInt_50F690_2(4) + 1;
        d1->m174 = g_993144;
        if (i2 == 1) {
            d1->m178 = g_9919f0;
        } else if (i2 == 2) {
            d1->m178 = g_9919f8;
        } else {
            d1->m178 = g_9919fc;
        }
        d1->m179 = 1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 2;
        d2->m34 = 0;
        d2->m1c = p1;
        float f1 = (float)(int)(x1 * -0.5f);
        d2->m1c.z = d2->m1c.z - f1;
        d2->m4c.x = 4.0f;
        d2->m4c.z = 4.0f;
        d2->m161 = 1;
        d2->m162 = 255;
        d2->m163 = 255;
        d2->m164 = 255;
        d2->m16c = 1200;
        d2->m171 = 1;
        d2->mfa[0] = 5031;
        d2->m174 = g_991940;
        d2->m178 = g_991950;
        d2->m179 = 1;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = i1;
        d3->m34 = 0;
        d3->m1c = p1;
        d3->m1c.z = d3->m1c.z - f1;
        d3->m8c = 1;
        d3->m90.SetAxisAngle_Copy2(V3_O16a(0.5f, 0.5f, 0.0f), -0.4f);
        d3->m1c.z = d3->m1c.z - -134.0f;
        d3->mf8 = 1;
        d3->mf4 = 2;
        d3->mfa[0] = 4873;
        d3->mfa[1] = 4872;
        d3->m110 = 15;
        d3->m114 = 0;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(&s1);
        d4->mc = i1;
        d4->m34 = 0;
        d4->m1c = p1;
        d4->m1c.z = d4->m1c.z - f1;
        d4->m8c = 1;
        d4->m90.SetAxisAngle_Copy2(V3_O16a(0.5f, 0.5f, 0.0f), 0.4f);
        d4->mf8 = 1;
        d4->mf4 = 2;
        d4->mfa[0] = 4873;
        d4->mfa[1] = 4872;
        d4->m110 = 15;
        d4->m114 = 0;
        Set_O16a *t4 = EffectTemplate_Create(d4, t3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->mc = i1;
        d5->m34 = 0;
        d5->m1c = p1;
        d5->m1c.z = d5->m1c.z + x1;
        d5->m8c = 1;
        d5->m90.SetAxisAngle_Copy2(V3_O16a(0, 0, 1), 0.3f);
        d5->mf8 = 1;
        d5->mf4 = 2;
        d5->mfa[0] = 4873;
        d5->mfa[1] = 4872;
        d5->m110 = 15;
        d5->m114 = 0;
        Set_O16a *t5 = EffectTemplate_Create(d5, t4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d6 = CloneForObject(&s1);
        d6->mc = i1;
        d6->m34 = 0;
        d6->m1c = p1;
        d6->m8c = 1;
        d6->m90.SetAxisAngle_Copy2(V3_O16a(0, 0, 1), 0.8f);
        d6->mf8 = 1;
        d6->mf4 = 2;
        d6->mfa[0] = 4873;
        d6->mfa[1] = 4872;
        d6->m110 = 15;
        d6->m114 = 0;
        Set_O16a *t6 = EffectTemplate_Create(d6, t5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d7 = CloneForObject(&s1);
        d7->mc = i1 - 6;
        d7->m1c = p1;
        d7->m8c = 1;
        Obj_O16a *ob2 = s1.obj();
        d7->m90 = ob2->GetRotation();
        d7->mf8 = 1;
        d7->mf4 = 2;
        d7->mfa[0] = 5258;
        d7->mfa[1] = 5257;
        d7->m110 = 12;
        d7->m114 = 0;
        Set_O16a *t7 = EffectTemplate_Create(d7, t6, 0, t2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t7->StartEffect();
    }
    case 21: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 0;
        o1->m1c = 1.0f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 8;
        o2->m1c = 0.3f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 19;
        o3->m50 = s1;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 8;
        d1->m10 = 3;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 2;
        d1->m48 = p5;
        d1->m44 = p6;
        d1->m78 = 1e+01f;
        d1->m7c = 5.0f;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 1;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 22: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 7;
        o1->m20 = (int)(p5 * 2.0f);
        o1->m24 = -1;
        o1->m1c = 1e+01f;
        o1->m34 = 20;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 19;
        o2->m50 = s1;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 7;
        d1->m10 = 3;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 1;
        d1->m38 = p5;
        d1->m3c = p5;
        d1->m40 = p6;
        d1->m7c = p5 * 0.2f;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 3;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 23: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 0;
        o1->m1c = 1.0f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 8;
        o2->m1c = 0.3f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 19;
        o3->m50 = s1;
        Cur_O16a *c3 = CreateState(o3);
        Op_O16a *o4 = f50be80();
        o4->m4 = g_78dd54;
        o4->m0 = 43;
        Cur_O16a *c4 = CreateState(o4);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 30;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 1;
        d1->m38 = p5;
        d1->m3c = p5;
        d1->m40 = p6;
        d1->m7c = 2.0f;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m144 = 255;
        d1->m3a0.n = 4;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 5;
        d1->m3a0.at[2] = 25;
        d1->m3a0.at[3] = 30;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, c4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 3;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 24: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 40;
        d1->m10 = 5;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 3;
        d1->m44 = 0.0f;
        d1->m48 = p5 * 0.5f;
        d1->m40 = p6;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 25: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->m6c.z = 4.0f;
        d1->mc = (int)(p6 * 0.25f);
        d1->m10 = 5;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 3;
        d1->m44 = 0.0f;
        float f1 = p5 * 0.5f;
        d1->m48 = f1;
        d1->m40 = 0.0f;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->m6c.z = 6.0f;
        d2->mc = (int)(p6 * 0.16666667f);
        d2->m10 = 5;
        d2->m80 = 0;
        d2->m4c = v68;
        d2->m58 = 0.3f;
        d2->m18 = 3;
        d2->m44 = 0.0f;
        d2->m48 = f1;
        d2->m40 = 0.0f;
        d2->mf9 = 1;
        d2->mf4 = n;
        for (i = 0; i <= n; i++) d2->mfa[i] = tab[i];
        d2->m1af = 1;
        d2->m3a0.n = 6;
        d2->m3a0.v[0] = 255;
        d2->m3a0.v[1] = 1;
        d2->m3a0.v[2] = 1;
        d2->m3a0.v[3] = 1;
        d2->m3a0.v[4] = 1;
        d2->m3a0.v[5] = 255;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(0);
        d3->m6c.z = 9.0f;
        d3->mc = (int)(p6 * 0.11111111f);
        d3->m10 = 5;
        d3->m80 = 0;
        d3->m4c = v68;
        d3->m58 = 0.3f;
        d3->m18 = 3;
        d3->m44 = 0.0f;
        d3->m48 = f1;
        d3->m40 = 0.0f;
        d3->mf9 = 1;
        d3->mf4 = n;
        for (i = 0; i <= n; i++) d3->mfa[i] = tab[i];
        d3->m1af = 1;
        d3->m3a0.n = 6;
        d3->m3a0.v[0] = 255;
        d3->m3a0.v[1] = 1;
        d3->m3a0.v[2] = 1;
        d3->m3a0.v[3] = 1;
        d3->m3a0.v[4] = 1;
        d3->m3a0.v[5] = 255;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d4 = CloneForObject(&s1);
        d4->mc = 5;
        d4->mfa[0] = 4239;
        d4->me0 = 0;
        d4->me4 = 1;
        d4->me8 = 2;
        Set_O16a *t4 = EffectTemplate_Create(d4, t3, t2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d5 = CloneForObject(&s1);
        d5->m8 = 1;
        d5->mc = g_78dd54;
        d5->m1c = p1;
        d5->mfa[0] = 4239;
        d5->me4 = 1;
        d5->me8 = 2;
        Set_O16a *t5 = EffectTemplate_Create(d5, 0, t4, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t5->StartEffect();
        break;
    }
    case 26: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 40;
        d1->m10 = 5;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 1;
        d1->m38 = p5;
        d1->m3c = p5;
        d1->m40 = p6;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 27: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 2;
        o1->m20 = (int)p5;
        o1->m24 = (int)(p5 - 1.0f);
        o1->m30 = p6 * 2.0f;
        o1->m1c = 1e+01f;
        o1->m40 = 5e+01f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 19;
        o2->m50 = s1;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 43;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 40;
        d1->m10 = 5;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 3;
        d1->m44 = 0.0f;
        d1->m48 = p5;
        d1->m40 = p6;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 28: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 4;
        o1->m20 = (int)(p5 * 1.05);
        o1->m24 = -1;
        o1->m30 = p6 * 2.0f;
        o1->m1c = 2.0f;
        o1->m40 = 1e+01f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 19;
        o2->m50 = s1;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 43;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 80;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 3;
        d1->m44 = 0.0f;
        d1->m48 = p5;
        d1->m40 = p6;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 31: {
        unsigned char a22;
        char ld0[3];
        int i1 = (int)p8;
        a22 = 0;
        strncpy(ld0, (char *)&g_991658, 3);
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 2;
        o1->m20 = (int)(p5 * 8.05);
        o1->m24 = (int)(p5 - 1.0f);
        o1->m30 = p6 * 2.0f;
        o1->m1c = 1.2e+02f;
        o1->m40 = 5e+01f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 19;
        o2->m50 = s1;
        CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->m4 = i1;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 3;
        d1->m44 = 1.0f;
        d1->m48 = p5;
        d1->m40 = p6;
        d1->mf9 = 1;
        if (_stricmp(ld0, "br") != 0) {
            d1->mc = 5;
            for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        } else {
            a22 = 1;
            d1->mc = g_78dd54;
            d1->mfa[0] = 327;
            d1->mfa[1] = 328;
            d1->mfa[2] = 329;
            d1->mf4 = 3;
        }
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->m4 = i1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->m150 = s1;
        d2->m154 = 1206;
        d2->m158 = g_9919b0;
        if (a22 == 0) {
            d2->mdc = 2;
            d2->mf0 = 1;
        } else {
            d2->me4 = 1;
            d2->me8 = 5;
        }
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 29: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 40;
        d1->m10 = 5;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 2;
        d1->m44 = p5;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m1af = 1;
        d1->m3a0.n = 6;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 1;
        d1->m3a0.v[3] = 1;
        d1->m3a0.v[4] = 1;
        d1->m3a0.v[5] = 255;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = 2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 30: {
        int x1;
        float x2;
        int i1 = (int)p5;
        int i2 = (int)p6;
        if (p7 >= 0.0f) {
            v68.Scale_5B3980(p7);
        }
        if (i2 >= 500) {
            x1 = 35;
            x2 = 7e+01f;
        } else if (i2 >= 300) {
            x1 = 28;
            x2 = 6e+01f;
        } else if (i2 >= 170) {
            x1 = 20;
            x2 = 5e+01f;
        } else if (i2 >= 90) {
            x1 = 16;
            x2 = 4e+01f;
        } else if (i2 >= 40) {
            x1 = 12;
            x2 = 3e+01f;
        } else if (i2 >= 20) {
            x1 = 8;
            x2 = 2e+01f;
        } else if (i2 >= 8) {
            x1 = 5;
            x2 = 2e+01f;
        } else {
            x1 = 2;
            x2 = 1e+01f;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 8;
        o1->m1c = 0.3f;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 0;
        o2->m1c = 2.0f;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 19;
        o3->m50 = s1;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = x1;
        d1->m10 = x1 / 2;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 2;
        d1->m44 = 0.0f;
        d1->m48 = 15.0f;
        d1->m78 = x2;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = 1;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->md8 = i1;
        Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 41: {
        int i1 = (int)(p5 * 2.0f);
        int i2 = (int)p6;
        if (count == 0) {
            c14[0] = (int)p7;
            c14[1] = (int)p8;
            c14[2] = (int)p9;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 48;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = i2;
        d1->m161 = 1;
        d1->m162 = c14[0];
        d1->m163 = c14[1];
        d1->m164 = c14[2];
        d1->m16c = 400;
        d1->m4cc.n = 3;
        d1->m4cc.v[0] = 100;
        d1->m4cc.v[1] = i1;
        d1->m4cc.v[2] = 100;
        d1->m4cc.at[0] = 0;
        d1->m4cc.at[1] = i2 / 2;
        d1->m4cc.at[2] = i2;
        d1->mfa[0] = 4239;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->me4 = 1;
        d2->me8 = i2 + 1;
        d2->mfa[0] = 4239;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 42: {
        int i1 = (int)p5;
        int i2 = (int)p6;
        if (count == 0) {
            c30[0] = (int)p7;
            c30[1] = (int)p8;
            c30[2] = (int)p9;
            c14[0] = (int)p10;
            c14[1] = (int)p11;
            c14[2] = (int)p12;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 47;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = i2;
        d1->m161 = 1;
        d1->m162 = c14[0];
        d1->m163 = c14[1];
        d1->m164 = c14[2];
        d1->m16c = i1;
        d1->m484.n = 3;
        d1->m484.v[0].r = c30[0];
        d1->m484.v[0].g = c30[1];
        d1->m484.v[0].b = c30[2];
        d1->m484.v[1].r = c14[0];
        d1->m484.v[1].g = c14[1];
        d1->m484.v[1].b = c14[2];
        d1->m484.v[2].r = c30[0];
        d1->m484.v[2].g = c30[1];
        d1->m484.v[2].b = c30[2];
        d1->m484.at[0] = 0;
        d1->m484.at[1] = i2 / 2;
        d1->m484.at[2] = i2;
        d1->mfa[0] = 4239;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->me4 = 1;
        d2->me8 = i2 + 1;
        d2->mfa[0] = 4239;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    case 43: {
        int i1 = (int)p5;
        int i2 = (int)(p5 > p6 ? p5 : p6);
        if (count == 0) {
            v80.x = (float)(unsigned char)(int)p7;
            v80.y = (float)(unsigned char)(int)p8;
            v80.z = (float)(unsigned char)(int)p9;
            v74.x = (float)(unsigned char)(int)p10;
            v74.y = (float)(unsigned char)(int)p11;
            v74.z = (float)(unsigned char)(int)p12;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 42;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->mc = i1;
        d1->mfa[0] = 4239;
        d1->mf1 = 1;
        d1->m19 = 0;
        d1->m13e = 1;
        d1->m2fc.n = 3;
        d1->m2fc.v[0].x = v80.x;
        d1->m2fc.v[0].y = v80.y;
        d1->m2fc.v[0].z = v80.z;
        d1->m2fc.v[1].x = v74.x;
        d1->m2fc.v[1].y = v74.y;
        d1->m2fc.v[1].z = v74.z;
        d1->m2fc.v[2].x = v80.x;
        d1->m2fc.v[2].y = v80.y;
        d1->m2fc.v[2].z = v80.z;
        d1->m2fc.at[0] = 0;
        d1->m2fc.at[1] = i1 / 2;
        d1->m2fc.at[2] = i1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = i2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 44: {
        int i1 = (int)p5;
        if (count == 0) {
            v74.x = (float)(unsigned char)(int)p6;
            v74.y = (float)(unsigned char)(int)p7;
            v74.z = (float)(unsigned char)(int)p8;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 42;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->m8 = 1;
        d1->mc = i1;
        d1->m1c = p1;
        d1->mfa[0] = 4239;
        d1->mf1 = 1;
        d1->m19 = 0;
        d1->m13e = 1;
        d1->m2fc.n = 2;
        d1->m2fc.v[0].x = v80.x;
        d1->m2fc.v[0].y = v80.y;
        d1->m2fc.v[0].z = v80.z;
        d1->m2fc.v[1].x = v74.x;
        d1->m2fc.v[1].y = v74.y;
        d1->m2fc.v[1].z = v74.z;
        d1->m2fc.at[0] = 0;
        d1->m2fc.at[1] = i1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t1->StartEffect();
    }
    case 45: {
        int i1 = (int)p5;
        int i2 = (int)(p5 > p6 ? p5 : p6);
        if (count == 0) {
            a22 = (int)p6;
            a23 = (int)p7;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->mc = i1;
        d1->mfa[0] = 4239;
        d1->mf1 = 1;
        d1->m19 = 0;
        d1->m13e = 1;
        d1->m3a0.n = 3;
        d1->m3a0.v[0] = a22;
        d1->m3a0.v[1] = a23;
        d1->m3a0.v[2] = a22;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = i1 / 2;
        d1->m3a0.at[2] = i1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->me4 = 1;
        d2->me8 = i2;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 46: {
        int i1 = (int)p5;
        if (count == 0) {
            a23 = (int)p5;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->m8 = 1;
        d1->mc = i1;
        d1->m1c = p1;
        d1->mfa[0] = 4239;
        d1->mf1 = 1;
        d1->m19 = 0;
        d1->m13e = 1;
        d1->m3a0.n = 2;
        d1->m3a0.v[0] = a22;
        d1->m3a0.v[1] = a23;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = i1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t1->StartEffect();
    }
    case 47: {
        return Effect_SpawnSpellObjectToObject(18, 5, s1, s1, -1, -1, -1, -1);
    }
    case 1001: {
        int x1;
        x1 = g_9919b0;
        if (p5 != -1.0f) {
            x1 = (int)p5;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 30;
        d1->m18 = 1;
        d1->m38 = 1e+01f;
        d1->m3c = 1e+01f;
        d1->m40 = 1e+01f;
        d1->m6c.z = 1.5f;
        d1->m7c = 1.0f;
        d1->m4c.x = 0.7f;
        d1->m4c.y = 0.7f;
        d1->m4c.z = 0.7f;
        d1->m58 = 0.2f;
        d1->mfa[0] = 4494;
        d1->m144 = 1;
        d1->m3a0.n = 2;
        d1->m3a0.v[0] = 1;
        d1->m3a0.v[1] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 30;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->m4 = Poof_NewEffectKey_50B980();
        d2->mc = g_78dd54;
        d2->mfa[0] = 4239;
        d2->mdc = 4;
        d2->mf0 = 1;
        d2->m150 = s1;
        d2->m154 = 1206;
        d2->m158 = x1;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 1002: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 22;
        o1->m50 = s1;
        o1->m54 = g_993158;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 46;
        o2->m1c = 0.9f;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 3;
        d1->m4c.x = 2.0f;
        d1->m4c.y = 2.0f;
        d1->m4c.z = 2.0f;
        d1->mfa[0] = 5031;
        d1->m161 = 1;
        d1->m162 = 206;
        d1->m163 = 203;
        d1->m164 = 222;
        d1->m16c = 800;
        d1->m171 = 1;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = 7;
        d2->m10 = 2;
        d2->m4c.x = 0.5f;
        d2->m4c.y = 2.0f;
        d2->m4c.z = 0.5f;
        d2->m8c = 1;
        d2->ma4.x = 6.0f;
        d2->ma4.y = 6.0f;
        d2->ma4.z = 6.0f;
        d2->ma0 = 6.0f;
        d2->mb4.SetAxisAngle_Copy2(V3_O16a(Poof_RandomSignedInt_50F690_2(1), Poof_RandomSignedInt_50F690_2(1), Poof_RandomSignedInt_50F690_2(1)), 0.28f);
        d2->mf8 = 1;
        d2->mf9 = 1;
        d2->mf4 = 9;
        d2->mfa[0] = 4370;
        d2->mfa[1] = 4371;
        d2->mfa[2] = 4372;
        d2->mfa[3] = 4373;
        d2->mfa[4] = 4374;
        d2->mfa[5] = 4375;
        d2->mfa[6] = 4376;
        d2->mfa[7] = 4377;
        d2->mfa[8] = 4378;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, c1, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->mc = g_78dd54;
        d3->m1c = p1;
        d3->mdc = 2;
        d3->m161 = 1;
        d3->m162 = 206;
        d3->m163 = 203;
        d3->m164 = 222;
        d3->m16c = 800;
        d3->m171 = 1;
        d3->m150 = s1;
        d3->m154 = 1206;
        d3->m158 = g_9919b0;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t2, t1, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t3->StartEffect();
    }
    case 1003: {
        float x1;
        float x2;
        float x3;
        switch (dur) {
        case 3: {
            p1 = p2;
            x1 = 5e+03f;
            x2 = 5e+01f;
            if (s1.ready()) {
                Obj_O16a *ob1 = s1.obj();
                x1 = ob1->GetAppearance()->mcc;
                Obj_O16a *ob2 = s1.obj();
                x2 = ob2->GetAppearance()->mc8;
            }
            Op_O16a *o1 = f50be80();
            o1->m4 = g_78dd54;
            o1->m0 = 8;
            o1->m1c = 0.3f;
            Cur_O16a *c1 = CreateState(o1);
            Op_O16a *o2 = f50be80();
            o2->m4 = g_78dd54;
            o2->m0 = 43;
            Cur_O16a *c2 = CreateState(o2);
            Op_O16a *o3 = f50be80();
            o3->m4 = g_78dd54;
            o3->m0 = 42;
            Cur_O16a *c3 = CreateState(o3);
            Op_O16a *o4 = f50be80();
            o4->m4 = g_78dd54;
            o4->m0 = 47;
            Cur_O16a *c4 = CreateState(o4);
            Def_O16a *d1 = CloneForObject(&s1);
            d1->mc = 10;
            d1->m10 = 4;
            d1->m4c.x = 0.5f;
            d1->m4c.y = 0.5f;
            d1->m4c.z = 0.5f;
            d1->m58 = 0.2f;
            d1->m18 = 2;
            d1->m88 = 180;
            d1->m44 = 5.0f;
            d1->m48 = 5.0f;
            d1->m78 = 1e+02f;
            d1->mfa[0] = 4383;
            Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d2 = CloneForObject(0);
            d2->mc = 3;
            d2->m1c.z = x2 * 0.5f;
            d2->m4c.x = 2.0f;
            d2->m4c.y = 2.0f;
            d2->m4c.z = 2.0f;
            d2->mfa[0] = 5029;
            d2->m161 = 1;
            d2->m162 = 255;
            d2->m163 = 255;
            d2->m164 = 255;
            d2->m16c = 800;
            d2->m171 = 1;
            d2->md8 = 20;
            Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d3 = CloneForObject(0);
            d3->mc = 10;
            d3->m10 = 2;
            d3->m34 = 0;
            d3->m1c = p1;
            d3->m4c.x = 0.5f;
            d3->m4c.y = 0.5f;
            d3->m4c.z = 0.5f;
            d3->m58 = 0.2f;
            d3->m18 = 3;
            d3->m44 = 2e+01f;
            d3->m48 = 25.0f;
            d3->m6c.z = 1e+01f;
            d3->mfa[0] = 4383;
            Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d4 = CloneForObject(0);
            d4->mb1 = 1;
            float f1 = x1 * 0.025f;
            d4->m4c.x = f1;
            d4->m4c.y = f1;
            d4->m4c.z = f1;
            d4->m144 = 255;
            d4->m3a0.n = 4;
            d4->m3a0.v[0] = 255;
            d4->m3a0.v[1] = 1;
            d4->m3a0.v[2] = 1;
            d4->m3a0.v[3] = 255;
            d4->m3a0.at[0] = 0;
            d4->m3a0.at[1] = 10;
            d4->m3a0.at[2] = 10;
            d4->m3a0.at[3] = 20;
            d4->mfa[0] = 3739;
            Set_O16a *t4 = EffectTemplate_Create(d4, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d5 = CloneForObject(0);
            d5->mc = 20;
            d5->m34 = 0;
            d5->m1c = p1;
            float f2 = x1 * 0.03f;
            d5->m4c.x = f2;
            d5->m4c.y = f2;
            d5->m4c.z = f2;
            d5->m6c.z = x2 * 0.044999998f;
            d5->m8c = 1;
            d5->mb4.SetAxisAngle_Copy2(V3_O16a(0, 0, 1), (x2 * 0.007999999f));
            d5->m144 = 255;
            d5->m3a0.n = 4;
            d5->m3a0.v[0] = 255;
            d5->m3a0.v[1] = 1;
            d5->m3a0.v[2] = 1;
            d5->m3a0.v[3] = 255;
            d5->m3a0.at[0] = 0;
            d5->m3a0.at[1] = 10;
            d5->m3a0.at[2] = 10;
            d5->m3a0.at[3] = 20;
            d5->mfa[0] = 3739;
            Set_O16a *t5 = EffectTemplate_Create(d5, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, t4, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d6 = CloneForObject(&s1);
            d6->m8 = 1;
            d6->mc = 20;
            d6->m1c = p1;
            d6->mfa[0] = 4239;
            d6->m161 = 1;
            d6->m162 = 0;
            d6->m163 = 0;
            d6->m164 = 0;
            d6->m16c = 600;
            d6->m484.n = 1;
            d6->m484.v[0].r = 0;
            d6->m484.v[0].g = 0;
            d6->m484.v[0].b = 0;
            d6->m484.v[1].r = 181;
            d6->m484.v[1].g = 255;
            d6->m484.v[1].b = 255;
            d6->m484.at[0] = 0;
            d6->m484.at[1] = 20;
            d6->mf1 = 1;
            d6->m19 = 0;
            d6->m13e = 1;
            d6->m2fc.n = 2;
            d6->m2fc.v[0].x = 1.0f;
            d6->m2fc.v[0].y = 1.0f;
            d6->m2fc.v[0].z = 1.0f;
            d6->m2fc.v[1].x = 1.0f;
            d6->m2fc.v[1].y = 6.0f;
            d6->m2fc.v[1].z = 6.0f;
            d6->m2fc.at[0] = 0;
            d6->m2fc.at[1] = 20;
            d6->m174 = g_991948;
            d6->m178 = g_99322c;
            d6->m179 = 1;
            Set_O16a *t6 = EffectTemplate_Create(d6, t5, t3, t2, 0, 0, 0, 0, c3, c4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d7 = CloneForObject(&s1);
            d7->mc = 40;
            d7->m1c = p1;
            d7->mfa[0] = 4239;
            Set_O16a *t7 = EffectTemplate_Create(d7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Ent_O16a *e1 = t7->StartEffect();
            t6->StartEffect();
            return e1;
        }
        case 5: {
            p1 = p2;
            x3 = 5e+01f;
            if (s1.ready()) {
                s1.obj()->GetAppearance();
                Obj_O16a *ob3 = s1.obj();
                x3 = ob3->GetAppearance()->mc8;
            }
            Op_O16a *o5 = f50be80();
            o5->m4 = g_78dd54;
            o5->m0 = 8;
            o5->m1c = 0.3f;
            Cur_O16a *c5 = CreateState(o5);
            Op_O16a *o6 = f50be80();
            o6->m4 = g_78dd54;
            o6->m0 = 43;
            CreateState(o6);
            Op_O16a *o7 = f50be80();
            o7->m4 = g_78dd54;
            o7->m0 = 42;
            Cur_O16a *c6 = CreateState(o7);
            Def_O16a *d8 = CloneForObject(0);
            d8->mc = 10;
            d8->m10 = 2;
            float f3 = x3 * 0.5f;
            d8->m1c.z = f3;
            d8->m4c.x = 0.5f;
            d8->m4c.y = 0.5f;
            d8->m4c.z = 0.5f;
            d8->m58 = 0.2f;
            d8->m18 = 3;
            d8->m44 = 2e+01f;
            d8->m48 = 25.0f;
            d8->m40 = f3;
            d8->m6c.z = -3.0f;
            d8->mfa[0] = 4383;
            Set_O16a *t8 = EffectTemplate_Create(d8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d9 = CloneForObject(&s1);
            d9->mc = 10;
            d9->m10 = 4;
            d9->m4c.x = 0.8f;
            d9->m4c.y = 0.8f;
            d9->m4c.z = 0.8f;
            d9->m58 = 0.2f;
            d9->m18 = 2;
            d9->m88 = 180;
            d9->m44 = 5.0f;
            d9->m48 = 5.0f;
            d9->m78 = 1e+02f;
            d9->mfa[0] = 4383;
            Set_O16a *t9 = EffectTemplate_Create(d9, 0, 0, 0, 0, 0, 0, 0, c5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d10 = CloneForObject(0);
            d10->mc = 3;
            d10->m1c.z = f3;
            d10->m4c.x = 2.0f;
            d10->m4c.y = 2.0f;
            d10->m4c.z = 2.0f;
            d10->mfa[0] = 5029;
            d10->m161 = 1;
            d10->m162 = 255;
            d10->m163 = 255;
            d10->m164 = 255;
            d10->m16c = 800;
            d10->m171 = 1;
            d10->md8 = 20;
            Set_O16a *t10 = EffectTemplate_Create(d10, t9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d11 = CloneForObject(&s1);
            d11->m8 = 1;
            d11->mc = 30;
            d11->m1c = p1;
            d11->mfa[0] = 4239;
            d11->mf1 = 1;
            d11->m19 = 0;
            d11->m13e = 1;
            d11->m2fc.n = 2;
            d11->m2fc.v[0].x = 1.0f;
            d11->m2fc.v[0].y = 6.0f;
            d11->m2fc.v[0].z = 6.0f;
            d11->m2fc.v[1].x = 1.0f;
            d11->m2fc.v[1].y = 1.0f;
            d11->m2fc.v[1].z = 1.0f;
            d11->m2fc.at[0] = 0;
            d11->m2fc.at[1] = 30;
            d11->me4 = 20;
            d11->me8 = 0;
            Set_O16a *t11 = EffectTemplate_Create(d11, t10, t8, 0, 0, 0, 0, 0, c6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return t11->StartEffect();
        }
        }
    }
    case 1004: {
        int x1;
        int x2;
        int x3;
        int x4;
        int x5;
        int x6;
        V3_O16a lc4;
        x4 = 4309;
        x1 = 5436;
        x3 = 5112;
        x2 = 19;
        switch (count) {
        case 2:
            x4 = 4397;
            x1 = 5434;
            x3 = 4426;
            x2 = 11;
            break;
        case 3:
            x4 = 4252;
            x1 = 4493;
            x3 = 4258;
            x2 = 11;
            break;
        case 4:
            x4 = 4262;
            x1 = 5435;
            x3 = 4271;
            x2 = 11;
            break;
        case 5:
            x4 = 4517;
            x1 = 5317;
            x3 = 4544;
            x2 = 19;
            break;
        case 6:
            x4 = 5457;
            x1 = 5433;
            x3 = 5456;
            x2 = 15;
            break;
        }
        x5 = 5;
        if (p5 != -1.0f) {
            x5 = (int)p5;
        }
        x6 = g_992130;
        if (p6 != -1.0f) {
            x6 = (int)p6;
        }
        if (s1.ready()) {
            Inner_O16a *in1 = s1.obj()->GetAppearance();
            Node_O16a *nd1 = in1->FindElement(x6, 0, 0);
            if (nd1 != 0) {
                in1->UpdateMatrices();
                p1 = nd1->GetWorldPosition();
            }
        }
        if (s2.ready()) {
            Obj_O16a *ob1 = s2.obj();
            p2.z = (ob1->GetAppearance()->mc8 * 0.5f) + p2.z;
        }
        lc4 = p2 - p1;
        float f1 = LEN(lc4);
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 47;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = x2;
        d1->mfa[0] = x3;
        d1->m484.n = 2;
        d1->m484.v[0].r = c14[0];
        d1->m484.v[0].g = c14[1];
        d1->m484.v[0].b = c14[2];
        d1->m484.v[1].r = 0;
        d1->m484.v[1].g = 0;
        d1->m484.v[1].b = 0;
        d1->m484.at[0] = 0;
        d1->m484.at[1] = 7;
        d1->m161 = 1;
        d1->m162 = c14[0];
        d1->m163 = c14[1];
        d1->m164 = c14[2];
        d1->m171 = 1;
        d1->m16c = 1000;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 25;
        d2->m7c = 1.0f;
        d2->mfa[0] = x1;
        d2->m3a0.n = 2;
        d2->m3a0.v[0] = 1;
        d2->m3a0.v[1] = 255;
        d2->m3a0.at[0] = 0;
        d2->m3a0.at[1] = 25;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d3 = CloneForObject(&s1);
        d3->m8 = 1;
        d3->mc = x5;
        d3->m1c = p1;
        float f2 = 6e+01f / f1;
        d3->m6c.x = f2 * lc4.x;
        d3->m6c.y = f2 * lc4.y;
        d3->m6c.z = f2 * lc4.z;
        d3->m13c = 1;
        d3->m17c = 60001;
        d3->mfa[0] = x4;
        d3->mdc = 3;
        d3->mf0 = 1;
        d3->m161 = 1;
        d3->m162 = c14[0];
        d3->m163 = c14[1];
        d3->m164 = c14[2];
        d3->m16c = 800;
        Set_O16a *t3 = EffectTemplate_Create(d3, 0, t2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t3->StartEffect();
    }
    case 1005: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 41;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 8;
        d1->mfa[0] = 4309;
        d1->m3a0.n = 2;
        d1->m3a0.v[0] = 128;
        d1->m3a0.v[1] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 10;
        d1->m258.n = 2;
        d1->m258.v[0].x = 0.25f;
        d1->m258.v[0].y = 0.25f;
        d1->m258.v[0].z = 0.25f;
        d1->m258.v[1].x = 4.0f;
        d1->m258.v[1].y = 4.0f;
        d1->m258.v[1].z = 4.0f;
        d1->m258.at[0] = 0;
        d1->m258.at[1] = 10;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 2;
        d2->m1c = p1;
        d2->m4c.x = 2.0f;
        d2->m4c.y = 2.0f;
        d2->m4c.z = 2.0f;
        d2->mfa[0] = 5028;
        d2->m161 = 1;
        d2->m162 = 100;
        d2->m163 = 255;
        d2->m164 = 0;
        d2->m171 = 1;
        d2->m16c = 1000;
        Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 1006: {
        float x1;
        x1 = 1e+01f;
        if (s1.ready()) {
            Obj_O16a *ob1 = s1.obj();
            x1 = ob1->GetAppearance()->mc8;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 42;
        Cur_O16a *c2 = CreateState(o2);
        Op_O16a *o3 = f50be80();
        o3->m4 = g_78dd54;
        o3->m0 = 47;
        Cur_O16a *c3 = CreateState(o3);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->m8 = 1;
        d1->mc = 150;
        d1->mf1 = 1;
        d1->m19 = 0;
        d1->m13e = 1;
        d1->m161 = 1;
        d1->m162 = 0;
        d1->m163 = 0;
        d1->m164 = 0;
        d1->m16c = 600;
        d1->m484.n = 3;
        d1->m484.v[0].r = 0;
        d1->m484.v[0].g = 0;
        d1->m484.v[0].b = 0;
        d1->m484.v[1].r = 241;
        d1->m484.v[1].g = 166;
        d1->m484.v[1].b = 27;
        d1->m484.v[2].r = 0;
        d1->m484.v[2].g = 0;
        d1->m484.v[2].b = 0;
        d1->m484.at[0] = 0;
        d1->m484.at[1] = 50;
        d1->m484.at[2] = 150;
        d1->m3a0.n = 2;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 0;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 150;
        d1->m2fc.n = 3;
        d1->m2fc.v[0].x = 5.0f;
        d1->m2fc.v[0].y = 1.0f;
        d1->m2fc.v[0].z = 0.0f;
        d1->m2fc.v[1].x = 5.0f;
        d1->m2fc.v[1].y = 1.0f;
        d1->m2fc.v[1].z = 0.0f;
        d1->m2fc.v[2].x = 1.0f;
        d1->m2fc.v[2].y = 1.0f;
        d1->m2fc.v[2].z = 1.0f;
        d1->m2fc.at[0] = 0;
        d1->m2fc.at[1] = 100;
        d1->m2fc.at[2] = 150;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, c1, c3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(0);
        d2->mc = 10;
        d2->m1c = p1;
        d2->m1c.z += x1 / 3.0f;
        d2->m4c.x = 4.0f;
        d2->m4c.y = 4.0f;
        d2->m4c.z = 4.0f;
        d2->mfa[0] = 4258;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Ent_O16a *e1 = t2->StartEffect();
        Effect_SpawnAtPoint(6, 0, p1, 0.0f, 9e+01f, 0.0f, 0.0f, -1.0f, 9e+01f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        return e1;
    }
    case 1007: {
        int x1;
        int x2;
        int x3;
        int x4;
        float x5;
        x1 = 2663;
        switch (count) {
        case 2:
            x1 = 1975;
            break;
        case 3:
            x1 = 105;
            break;
        case 4:
            x1 = 1970;
            break;
        case 5:
            x1 = 3573;
            break;
        }
        x2 = 15;
        if (p5 != -1.0f) {
            x2 = (int)p5;
        }
        x3 = g_9919b8;
        x4 = g_9919b8;
        if (p6 != -1.0f) {
            int i1 = (int)p6;
            x3 = i1;
            x4 = i1;
        }
        x5 = 0.7f;
        if (p7 != -1.0f) {
            x5 = p6;
        }
        if (s1.ready()) {
            Inner_O16a *in1 = s1.obj()->GetAppearance();
            Node_O16a *nd1 = in1->FindElement(x3, 0, 0);
            if (nd1 != 0) {
                in1->UpdateMatrices();
                p1 = nd1->GetWorldPosition();
            }
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 43;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 47;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->m8 = 1;
        d1->mc = x2;
        d1->m1c = p1;
        d1->m4c.x = x5;
        d1->m4c.y = x5;
        d1->m4c.z = x5;
        d1->mfa[0] = 4239;
        d1->m150 = s1;
        d1->m154 = x1;
        d1->m158 = x4;
        d1->m161 = 1;
        d1->m162 = 0;
        d1->m163 = 0;
        d1->m164 = 0;
        d1->m16c = 800;
        d1->m484.n = 3;
        d1->m484.v[0].r = 0;
        d1->m484.v[0].g = 0;
        d1->m484.v[0].b = 0;
        d1->m484.v[1].r = c14[0];
        d1->m484.v[1].g = c14[1];
        d1->m484.v[1].b = c14[2];
        d1->m484.v[2].r = c14[0];
        d1->m484.v[2].g = c14[1];
        d1->m484.v[2].b = c14[2];
        d1->m484.at[0] = 0;
        d1->m484.at[1] = x2 / 2;
        d1->m484.at[2] = x2;
        d1->m144 = 255;
        d1->m3a0.n = 3;
        d1->m3a0.v[0] = 255;
        d1->m3a0.v[1] = 0;
        d1->m3a0.v[2] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = x2 / 2;
        d1->m3a0.at[2] = x2;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t1->StartEffect();
    }
    case 1008: {
        int i1 = (int)p8;
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 19;
        o1->m50 = s1;
        Cur_O16a *c1 = CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 43;
        Cur_O16a *c2 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 15;
        d1->m80 = 0;
        d1->m4c = v68;
        d1->m58 = 0.3f;
        d1->m18 = 1;
        d1->m38 = 15.0f;
        d1->m3c = 15.0f;
        d1->m40 = 15.0f;
        d1->m6c.z = p9;
        d1->mf9 = 1;
        d1->mf4 = n;
        for (i = 0; i < n; i++) d1->mfa[i] = tab[i];
        d1->m3a0.n = 3;
        d1->m3a0.v[0] = 1;
        d1->m3a0.v[1] = 1;
        d1->m3a0.v[2] = 255;
        d1->m3a0.at[0] = 0;
        d1->m3a0.at[1] = 10;
        d1->m3a0.at[2] = 15;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->mdc = i1;
        d2->mf0 = 1;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 1009: {
        float x1;
        int i1 = (int)p6;
        int i2 = (int)p7;
        int i3 = (int)p9;
        if (p10 < 0.0f) {
            x1 = 0.0f;
        } else {
            x1 = p10;
        }
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 7;
        o1->m20 = 50;
        o1->m24 = -1;
        o1->m1c = 5.0f;
        o1->m34 = 20;
        Cur_O16a *c1 = CreateState(o1);
        Def_O16a *d1 = CloneForObject(0);
        d1->mc = 15;
        d1->m10 = 5;
        d1->m4c.x = p8;
        d1->m4c.y = p8;
        d1->m4c.z = p8;
        d1->m58 = 0.3f;
        d1->m18 = 1;
        d1->m38 = 15.0f;
        d1->m3c = 15.0f;
        d1->m40 = 15.0f;
        d1->m7c = 5.0f;
        d1->m80 = 1;
        d1->mfa[0] = i2;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->m8 = 1;
        d2->mc = g_78dd54;
        d2->mfa[0] = 4239;
        d2->m150 = s1;
        d2->m154 = 1206;
        d2->m158 = i1;
        d2->m15c = (int)x1;
        d2->mdc = i3;
        d2->me4 = 1;
        d2->me8 = 25;
        Set_O16a *t2 = EffectTemplate_Create(d2, 0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return t2->StartEffect();
    }
    case 1010: {
        switch (dur) {
        case 2: {
            Def_O16a *d1 = CloneForObject(0);
            d1->m8 = 1;
            d1->m4 = (int)p5;
            d1->mc = 50;
            d1->mfa[0] = 4239;
            d1->m18c = 5;
            d1->m190 = 1876;
            d1->m19e = 0;
            d1->m19f = 7;
            d1->m1a0 = 0;
            d1->m1a1 = 15;
            d1->m1a2 = 1;
            d1->m1a3 = 0;
            d1->m1a4 = 0;
            d1->m19d = 255;
            d1->m1ae = 1;
            d1->m1a8.r = 255;
            d1->m1a8.g = 255;
            d1->m1a8.b = 255;
            d1->m1ab = d1->m1a8;
            d1->m174 = g_9919dc;
            d1->m178 = g_99322c;
            d1->m179 = 1;
            Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d2 = CloneForObject(0);
            d2->mc = 10;
            d2->m1c = p1;
            d2->mfa[0] = 4239;
            Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return t2->StartEffect();
        }
        case 5: {
            Op_O16a *o1 = f50be80();
            o1->m4 = g_78dd54;
            o1->m0 = 53;
            Cur_O16a *c1 = CreateState(o1);
            Op_O16a *o2 = f50be80();
            o2->m4 = g_78dd54;
            o2->m0 = 18;
            Cur_O16a *c2 = CreateState(o2);
            Def_O16a *d3 = CloneForObject(0);
            d3->m8 = 1;
            d3->mc = 2;
            d3->mfa[0] = 4239;
            d3->m18c = 5;
            d3->m190 = 1876;
            d3->m19e = 0;
            d3->m19f = 7;
            d3->m1a0 = 7;
            d3->m1a1 = 1;
            d3->m1a2 = 1;
            d3->m1a3 = 0;
            d3->m1a4 = 0;
            d3->m19d = 255;
            d3->m1ae = 1;
            d3->m1a8.r = 255;
            d3->m1a8.g = 255;
            d3->m1a8.b = 255;
            d3->m1ab = d3->m1a8;
            d3->m174 = g_9919dc;
            d3->m178 = g_991950;
            d3->m179 = 1;
            Set_O16a *t3 = EffectTemplate_Create(d3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d4 = CloneForObject(0);
            d4->m8 = 1;
            d4->mc = 60;
            d4->mfa[0] = 4239;
            d4->m18c = 5;
            d4->m190 = 1876;
            d4->m19e = 0;
            d4->m19f = 7;
            d4->m1a0 = 7;
            d4->m1a1 = 1;
            d4->m1a2 = 1;
            d4->m1a3 = 0;
            d4->m1a4 = 0;
            d4->m19d = 255;
            d4->m1ae = 1;
            d4->m1a8.r = 255;
            d4->m1a8.g = 255;
            d4->m1a8.b = 255;
            d4->m1ab = d4->m1a8;
            d4->m5bc.n = 2;
            d4->m5bc.v[0] = 255;
            d4->m5bc.v[1] = 0;
            d4->m5bc.at[0] = 0;
            d4->m5bc.at[1] = 30;
            Set_O16a *t4 = EffectTemplate_Create(d4, 0, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            Def_O16a *d5 = CloneForObject(&s1);
            d5->m8 = 1;
            d5->mc = g_78dd54;
            d5->m1c = p1;
            d5->mfa[0] = 4239;
            d5->m18c = 4;
            d5->m190 = 7373;
            d5->m19e = 0;
            d5->m19f = 29;
            d5->m1a0 = 0;
            d5->m1a1 = 15;
            d5->m1a2 = 2;
            d5->m1a3 = 0;
            d5->m1a4 = 0;
            d5->m19d = 255;
            d5->m1ae = 1;
            d5->m1a8.r = 60;
            d5->m1a8.g = 170;
            d5->m1a8.b = 255;
            d5->m174 = g_9919dc;
            d5->m178 = g_9919f0;
            d5->m179 = 1;
            d5->m17a = 1;
            Set_O16a *t5 = EffectTemplate_Create(d5, t4, 0, t3, 0, 0, 0, 0, c2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return t5->StartEffect();
        }
        }
    }
    case 6001: {
        Op_O16a *o1 = f50be80();
        o1->m4 = g_78dd54;
        o1->m0 = 52;
        CreateState(o1);
        Op_O16a *o2 = f50be80();
        o2->m4 = g_78dd54;
        o2->m0 = 53;
        Cur_O16a *c1 = CreateState(o2);
        Def_O16a *d1 = CloneForObject(&s1);
        d1->mc = 20;
        d1->mfa[0] = 4239;
        d1->m18c = 4;
        d1->m190 = 7350;
        d1->m19e = 0;
        d1->m19f = 19;
        d1->m1a0 = 0;
        d1->m1a1 = 15;
        d1->m1a2 = 1;
        d1->m1a3 = 0;
        d1->m1a4 = 0;
        d1->m19d = 255;
        d1->m1ae = 1;
        d1->m1a8.r = 60;
        d1->m1a8.g = 170;
        d1->m1a8.b = 255;
        d1->m1ab = d1->m1a8;
        Set_O16a *t1 = EffectTemplate_Create(d1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Def_O16a *d2 = CloneForObject(&s1);
        d2->mc = 60;
        d2->m1c = p1;
        d2->mfa[0] = 4239;
        d2->m18c = 5;
        d2->m190 = 7351;
        d2->m19e = 0;
        d2->m19f = 19;
        d2->m1a0 = 0;
        d2->m1a1 = 15;
        d2->m1a2 = 1;
        d2->m1a3 = 0;
        d2->m1a4 = 0;
        d2->m19d = 255;
        d2->m1ae = 1;
        d2->m1a8.r = 255;
        d2->m1a8.g = 255;
        d2->m1a8.b = 255;
        d2->m1ab = d2->m1a8;
        d2->m5bc.n = 3;
        d2->m5bc.v[0] = 255;
        d2->m5bc.v[1] = 255;
        d2->m5bc.v[2] = 0;
        d2->m5bc.at[0] = 0;
        d2->m5bc.at[1] = 35;
        d2->m5bc.at[2] = 60;
        Set_O16a *t2 = EffectTemplate_Create(d2, t1, 0, 0, 0, 0, 0, 0, c1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        t2->StartEffect();
        break;
    }
    }
    return 0;
}
