#include "ai/ver_ai.h"
#include "ai/AI_Mage_748F08.h"
#include "ai/AI_Mage_4DD0F0.h"

/* AI_Mage: 9 methods byte-matched by a class worker (L3_sonnet); model in include/cls/AI_Mage.h */
/* ---- all ---- */
// 4DD7D0 AI_Mage::ShouldKeepApproaching: Returns 0 for a mage that stands still or can cast now; else the answer of the base.
int AI_Mage::ShouldKeepApproaching_4DD7D0(Ev20 *p) { if (!v1ec() || m_2b8 > 0) return AI_Humanoid::ShouldKeepApproaching(p); return 0; }
// 4DCFC0 AI_Mage::Init: Base set-up, then marks the spell lists as not yet filled and reads whether the mage stands still (object flag 0x4000).
#if U9_VER >= 105
void AI_Mage::Init_4DCFC0() { Init_43CB00(); m_2bc = 1; m_18.touch(); if (((RecObj *)g_Recs[m_18.v].id)->flags & 0x4000) m_2bd = 1; }
#else
void AI_Mage::Init_4DCFC0() { Init_43CB00(); m_2bc = 1; }
#endif
// 4DE0E0 AI_Mage::CanCastSpell: Tests: not casting, target visible, mana left, delay over and an affordable spell known.
char AI_Mage::CanCastSpell() { if (m_220 != 0xb && AI_Humanoid::IsReadyToAttack_4BA740() && ((PInfo *)m_0c)->w3a > 0 && v1ec() && m_2b8 <= 0) return 1; return 0; }
// 4DD440 AI_Mage::OnDeath: Breaks off the spell that is being cast, then the base death.
void AI_Mage::OnDeath_4DD440() { if (m_220 == 0xb && m_2b4) { m_2b4->v14(); m_2b4 = 0; m_2b8 = Random_Range(2000, 4000); m_220 = 0; } OnDeath_4B7D80(); }
// 4DD780 AI_Mage::OnSpellFinished: Leaves the cast state and sets a delay of 2 to 4 seconds before the next spell.
void AI_Mage::OnSpellFinished(int, int) { if (m_220 == 0xb) { m_220 = 0; m_2b8 = Random_Range(2000, 4000); m_2b4 = 0; if (!(((PInfo *)m_0c)->b48 & 0x20)) m_14->s65(); } }
// 4DE090 AI_Mage::IsReadyToAttack: Tells whether a weapon attack is possible now; not while it casts.
char AI_Mage::IsReadyToAttack() { float f = v84(m_104, 1, 1); if (m_220 != 0xb && AI_Humanoid::IsReadyToAttack_4BA740() && f <= m_22c) return 1; return 0; }
// 4DD3D0 AI_Mage::OnHit: Base reaction; a spell that is being cast is broken off and the cast delay starts again.
void AI_Mage::OnHit_4DD3D0(int a, int b, int c, int d, int e HIT6(int)) { if (m_220 == 0xb && m_2b4) { m_2b4->v14(); m_2b4 = 0; m_2b8 = Random_Range(2000, 4000); m_220 = 0; } OnHit(a, b, c, d, e HIT6(0)); }
// 4DD2F0 AI_Mage::FightStep: Turns to the enemy, then casts if it can, else draws its weapon, attacks in range or comes nearer.
void AI_Mage::FightStep() {
    VCalls *v = (VCalls *)this;
    float f = v->c84(m_104, 1, 1);
    if (!v->c74(m_104, 0.0872664675116539f)) v->c70(m_104);
    if (v->c1e8()) { m_224 = 0xb; return; }
    if (!v->c1b4()) { v->c19c(1.0f); return; }
    if (f <= m_22c && v->c1b8()) { m_224 = 3; return; }
#if U9_VER >= 105
    if (!m_2bd && f > m_22c) v->cd4(m_104, 0, 0, 0, 0);
#else
    if (f > m_22c) v->cd4(m_104, 0, 0, 0, 0);
#endif
}
// 4DD800 AI_Mage::ChooseTeleportPoint: Finds a point at 66 to 80 percent of the notice range from the target, turned by 45 to 135 degrees to one side.
V3x AI_Mage::ChooseTeleportPoint() {
    V3x d, a, b;
    NpcRec *nr = g_NpcX->GetAI_4F7260(m_104);
    Ev14 *p = nr->p14;
    a = *(V3x *)p->vd8();
    b = *(V3x *)m_14->vd8();
    d = GetShortestVector(b, a);
    float t = (int)((PInfo *)m_0c)->w54 * ((float)Random_Range(0x42, 0x50) * 0.01f);
    d.nz();
    d.Scale(t);
    int s = Random_Range(0x2d, 0x87);
    int sg = Random_Range(0, 1) ? 1 : -1;
    {
        V3x c = d.RotatedByZ((float)(sg * s) * 0.0174532924f);
        d = c;
    }
    return a.Plus(d);
}
struct Eng_43EF60 { V3x GetShortestVector(const V3x &, const V3x &); };
struct Own_43EF60 { char _p[0xe0]; Eng_43EF60 *e0; };
// 43EF60 AI_Base::GetShortestVector: Returns the vector between two points the short way round the map.
V3x AI_Mage::GetShortestVector(V3x &a, const V3x &b)
{
    return (*(Own_43EF60 **)((char *)this + 8))->e0->GetShortestVector(a, b);
}
// 4DCEA0 AI_Mage::AI_Mage: Constructor: six empty spell lists, no running spell.
AI_Mage::AI_Mage(int a) : AI_Humanoid(a)
{
#ifdef U9_JP          // a fault of all other versions corrected: these twelve fields were never set (UR-202)
    for (int i = 0; i < 6; i++) {
        m_284[i] = 0;
        m_29c[i] = 0;
    }
#endif
    m_2b8 = 0;
    m_2b4 = 0;
#if U9_VER >= 105
    m_2bd = 0;
#endif
}
// 4DCF40 AI_Mage::~AI_Mage: Destructor: frees the six spell lists.
AI_Mage::~AI_Mage()
{
    for (int i = 0; i < 6; i++)
        m_23c[i].DeleteAll();
}
// 4DD000 AI_Mage::InitSpells: Fills the six spell lists by category from the object properties 0x72 and 0x73, one bit for each spell.
void AI_Mage::InitSpells() {
    int a = ((SlotP *)&m_18)->getprop(0x72);
    int b = ((SlotP *)&m_18)->getprop(0x73);
    for (int i = 0; i < 0x2f; i++) {
        bool bit = i < 32 ? (a & (1 << i)) ? true : false : (b & (1 << (i - 32))) ? true : false;
        if (bit) {
            Spell *sp = g_MgrX->t[i - 1];
            SpellRef *r = new SpellRef(sp);
            m_23c[sp->sl].PushBack(r);
        }
    }
    for (int j = 0; j < 6; j++) { m_284[j] = 0; m_29c[j] = 0; }
}

