#ifdef U9_JP   // symbol-number padding
typedef int zjp0;
#endif
#include "usecode/Usecode_628500.h"
#include "usecode/DrinkPotionProcess_62C4A0.h"
#include "usecode/DrinkPotionProcess_62CF70.h"

/* D4b: unused functions 62BEE0-62FDD0 */
// 62BEE0 not named: Only makes and releases an empty object reference; purpose unknown.
void __stdcall f62bee0_D4b() { Slot_D4b s; }
// 62BF20 not named: Returns its own address; purpose unknown.
Own_D4b *Own_D4b::f62bf20() { return this; }
// 62C5D0 DrinkPotionProcess::ResetStage: Sets the stage of the potion process back to 0; unused.
void Potion_D4b::ResetStage() { md8 = 0; }
// 62C5E0 DrinkPotionProcess::OnDrinkAnimEnd: Moves the process to its next stage when the drink animation has ended.
void Potion_D4b::OnDrinkAnimEnd(int, int) { md8 = 2; }
// 62C920 DrinkPotionProcess::PlayDrinkAnimation: Plays one of the four drink animations; never reached because the switch for it is always 0.
void Potion_D4b::PlayDrinkAnimation()
{
    int ev;
    switch (Random_Below_5DDDC0_10_5DDDC0_11_5DDDC0_12_5DDDC0_13_5DDDC0_14_5DDDC0_15_5DDDC0_16_5DDDC0_17_5DDDC0_18_5DDDC0_19_5DDDC0_20_5DDDC0_21_5DDDC0_22_5DDDC0_23_5DDDC0_24_5DDDC0_25_5DDDC0_26_5DDDC0_27_5DDDC0_28_5DDDC0_29_5DDDC0_30_5DDDC0_31_5DDDC0_32_5DDDC0_33_5DDDC0_34_5DDDC0_35_5DDDC0_36_5DDDC0_37_5DDDC0_38_5DDDC0_39_5DDDC0_40(4)) {
    case 0: ev = 0x1aa; break;
    case 1: ev = 0x1ab; break;
    case 2: ev = 0x1ac; break;
    case 3: ev = 0x1ad; break;
    }
    Req_D4b q;
    q.mc = 1;
    q.id = ev;
    int h = GetId_5DDC90_5(this);
    q.m28 = 0x1f;
    q.m2c = h;
    mdc.obj()->GetAppearance()->m28->TransitionToAnimation(&q);
}
// 62C9D0 DrinkPotionProcess::GetEmptyContainerType: Returns the type of the empty container: 0x1645 for serpent venom, else the empty flask 0x31E.
int Potion_D4b::GetEmptyContainerType()
{
    switch (me0.obj()->w0a) {
    case 0x341: case 0x342: case 0x343: case 0x344: case 0x345: case 0x346: case 0x347: case 0x348:
        return 0x31e;
    case 0x1644:
        return 0x1645;
    default:
        return 0x31e;
    }
}
// 62CA20 DrinkPotionProcess::ApplyEffect: Calls the effect that belongs to the kind of potion.
void Potion_D4b::ApplyEffect()
{
    switch (me8) {
    case 0: CastInvisibility(); break;
    case 1: CastManaBreath(); break;
    case 2: {
        NpcEnt_D4b *e = g_Npcs_D4b->GetAI(mdc.obj()->w0a);
        g_Npcs_D4b->ApplyPoison(e, 10);
        break;
    }
    case 3: {
        unsigned short c = mdc.obj()->GetNpcRecord_4BF6A0()->w3e;
        mdc.obj()->GetNpcRecord_4BF6A0()->st3a.set(c);
        break;
    }
    case 4: MakeInvulnerable(); break;
    case 5: CastCure(); break;
    case 6: CastLightHeal(); break;
    case 7: CastInfernalArmor(); break;
    case 8: RestoreEverything(); break;
    case 9: StartSerpentVenom(); break;
    }
}
// 62CC80 DrinkPotionProcess::PoisonDrinker: Green potion: poisons the drinker with strength 10.
void Potion_D4b::PoisonDrinker()
{
    NpcEnt_D4b *e = g_Npcs_D4b->GetAI(mdc.obj()->w0a);
    g_Npcs_D4b->ApplyPoison(e, 10);
}
// 62CCC0 DrinkPotionProcess::RestoreMana: Orange potion: fills the mana up to the base maximum.
void Potion_D4b::RestoreMana()
{
    unsigned short c = mdc.obj()->GetNpcRecord_4BF6A0()->w3e;
    mdc.obj()->GetNpcRecord_4BF6A0()->st3a.set(c);
}
// 62E080 Shrine_FindObjectOfType: Finds a visible object of a type within 1280 units of a shrine; unused, the constructor has its own copy.
Obj_D4b *Map_D4b::Shrine_FindObjectOfType(int type, const P3_D4b &p)
{
    Obj_D4b *list[256];
    Iter_D4b it;
    int n = ObjectArray_RemoveDeleted(list, it.findT(list, 0xff, this, p, 0x500, type, 1));
    for (int i = 0; i < n; i++) {
        if (!(list[i]->b14 & 2)) {
            list[i] = list[--n];
            i--;
        }
    }
    return list[0];
}
// 62FAD0 ShrineCleansing::PlayNpcAnimation: Plays an animation of the Avatar for the scene and has the end reported with the next stage.
void Shrine_D4b::PlayNpcAnimation(int id, int key, float speed, int npc, int next)
{
    Anim_D4b *a = g_NpcTable_D4b[npc].GetObject_4F1D90()->GetAnimCon();
    if (a) {
        Req_D4b r;
        r.id = id;
        r.m28 = 0x13;
        r.m2c = (int)this;
        r.m30 = key;
        r.m10 = speed;
        r.mc = 1;
        m12c = -1;
        if (a->TransitionToAnimation(&r)) {
            m12c = id;
            if (next != -1) a->SetIdleAnimation(next);
        }
    }
}
// 62FD70 ShrineCleansing::AddLightningArc: Adds one lightning arc with start, end and time, at most 99; only used by the unused ring.
void Shrine_D4b::AddLightningArc(int a, int b, int c)
{
    if (m604 + 1 < 100) {
        m154[m604].from = a;
        m154[m604].to = b;
        m154[m604].t = c;
        m604++;
    }
}
// 62FDD0 ShrineCleansing::AddLightningRing: Adds a ring of lightning arcs around a place; unused.
void Shrine_D4b::AddLightningRing(int i, int t)
{
    add(-1, i, t);
    int a = i, b = i;
    for (int k = 0; k < 4; k++) {
        int l = a - 1;
        t += 200;
        if (l < 0) l = 7;
        int r = b + 1;
        if (r > 7) r = 0;
        add(a, l, t);
        add(b, r, t);
        a = l;
        b = r;
    }
}

