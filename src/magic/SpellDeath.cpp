#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3;
#endif
#include "magic/SpellDeath.h"
#include "sound/SoundEnvironmentFile.h"

/* SpellDeath: fun_0063da70, fun_0063dd20, fun_0063de60 (Z27r_sonnet) */
#if U9_VER < 119   // symbol-number padding
typedef int zv118_0;
#endif
#if U9_VER < 118
typedef int zv107_0; typedef int zv107_1; typedef int zv107_2; typedef int zv107_3;
#endif
// 63DA70 SpellDeath::SpellDeath: Constructor: creates the Death spell.
SpellDeath::SpellDeath(ElemSlot a, ElemSlot b, int x, int y, int z)
    : SpellX(0x19, a, b, x, y, z)
{
    if (m_f0.v == m_f4.v) {
        Finish();
    } else {
        m_18 = 0x83;
        SetName(str_SpellDeath);
        m_110 = 2500.0f;
        m_114 = 4000.0f;
        m_118 = 10000.0f;
        m_f4.touch();
        m_11c = g_Recs[m_f4.v].id->GetScale()->m8;
        m_f4.touch();
        unsigned short u = g_Recs[m_f4.v].id->GetNpcRecord()->w34;
        int w = u;
        if (m_120 > 100)
            m_120 = 100;
        else
            m_120 = w;
        m_f4.touch();
        float p = CombatMult_GetKindValue_449FF0(g_Recs[m_f4.v].id->GetNpcRecord()->m44, 0x100) * m_120;
        char c;
        if (p < (float)w)
            c = 0;
        else
            c = 1;
        m_124 = c;
        m_f0.touch();
        unsigned short u2 = g_Recs[m_f0.v].id->GetNpcRecord()->w36;
        int w2 = u2;
        m_122 = (int)((float)w2 * 0.75f);
    }
}
// 63DD20 SpellDeath::Save: Slot 008: writes the state of the process to the save game; returns 1.
int SpellDeath::vf008(int *s)
{
    int ver;
    int *t = s;
    SpellX::vf008(t);
    ver = 1;
    g_saver->Write(&ver, 4, 1, (int)t);
    g_saver->Write(&m_122, 2, 1, (int)t);
    g_saver->Write(&m_124, 1, 1, (int)t);
    g_saver->Write(&m_114, 4, 1, (int)t);
    g_saver->Write(&m_11c, 4, 1, (int)t);
    g_saver->Write(&m_118, 4, 1, (int)t);
    g_saver->Write(&m_110, 4, 1, (int)t);
    g_saver->Write(&m_120, 2, 1, (int)t);
    s = 0;
    g_saver->Write(&s, 4, 1, (int)t);
    g_saver->Write(&s, 4, 1, (int)t);
    g_saver->Write(&s, 4, 1, (int)t);
    g_saver->Write(&s, 4, 1, (int)t);
    return 1;
}
// 63DE60 SpellDeath::Load: Slot 00C: reads what Save wrote; returns 0 if the version number is wrong.
int SpellDeath::Load(int *s)
{
    int ver;
    int *t = s;
    SpellX::Load(t);
    g_saver->Read(&ver, 4, 1, (int)t);
    if (ver != 1)
        return 0;
    g_saver->Read(&m_122, 2, 1, (int)t);
    g_saver->Read(&m_124, 1, 1, (int)t);
    g_saver->Read(&m_114, 4, 1, (int)t);
    g_saver->Read(&m_11c, 4, 1, (int)t);
    g_saver->Read(&m_118, 4, 1, (int)t);
    g_saver->Read(&m_110, 4, 1, (int)t);
    g_saver->Read(&m_120, 2, 1, (int)t);
    g_saver->Read(&s, 4, 1, (int)t);
    g_saver->Read(&s, 4, 1, (int)t);
    g_saver->Read(&s, 4, 1, (int)t);
    g_saver->Read(&s, 4, 1, (int)t);
    return 1;
}
// 63E130 SpellDeath::Run: Hurts or kills the target between 2.5 and 4 s, shrinks it if it will die, and hurts the caster too.
void SpellDeath::Run()
{
    switch (m_e4) {
    case 1:
        m_ec += g_tick_SD;
        switch (m_e8) {
        case 3:
            if ((float)m_ec > m_118) {
                if (m_f8.v == 0 || g_Recs[m_f8.v].id == 0) {
                    NotifyCaster_5F2710();
                    Finish();
                }
            }
            break;
        case 2: {
            float f = (float)m_ec;
            if (f > m_110) {
                if (f < m_114) {
                    if (m_f4.v != 0 && g_Recs[m_f4.v].id != 0) {
float D = m_114, N = f - m_110;
f = D - m_110;
float rr = N / f;
float k = (float)g_tick_SD / f;
                        if (m_124) {
                            float s = (1.0f - rr) * m_11c;
                            m_f4.touch();
                            HRec_SD *t = g_Recs[m_f4.v].id;
                            t->SetScale(V3_SD(s, s, s), 1);
                            m_f4.SyncModelAndBody();
                        }
                        m_f0.touch();
                        unsigned short u = g_Recs[m_f0.v].id->w0a;
                        m_f4.touch();
                        HRec_SD *pv = g_Recs[m_f4.v].id;
                        m_f4.touch();
                        HRec_SD *tg = g_Recs[m_f4.v].id;
                        tg->GetNpcRecord()->dmg((int)(m_120 * k), &pv->GetPosition(), 0, 0x100, u);
                        m_f0.touch();
                        unsigned short u2 = g_Recs[m_f0.v].id->w0a;
                        m_f4.touch();
                        HRec_SD *pv2 = g_Recs[m_f4.v].id;
                        m_f0.touch();
                        HRec_SD *tg2 = g_Recs[m_f0.v].id;
                        tg2->GetNpcRecord()->dmg((int)(m_122 * k), &pv2->GetPosition(), 0, 0x100, u2);
                    }
                } else if (m_f4.live()) {
                    if (m_124 && m_f4.live()) {
                        m_f0.touch();
                        unsigned short u = g_Recs[m_f0.v].id->w0a;
                        m_f4.touch();
                        HRec_SD *pv = g_Recs[m_f4.v].id;
                        m_f4.touch();
                        unsigned short hp = g_Recs[m_f4.v].id->GetNpcRecord()->w34;
                        m_f4.touch();
                        HRec_SD *tg = g_Recs[m_f4.v].id;
                        tg->GetNpcRecord()->dmg(hp + 0xff, &pv->GetPosition(), 0, 0x100, u);
                    }
                    m_f4.touch();
                    { int r = g_Npc->GetAI(g_Recs[m_f4.v].id->w0a);
                g_Npc->FreezeNpc(r, 0, 0); }
                    m_e8 = 3;
                }
            }
            break;
        }
        }
        break;
    case 0:
        switch (m_e8) {
        case 2:
            m_f4.touch();
            if (g_Recs[m_f4.v].id->w0a < 0x200) {
                m_f4.touch();
                { int r = g_Npc->GetAI(g_Recs[m_f4.v].id->w0a);
                g_Npc->FreezeNpc(r, 1, 0); }
            }
            PlayCastAnimation_5F3250();
            {
            HRec_SD *o = Effect_SpawnSpellObjectToObject(m_dc, m_e8, m_f0, m_f4, -1, -1, -1, -1);
            if (o == 0) {
                Finish();
                return;
            }
            m_f8.Release(m_f8.v);
            int t = o->m6c;
            m_f8.v = t;
            m_f8.AddReference(t);
            m_e8 = 3;
            }
            break;
        case 3:
            if (m_f8.v == 0 || g_Recs[m_f8.v].id == 0) {
                HRec_SD *o = Effect_SpawnSpellObjectToObject(m_dc, m_e8, m_f0, m_f4, -1, -1, -1, -1);
                if (o == 0) {
                    Finish();
                    return;
                }
                m_f8.Release(m_f8.v);
                int t = o->m6c;
                m_f8.v = t;
                m_f8.AddReference(t);
                m_ec = 0;
                m_e4 = 1;
                m_e8 = 2;
            }
            break;
        }
        break;
    }
}