// 4DD0F0 AI_Mage::Update: One frame: fills the spell lists the first time, counts the cast delay down and starts the next attack or spell.
void C_4DD0F0::Update_4DD0F0() {
    if (m_228 > 0) m_228 -= g_tick_4DD0F0;
    if (m_2b8 > 0) m_2b8 -= g_tick_4DD0F0;
    if (!v11c()) return;
    if (m_2bc) { v1d4(); m_2bc = 0; }
    Elem_4DD0F0 *r;
    int old = m_104;
    if (v128(1, 1) == 0) {
        if (m_220 == 7) return;
        if (!v1b4()) { v134(); v0f0(); return; }
        if (!v0a4()) return;
        v1a0(1.0f);
        return;
    }
    if (m_104 != old) PlaySound_43FD30(6);
    for (int i = 0; i < 6; i++) {
        if (m_284[i]) {
            int id = m_284[i]->m8->id;
            if (!g_Mgr_4DD0F0->FindActiveSpell(id, m_18)) m_284[i] = 0;
        }
    }
    int t;
    if (v0a4() && (t = m_224) != 0) {
        switch (t) {
        case 11: {
            v1e0(0, &r);
            if (r) { v1d0(r); return; }
            m_220 = 0; m_224 = 0;
            m_2b8 = Random_Range_4DD0F0(2000, 4000);
            return;
        }
        case 10: v1ac(); return;
        case 3: v004(); return;
        }
    } else {
        if (m_220 == 0) { if (v0a4()) v1d8(); }
    }
}
// 4DD920 AI_Mage::ChooseAttackMode: Sets attack mode 0 when it is asked for a new attack.
void C_4DD0F0::ChooseAttackMode(char a) { if (!a) m_38 = 0; }
// 4DD490 AI_Mage::CastSpell: Casts the chosen spell at the target, at a marker on the ground or at a teleport point; state 11.
void C_4DD0F0::CastSpell(Elem_4DD0F0 *p) {
    ES_4DD0F0 cur(0);
    if (p) {
        m_29c[p->m8->idx] = m_284[p->m8->idx];
        m_284[p->m8->idx] = p;
        int h = m_104;
        m_2b4 = 0;
        {
        int fl = p->m8->flags;
        NpcRec_4DD0F0 *nr = g_Npc_4DD0F0->GetAI_4F7260(h);
        if (fl & 0x10) {
            m_2b4 = g_Mgr_4DD0F0->Call(m_18, p->m8->id, nr->m18, 0, -1, 0x10);
        } else if (fl & 4) {
            Vec3_4DD0F0 loc;
            if (p->m8->idx == 3) {
                loc.Assign(v1e4());
                if (!m_14->ve8(&loc.x, m_14->vcc(), 1)) goto done;
                int rn = Random_Range_4DD0F0(15, 25);
                { P3_4DD0F0 q(&loc.x);
                cur = Object_CreateAt(0x6f6, q, 0x400); }
                m_2b4 = g_Mgr_4DD0F0->Call(m_18, p->m8->id, cur, rn, -1, 0x10);
            } else {
                loc.Assign(*nr->p14->vd8());
                { P3_4DD0F0 q(&loc.x);
                cur = Object_CreateAt(0x6f6, q, 0x400); }
                m_2b4 = g_Mgr_4DD0F0->Call(m_18, p->m8->id, cur, 0, -1, 0x10);
            }
        } else if (fl & 2) {
            m_2b4 = g_Mgr_4DD0F0->Call(m_18, p->m8->id, ES_4DD0F0(), 0, -1, 0x10);
        }
        }
    done:
        if (m_2b4) {
            m_220 = 0xb; m_224 = 0;
            m_14->v100();
            m_14->v138(0);
        }
    }
}