// DrinkPotionProcess: ctor 62C4A0, vf004 62C5F0, RestoreEverything
// 62C4A0 DrinkPotionProcess::DrinkPotionProcess: Constructor: starts the drinking of a potion; the kind of potion selects the effect.
DrinkPotionProcess::DrinkPotionProcess(Slot_DPP potion, Slot_DPP drinker, int kind)
{
    SetName(s_DrinkPotion_DPP);
    SetRunMask(-1);
    m18 = 0;
    m_e0.set(potion);
    m_dc.set(drinker);
    m_e8 = kind;
    m_e4 = 1;
    if (m_dc.obj()->w0a != 0 || g_Npc_DPP->IsAvatarWeaponDrawn())
        m_e4 = 0;
    m_e4 = 0;
    m_d8 = 0;
}
static inline unsigned short emptied(int t)
{
    switch (t) {
    case 0x341: case 0x342: case 0x343: case 0x344: case 0x345: case 0x346: case 0x347: case 0x348:
        return 0x31e;
    case 0x1644:
        return 0x1645;
    default:
        return 0x31e;
    }
}
// 62C5F0 DrinkPotionProcess::Run: Turns the potion into its empty container, applies the effect and ends.
void DrinkPotionProcess::Run()
{
    int ev;
    switch (m_d8) {
    case 2: {
        unsigned short t = emptied(m_e0.obj()->w0a);
        if (t)
            m_e0.SetType(t);
        else
            m_e0.Destroy();
        if (m_e0.obj()->fl14 & 0x200)
            g_Mgr_DPP->GetRoot()->RefreshContainerGumps();
        m_e0.obj()->PlaySoundByName(s_Reserved2_DPP, s_Avatar_DPP, 0);
        switch (m_e8) {
        case 0: CastInvisibility(); break;
        case 1: CastManaBreath(); break;
        case 2: {
            Ent_DPP *e = g_Npc_DPP->GetAI(m_dc.obj()->w0a);
            g_Npc_DPP->poison(e, 10);
            break;
        }
        case 3: {
            unsigned short c = m_dc.obj()->GetNpcRecord()->w3e;
            m_dc.obj()->GetNpcRecord()->st3a.set(c);
            break;
        }
        case 4: MakeInvulnerable(); break;
        case 5: CastCure(); break;
        case 6: CastLightHeal(); break;
        case 7: CastInfernalArmor(); break;
        case 8: RestoreEverything(); break;
        case 9: StartSerpentVenom(); break;
        }
        vf02C();
        break;
    }
    case 0:
        if (m_e4) {
            switch (Random_Below_5DDDC0_10_5DDDC0_11_5DDDC0_12_5DDDC0_13_5DDDC0_14_5DDDC0_15_5DDDC0_16_5DDDC0_17_5DDDC0_18_5DDDC0_19_5DDDC0_20_5DDDC0_21_5DDDC0_22_5DDDC0_23_5DDDC0_24_5DDDC0_25_5DDDC0_26_5DDDC0_27_5DDDC0_28_5DDDC0_29_5DDDC0_30_5DDDC0_31_5DDDC0_32_5DDDC0_33_5DDDC0_34_5DDDC0_35_5DDDC0_36_5DDDC0_37_5DDDC0_38_5DDDC0_39_5DDDC0_40_5DDDC0_41(4)) {
            case 0: ev = 0x1aa; break;
            case 1: ev = 0x1ab; break;
            case 2: ev = 0x1ac; break;
            case 3: ev = 0x1ad; break;
            }
            Req_DPP q;
            q.b0c = 1;
            q.id = ev;
            int h = GetId(this);
            q.m28 = 0x1f;
            q.m2c = h;
            m_dc.obj()->hold()->m28->TransitionToAnimation(&q);
            m_d8 = 1;
        } else
            m_d8 = 2;
        break;
    }
}
#if U9_VER < 119   // symbol-number padding
typedef int zv118_0;
#endif
// 62CF70 DrinkPotionProcess::RestoreEverything: Serpentwyne: fills health and mana and ends poison and charm.
void DrinkPotionProcess::RestoreEverything()
{
#if U9_VER >= 107
    unsigned short a, b;
#else       // the order decides the order of two instructions
    unsigned short b, a;
#endif
    Effect_SpawnSpellOnObject(0xc, 2, m_dc, -1, -1, -1, -1);
    a = m_dc.obj()->GetNpcRecord()->w34;
    b = m_dc.obj()->GetNpcRecord()->w36;
    m_dc.obj()->GetNpcRecord()->AddHP(b - a);
    unsigned short c = m_dc.obj()->GetNpcRecord()->st3a.max;
    m_dc.obj()->GetNpcRecord()->st3a.set(c);
    Obj_DPP *r = m_dc.obj();
    Ent_DPP *h = g_Npc_DPP->GetAI(r->w0a);
    if (h) {
        g_Npc_DPP->CurePoison(h);
        g_Npc_DPP->EndCharm(g_Recs_DPP[m_dc.v].id);
    }
}