#ifndef AREA_63DFA0_H
#define AREA_63DFA0_H
struct Slot_63DFA0 {
    int v;
    void Release(int);
    void AssertValid();
    Slot_63DFA0(const Slot_63DFA0 &);
    ~Slot_63DFA0() { Release(v); v = 0; }
};
struct HNpc_63DFA0 { char _0[0x38]; unsigned short w38; char _3a[0xe]; unsigned flags48; };
struct HRec_63DFA0 { char _0[0xa]; unsigned short w0a; HNpc_63DFA0 *GetNpcRecord(); };
struct Rec12_63DFA0 { int a, b; HRec_63DFA0 *id; };
extern Rec12_63DFA0 *g_Recs_63DFA0;
struct Mgr_63DFA0 { int GetAI(int); };
extern Mgr_63DFA0 *g_Mgr_63DFA0;
struct Rec16_63DFA0 { int a; short w4; short w6; int c, d; };
extern Rec16_63DFA0 *g_Recs16_63DFA0;
char __stdcall CanCastOn(Slot_63DFA0);
#endif

int zpad(int a){return a+1;}
// 63DFA0 SpellDeath::CanCastOn: Tells if the Death spell may be cast on this target: a creature that can be killed.
char __stdcall CanCastOn(Slot_63DFA0 s)
{
    s.AssertValid();
    if (g_Recs_63DFA0[s.v].id->GetNpcRecord()->flags48 & 1) return 0;
    s.AssertValid();
    if (!g_Mgr_63DFA0->GetAI(g_Recs_63DFA0[s.v].id->w0a)) return 0;
    s.AssertValid();
    if (g_Recs_63DFA0[s.v].id->GetNpcRecord()->w38 >= 100) return 0;
    s.AssertValid();
    if (g_Recs16_63DFA0[g_Recs_63DFA0[s.v].id->w0a].w4 == 0x82) return 0;
    return 1;
}