/* Family of 0x62CB40 (146 B): 5 members byte-matched from one template
 * (famgen.py; template 62CB40.cpp). Shared declarations first. */
#define FAMIMM(off, v, s, w) (v)
struct ElemSlot {
    int v;
    ElemSlot() { v = 0; }
    ElemSlot(const ElemSlot &);
    void Release(int);
    ~ElemSlot() { Release(v); v = 0; }
};
struct Mgr { void Call(ElemSlot b, int k, ElemSlot a, int one, int m1, int z); };
Mgr *g_MgrX;
void Mgr::Call(ElemSlot, int, ElemSlot, int, int, int) {}

struct M62CB40 {
    char pad[0xdc];
    ElemSlot s;
    void FUN_0062cb40();
};
// 62CB40 DrinkPotionProcess::CastInvisibility: Black potion: casts Invisibility on the drinker.
void M62CB40::FUN_0062cb40()
{
    ElemSlot tmp;
    g_MgrX->Call(s, 0x1a, tmp, 1, -1, 0);
}

struct M62CBE0 {
    char pad[0xdc];
    ElemSlot s;
    void FUN_0062cb40();
};
// 62CBE0 DrinkPotionProcess::CastManaBreath: Blue potion: casts Mana Breath on the drinker.
void M62CBE0::FUN_0062cb40()
{
    ElemSlot tmp;
    g_MgrX->Call(s, 0x1c, tmp, 1, -1, 0);
}

struct M62CD90 {
    char pad[0xdc];
    ElemSlot s;
    void FUN_0062cb40();
};
// 62CD90 DrinkPotionProcess::CastCure: Red potion: casts Cure on the drinker.
void M62CD90::FUN_0062cb40()
{
    ElemSlot tmp;
    g_MgrX->Call(s, 0xc, tmp, 1, -1, 0);
}

struct M62CE30 {
    char pad[0xdc];
    ElemSlot s;
    void FUN_0062cb40();
};
// 62CE30 DrinkPotionProcess::CastLightHeal: Yellow potion: casts Light Heal on the drinker.
void M62CE30::FUN_0062cb40()
{
    ElemSlot tmp;
    g_MgrX->Call(s, 0x8, tmp, 1, -1, 0);
}

struct M62CED0 {
    char pad[0xdc];
    ElemSlot s;
    void FUN_0062cb40();
};
// 62CED0 DrinkPotionProcess::CastInfernalArmor: White potion: casts Infernal Armor on the drinker.
void M62CED0::FUN_0062cb40()
{
    ElemSlot tmp;
    g_MgrX->Call(s, 0xb, tmp, 1, -1, 0);
}

void *operator new(unsigned int);
// 62D0B0 DrinkPotionProcess::StartSerpentVenom: Serpent venom: starts the venom effect, or makes a running one longer.
void C_62D0B0::StartSerpentVenom()
{
    Fx_62D0B0 *f = Process_FindFirstByObject(g_Recs_62CF70[sv].id, -1);
    while (f) {
        if (f->get18() == 0xd2) {
            f->Extend();
            return;
        }
        f = Process_FindNextByObject(g_Recs_62CF70[sv].id, -1);
    }
    new Obj_62D0B0(ElemInl_62D0B0(sv));
}
