#include "magic/SpellManager_5EB4F0.h"
#include "magic/SpellManager_5EFFB0.h"
#include "magic/SpellManager_5F0410.h"
#include "magic/SpellManager_7547A8.h"

void zpad_5ECA90(){}
// Clears the list, then loads a count and that many ids and appends a new node for each.
struct Stream_io {
    void Write(void *p, int size, int n, int f);   // 0x522160
    void Read(void *p, int size, int n, int f);   // 0x5221B0
};
extern Stream_io *g_AD126C;
struct Node_5ECA90 {
    Node_5ECA90();   // 0x5E5080
    virtual ~Node_5ECA90() {}
    char _8[8];
};
struct Item_5ECA90 : Node_5ECA90 {
    int m_c;
    int m_10;
    Item_5ECA90(int a) { m_c = a; m_10 = -1; }
    virtual ~Item_5ECA90();
};
struct List_5ECA90 {
    Node_5ECA90 *First();   // 0x5E4270
    virtual int v0() = 0;
    virtual int v1() = 0;
    virtual void add(Node_5ECA90 *n) = 0;
    virtual int v3() = 0;
    virtual int v4() = 0;
    virtual void remove(Node_5ECA90 *n) = 0;
};
struct Io_5ECA90 {
    char _0[0xc0];
    char m_c0[4];
    List_5ECA90 *L() { return (List_5ECA90 *)m_c0; }
    int Load(int f);
};
// 5ECA90 SpellManager::Load: Clears the list and reads the process ids of the running spells from the save game; returns 0 for a version other than 0.
int Io_5ECA90::Load(int f)
{
    while (L()->First())
        L()->remove(L()->First());
    int v;
    int n;
    g_AD126C->Read(&v, 4, 1, f);
    if (v) return 0;
    g_AD126C->Read(&n, 4, 1, f);
    int *a = new int[n];
    g_AD126C->Read(a, 4, n, f);
    int *q = a;
    for (int i = 0; i < n; i++, q++)
        L()->add(new Item_5ECA90(*q));
    delete a;
    return 1;
}

extern "C" { unsigned strlen(const char *); char *strcpy(char *, const char *); }
#pragma intrinsic(strlen, strcpy)
void *operator new(unsigned);
void operator delete(void *);
struct Text_5ECC60 {
    char *GetText();                 // 0x615D00
    ~Text_5ECC60();              // 0x615C00
};
Text_5ECC60 *__fastcall MiscText_Get(int, char *);
struct Entry_5ECC60 {
    int id, a2, a3, a4;
    char c5, c6;
    int a7;
    char c8, c9, c10;
    char *name, *desc;
    Entry_5ECC60(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, char *n, char *d)
    {
        id = p1; a2 = p2; a3 = p3; a4 = p4; c5 = p5; c6 = p6; a7 = p7; c8 = p8; c9 = p9; c10 = p10; name = n; desc = d;
    }
};
struct SpellTable_5ECC60 {
    Entry_5ECC60 *tab[47];
    int n;
    void DefineSpell(int, int, int, int, int, int, int, int, int, int, char *, char *);
};
#ifdef U9_JP
inline char *dup_5ECC60(const char *s) { char *r; int l = strlen(s); r = new char[l + 1]; strcpy(r, s); r[l] = 0; return r; }
#else
inline char *dup_5ECC60(const char *s) { int l = strlen(s); char *r = new char[l + 1]; strcpy(r, s); r[l] = 0; return r; }
#endif
#define LOAD_5ECC60(k, s) { Text_5ECC60 *t = MiscText_Get(k, s); desc = new char[strlen(t->GetText()) + 1]; strcpy(desc, t->GetText()); delete t; }
// 5ECC60 SpellManager::DefineSpell: Appends one entry to the spell table; takes the display name from misctext.flx (number + 0x65, rituals number + 0x71) and copies the mantra.
void SpellTable_5ECC60::DefineSpell(int id, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, char *name, char *text)
{
    name = dup_5ECC60(name);
#if U9_VER >= 118 && !defined(U9_JP)
    int l; char *desc;
#else
    char *desc; int l;
#endif
    if (id >= 1 && id <= 0x24) LOAD_5ECC60(id + 0x65, text)
    else if (id == 0x2f) LOAD_5ECC60(0x66, text)
    else if (id >= 0x25 && id <= 0x2d) LOAD_5ECC60(id + 0x71, text)
    else { l = strlen(text); desc = new char[l + 1]; strcpy(desc, text); desc[l] = 0; }
    tab[n] = new Entry_5ECC60(id, p2, p3, p4, p5, p6, p7, p8, p9, p10, name, desc);
    n++;
}

struct SpellTable_5ECE90 {
    char _0[0xbc];
    int m_bc;
    void DefineSpell(int, int, int, int, int, int, int, int, int, int, char *words, char *name);   // 0x5ECC60
    void BuildSpellTable();
};
extern char s_7A2E68[12];
extern char s_7A2E60[6];
extern char s_7A2E7C[7];
extern char s_7A2E74[5];
extern char s_7A2E8C[8];
extern char s_7A2E84[7];
extern char s_7A2E9C[8];
extern char s_7A2E94[6];
extern char s_7A2EB4[12];
extern char s_7A2EA4[16];
extern char s_7A2ECC[13];
extern char s_7A2EC0[12];
extern char s_7A2EE4[7];
extern char s_7A2EDC[6];
extern char s_7A2EF8[5];
extern char s_7A2EEC[11];
extern char s_7A2F10[12];
extern char s_7A2F00[16];
extern char s_7A2F2C[9];
extern char s_7A2F1C[15];
extern char s_7A2F48[15];
extern char s_7A2F38[15];
extern char s_7A2F60[7];
extern char s_7A2F58[5];
extern char s_7A2F74[13];
extern char s_7A2F68[10];
extern char s_7A2F90[12];
extern char s_7A2F84[11];
extern char s_7A2FA8[13];
extern char s_7A2F9C[9];
extern char s_7A2FBC[11];
extern char s_7A2FB8[4];
extern char s_7A2FD0[10];
extern char s_7A2FC8[6];
extern char s_7A2FEC[12];
extern char s_7A2FDC[15];
extern char s_7A2FFC[8];
extern char s_7A2FF8[4];
extern char s_7A300C[17];
extern char s_7A3004[7];
extern char s_7A3030[13];
extern char s_7A3020[14];
extern char s_7A304C[13];
extern char s_7A3040[9];
extern char s_7A306C[13];
extern char s_7A305C[14];
extern char s_7A3088[9];
extern char s_7A307C[10];
extern char s_7A309C[16];
extern char s_7A3094[6];
extern char s_7A30BC[10];
extern char s_7A30AC[13];
extern char s_7A30D8[18];
extern char s_7A30C8[13];
extern char s_7A30F8[13];
extern char s_7A30EC[12];
extern char s_7A3114[7];
extern char s_7A3108[10];
extern char s_7A3128[8];
extern char s_7A311C[9];
extern char s_7A3140[17];
extern char s_7A3130[14];
extern char s_7A3160[16];
extern char s_7A3154[12];
extern char s_7A317C[13];
extern char s_7A3170[11];
extern char s_7A319C[13];
extern char s_7A318C[16];
extern char s_7A31B4[18];
extern char s_7A31AC[8];
extern char s_7A31D4[20];
extern char s_7A31C8[10];
extern char s_7A31F4[4];
extern char s_7A31E8[9];
extern char s_7A3200[4];
extern char s_7A31F8[5];
extern char s_7A3214[4];
extern char s_7A3204[13];
extern char s_7A3224[4];
extern char s_7A3218[12];
extern char s_7A3234[4];
extern char s_7A3228[10];
extern char s_7A3244[4];
extern char s_7A3238[9];
extern char s_7A3254[4];
extern char s_7A3248[10];
extern char s_7A3268[4];
extern char s_7A3258[13];
extern char s_7A3278[4];
extern char s_7A326C[11];
extern char s_7A328C[4];
extern char s_7A327C[13];
extern char s_7A3298[12];
extern char s_7A3290[6];
// 5ECE90 SpellManager::BuildSpellTable: Fills the spell table with its 47 entries at start-up.
void SpellTable_5ECE90::BuildSpellTable()
{
    m_bc = 0;
    DefineSpell(1, 0, 4, 2, 1, 3, 0, 0, 0, 0, s_7A2E68, s_7A2E60);
    DefineSpell(2, 5, 0x80000004, 0, 0, 0, 0, 0, 0, 0, s_7A2E7C, s_7A2E74);
    DefineSpell(3, 5, 8, 0, 0, 0, 0, 0, 0, 0, s_7A2E8C, s_7A2E84);
    DefineSpell(4, 5, 12, 0, 0, 0, 0, 0, 0, 0, s_7A2E9C, s_7A2E94);
    DefineSpell(5, 5, 2, 0, 0, 0, 0, 5, 255, 0, s_7A2EB4, s_7A2EA4);
    DefineSpell(6, 5, 8, 0, 0, 0, 0, 15, 168, 0, s_7A2ECC, s_7A2EC0);
    DefineSpell(7, 5, 2, 0, 0, 0, 0x3c888889, 5, 1, 1, s_7A2EE4, s_7A2EDC);
    DefineSpell(8, 2, 2, 0, 0, 0, 0, 5, 22, 0, s_7A2EF8, s_7A2EEC);
    DefineSpell(9, 1, 4, 0, 0, 0, 0, 10, 168, 0, s_7A2F10, s_7A2F00);
    DefineSpell(10, 0, 20, 0x410, 22, 25, 0, 5, 161, 0, s_7A2F2C, s_7A2F1C);
    DefineSpell(11, 5, 2, 64, 5, 10, 0x3f000000, 10, 145, 1, s_7A2F48, s_7A2F38);
    DefineSpell(12, 2, 2, 0, 0, 0, 0, 10, 6, 0, s_7A2F60, s_7A2F58);
    DefineSpell(13, 0, 4, 32, 50, 55, 0, 30, 137, 0, s_7A2F74, s_7A2F68);
    DefineSpell(14, 5, 2, 0, 0, 0, 0x3f000000, 20, 249, 1, s_7A2F90, s_7A2F84);
    DefineSpell(15, 0, 0x80000014, 64, 30, 35, 0, 15, 169, 0, s_7A2FA8, s_7A2F9C);
    DefineSpell(16, 5, 2, 0, 0, 0, 0x3e800000, 15, 84, 1, s_7A2FBC, s_7A2FB8);
    DefineSpell(17, 0, 16, 0, 0, 0, 0x3e800000, 15, 112, 1, s_7A2FD0, s_7A2FC8);
    DefineSpell(18, 5, 2, 0, 0, 0, 0x3d4ccccd, 10, 144, 1, s_7A2FEC, s_7A2FDC);
    DefineSpell(19, 5, 2, 0, 0, 0, 0x3c888889, 20, 129, 1, s_7A2FFC, s_7A2FF8);
    DefineSpell(20, 1, 24, 128, 0, 0, 0, 20, 161, 0, s_7A300C, s_7A3004);
    DefineSpell(21, 1, 12, 0, 0, 0, 0, 25, 88, 0, s_7A3030, s_7A3020);
    DefineSpell(22, 3, 2, 0, 0, 0, 0, 25, 24, 0, s_7A304C, s_7A3040);
    DefineSpell(23, 0, 4, 64, 10, 15, 0x3fc00000, 25, 177, 0, s_7A306C, s_7A305C);
    DefineSpell(24, 2, 2, 0, 0, 0, 0, 25, 134, 0, s_7A3088, s_7A307C);
    DefineSpell(25, 0, 16, 32, 100, 100, 0, 35, 225, 0, s_7A309C, s_7A3094);
    DefineSpell(26, 5, 2, 0, 0, 0, 0x3f800000, 30, 72, 1, s_7A30BC, s_7A30AC);
    DefineSpell(27, 0, 2, 64, 20, 35, 0, 30, 153, 0, s_7A30D8, s_7A30C8);
    DefineSpell(28, 5, 2, 0, 0, 0, 0x40200000, 30, 146, 1, s_7A30F8, s_7A30EC);
#if U9_VER >= 105
    DefineSpell(29, 5, 2, 0, 0, 0, 0x41a00000, 20, 140, 1, s_7A3114, s_7A3108);
#else
    DefineSpell(29, 5, 2, 0, 0, 0, 0x3fc00000, 20, 140, 1, s_7A3114, s_7A3108);
#endif
    DefineSpell(30, 3, 4, 0, 0, 0, 0, 35, 152, 0, s_7A3128, s_7A311C);
    DefineSpell(31, 5, 4, 0, 0, 0, 0, 35, 216, 0, s_7A3140, s_7A3130);
    DefineSpell(32, 0, 2, 128, 5, 40, 0, 35, 137, 0, s_7A3160, s_7A3154);
    DefineSpell(33, 0, 2, 0, 30, 50, 0, 40, 137, 0, s_7A317C, s_7A3170);
    DefineSpell(34, 0, 4, 0x410, 40, 45, 0, 40, 165, 0, s_7A319C, s_7A318C);
    DefineSpell(35, 0, 2, 64, 35, 40, 0, 40, 137, 0, s_7A31B4, s_7A31AC);
    DefineSpell(36, 0, 2, 128, 10, 85, 0x40200000, 40, 136, 1, s_7A31D4, s_7A31C8);
    DefineSpell(37, 5, 4, 0, 0, 0, 0, 0, 0, 0, s_7A31F4, s_7A31E8);
    DefineSpell(38, 5, 8, 0, 0, 0, 0, 0, 0, 0, s_7A3200, s_7A31F8);
    DefineSpell(39, 5, 2, 0, 0, 0, 0, 0, 0, 0, s_7A3214, s_7A3204);
    DefineSpell(41, 5, 2, 0, 0, 0, 0, 0, 0, 0, s_7A3224, s_7A3218);
    DefineSpell(42, 0, 2, 0, 0, 0, 0, 0, 0, 0, s_7A3234, s_7A3228);
    DefineSpell(40, 5, 4, 0, 0, 0, 0, 0, 0, 0, s_7A3244, s_7A3238);
    DefineSpell(44, 5, 8, 0, 0, 0, 0, 0, 0, 0, s_7A3254, s_7A3248);
    DefineSpell(43, 5, 2, 0, 0, 0, 0, 0, 0, 0, s_7A3268, s_7A3258);
    DefineSpell(45, 5, 2, 0, 0, 0, 0, 0, 0, 0, s_7A3278, s_7A326C);
    DefineSpell(46, 5, 2, 0, 0, 0, 0, 0, 0, 0, s_7A328C, s_7A327C);
    DefineSpell(47, 0, 8, 2, 10, 20, 0, 10, 0, 0, s_7A3298, s_7A3290);
}

extern float g_k25_5ED7E0;
void zpad_A6b(){}
// 5ED7E0 SpellManager::HasManaForSpell: Tells if the caster has enough mana for a spell; the Arms of the Magi quarter the cost (at least 1); objects of type 0x200 and above always pass.
bool Sel_5ED7E0::HasManaForSpell(ElemSlot_5EB4F0 s, int idx)
{
    s.AssertValid();
    if (g_Recs_5EB4F0[s.v].id->type < 0x200) {
        s.AssertValid();
        Npc_5ED7E0 r = *g_Recs_5EB4F0[s.v].id->GetNpcRecord();
#if U9_VER >= 105
        int y = m_a[idx - 1]->b18;
        int x = y;
        s.AssertValid();
#if U9_VER >= 107
        if (g_Recs_5EB4F0[s.v].id->type == 0 && Armor_GetLevel_413D60(3) == 7)
#else
        if (g_Recs_5EB4F0[s.v].id->GetNpcRecord()->Find()->type == 0 && Armor_GetLevel_413D60(3) == 7)
#endif
        {
            y = (unsigned char)(int)(x * g_k25_5ED7E0);
            if (x > 0 && y < 1)
                y = 1;
        }
        return r.w3a >= y;
#else   // the Arms of the Magi did not count here yet
        return r.w3a >= (unsigned short)m_a[idx - 1]->b18;
#endif
    }
    return true;
}

struct Slot_5EF880 {
    int v;
    Slot_5EF880(const Slot_5EF880 &o) { v = o.v; AddReference(o.v); }
    void AddReference(int);
    ~Slot_5EF880() { Release(v); v = 0; }
    void Release(int);                   // 0x4C3B90
};
struct Spells_5EF880 {
    char CanCastSpell(int spell, Slot_5EF880 caster, Slot_5EF880 target);
};
char __stdcall CanCastOn_644A80(Slot_5EF880);
char __stdcall CanCastOn_645160(Slot_5EF880);
char __stdcall CanCast_650440(Slot_5EF880);
char __stdcall CanCast_64B0A0(Slot_5EF880);
char __stdcall CanCast_651870(Slot_5EF880);
char __stdcall CanCast_64EE50(Slot_5EF880);
char __stdcall CanCastAt(Slot_5EF880, Slot_5EF880);
char __stdcall CanCastAt_64E2B0(Slot_5EF880);
char __stdcall CanCast(Slot_5EF880, Slot_5EF880);
char __stdcall CanCastOn_64C7A0(Slot_5EF880, Slot_5EF880);
char __stdcall CanCastOn(Slot_5EF880);
char __stdcall CanCast_64AA50(Slot_5EF880);
char __stdcall CanCast_649C20(Slot_5EF880);
// 5EF880 SpellManager::CanCastSpell: Runs the check of the target or the place that belongs to the spell number; returns 1 for spells without a check.
char Spells_5EF880::CanCastSpell(int spell, Slot_5EF880 caster, Slot_5EF880 target)
{
    switch (spell) {
    case 6: case 8: case 10: case 11: case 12: case 15: case 16: case 18: case 19: case 20: case 23: case 24: case 26: case 27: case 28: case 29: break;
    case 3: return CanCastOn_644A80(target);
    case 4: return CanCastOn_645160(target);
    case 5: return CanCast_650440(caster);
    case 22: return CanCast_64B0A0(caster);
    case 7: return CanCast_651870(caster);
    case 14: return CanCast_64EE50(caster);
    case 9: return CanCastAt(caster, target);
    case 13: return CanCastAt_64E2B0(target);
    case 30: return CanCast(caster, target);
    case 17: return CanCastOn_64C7A0(caster, target);
    case 25: return CanCastOn(target);
    case 21: return CanCast_64AA50(target);
    case 31: return CanCast_649C20(target);
    }
    return 1;
}

/* Pk_O1c: fun_005effb0, fun_005f0220, fun_005f0960, fun_005f0a10, fun_005f0ac0, fun_005f0b70, fun_005f0c20, fun_005f0ed0, fun_005f12b0, fun_005f1760 (O1c_sonnet) */
/* Area_5EFFB0: fun_005effb0, fun_005f0220, fun_005f0960, fun_005f0a10, fun_005f0ac0, fun_005f0b70, fun_005f0c20, fun_005f12b0, fun_005f1760 (A6f_sonnet) */
// ---- 5F0220
// 5F0220 SpellManager::GetSpellOfScrollType: Returns the spell number of a scroll item type (0x14D2-0x14FB), or 0x30 if the type is no scroll.
int __stdcall GetSpellOfScrollType(unsigned short x)
{
    switch (x) {
    case 0x14d2: return 0x19;
    case 0x14d7: return 1;
    case 0x14d9: return 2;
    case 0x14da: return 3;
    case 0x14db: return 4;
    case 0x14dc: return 5;
    case 0x14dd: return 0x12;
    case 0x14de: return 7;
    case 0x14df: return 8;
    case 0x14e0: return 9;
    case 0x14e1: return 10;
    case 0x14e3: return 0xb;
    case 0x14e4: return 0xc;
    case 0x14e5: return 0x11;
    case 0x14e6: return 6;
    case 0x14e7: return 0xf;
    case 0x14e8: return 0x10;
    case 0x14e9: return 0x1d;
    case 0x14ea: return 0xe;
    case 0x14eb: return 0x13;
    case 0x14ec: return 0x14;
    case 0x14ed: return 0x15;
    case 0x14ee: return 0x16;
    case 0x14ef: return 0x17;
    case 0x14f0: return 0x18;
    case 0x14f1: return 0xd;
    case 0x14f2: return 0x1a;
    case 0x14f3: return 0x1b;
    case 0x14f4: return 0x1c;
    case 0x14f5: return 0x1e;
    case 0x14f6: return 0x1f;
    case 0x14f7: return 0x20;
    case 0x14f8: return 0x21;
    case 0x14f9: return 0x22;
    case 0x14fa: return 0x23;
    case 0x14fb: return 0x24;
    }
    return 0x30;
}
// ---- 5F0C20
// 5F0C20 SpellManager::GetSpellCircle: Returns the circle 0-8 of a spell number; 0 also for unknown numbers.
int __stdcall GetSpellCircle(int x)
{
    switch (x) {
    case 5: case 7: case 8: case 10: return 1;
    case 9: case 11: case 12: case 18: return 2;
    case 6: case 15: case 16: case 17: return 3;
    case 14: case 19: case 20: case 29: return 4;
    case 21: case 22: case 23: case 24: return 5;
    case 13: case 26: case 27: case 28: return 6;
    case 25: case 30: case 31: case 32: return 7;
    case 33: case 34: case 35: case 36: return 8;
    case 1: case 2: case 3: case 4: return 0;
    }
    return 0;
}
// ---- 5F0CF0
static __inline Node_5F0060 *fnd_5F0CF0(Owner_5EFFB0 *m, Obj_5F0060 *o)
{
    for (Node_5F0060 *n = m->list.First(); n; n = m->list.Next())
        if (n->m0c == o->id())
            return n;
    return 0;
}
// 5F0CF0 SpellManager::IsPrimarySpell: Tells if a spell is the one that drives its effect: returns 0 if an equal spell of the same caster with precedence runs beside it.
char Owner_5EFFB0::IsPrimarySpell(Obj_5F0060 *sp)
{
    Node_5F0060 *prev = 0, *nxt = 0;
    Node_5F0060 *n = fnd_5F0CF0(this, sp);
    if (!n) return 1; {
        Node_5F0060 *f = list.First();
        Node_5F0060 *l = list.cur();
        if (n != f)
            prev = n->vf0c();
        if (n != l)
            nxt = n->vf08();
        if (sp->m_d8 & 1) {
            if (nxt) {
                Obj_5F0060 *o = FindSpellById(nxt->m0c);
                if (o && o->m_dc == sp->m_dc) {
                    int eq = (sp->GetCaster().v == o->GetCaster().v);
                    if (eq) return 0;
                }
            }
        } else {
            if (prev) {
                Obj_5F0060 *o = FindSpellById(prev->m0c);
                if (o && o->m_dc == sp->m_dc) {
                    int eq = (sp->GetCaster().v == o->GetCaster().v);
                    if (eq) return 0;
                }
            }
        }
    }
    return 1;
}
// ---- 5F0FD0
// 5F0FD0 SpellManager::AddSpell: Puts a new spell in the list; an equal spell of the same caster (Charm: and target) makes one of the two sleep, the item cast one stays active.
void Owner_5EFFB0::AddSpell(Obj_5F0060 *s)
{
    Node_5F0060 *nn = new Node_5F0060(s);
    List_5F0060 *l = &list;
    Node_5F0060 *n = l->First();
    int v = s->GetCaster().v;
    int typ = s->m_dc;
    Slot_5EFFB0 k = s->GetTarget();
    while (n) {
        Obj_5F0060 *b = 0;
        Obj_5F0060 *a = FindSpellById(n->m0c);
        if (n->vf08())
            b = FindSpellById(n->vf08()->m0c);
        if (!a) {
            n = n->vf08();
            continue;
        }
        bool same = a->GetCaster().v == v && (char)(a->m_dc == typ);
        if (same) {
            if (typ == 0x11) {
                bool diff = k.v != a->GetTarget().v;
                if (diff) {
                    n = n->vf08();
                    continue;
                }
            }
            if (s->m_d8 & 1) {
                l->ins(nn, n);
                a->vf1c();
                return;
            }
            if (b) {
                if (b->m_dc != typ) {
                    l->ins(nn, n);
                    if (((SpellTbl_5F0B70 *)g_Mgr_5EFFB0)->e[typ - 1]->b1a) {
                        if (s->m_104) s->m_104(s->m_f0, s->m_dc, s->m_e4);
                        s->m_104 = 0;
                        s->vf1c();
                    }
                    return;
                }
            } else {
                l->add(nn);
                if (((SpellTbl_5F0B70 *)g_Mgr_5EFFB0)->e[typ - 1]->b1a) {
                    if (s->m_104) s->m_104(s->m_f0, s->m_dc, s->m_e4);
                    s->m_104 = 0;
                    s->vf1c();
                }
                return;
            }
        }
        n = n->vf08();
    }
    l->add(nn);
}
// ---- 5F12B0
// 5F12B0 SpellManager::ClearSpellList: Deletes all nodes of the running spell list without ending the spells. 1.07 does not free the list nodes.
void Owner_5EFFB0::ClearSpellList()
{
    List_5F0060 *l = &list;
    Node_5F0060 *p;
    while ((p = l->cur()) != 0) {
        l->remove(p);
#if U9_VER >= 118    // 1.07 never frees the nodes
        if (p) delete p;
#endif
    }
}
// ---- 5F1480
static __inline Node_5F0060 *fnd_5F1480(Owner_5EFFB0 *m, Obj_5F0060 *o)
{
    for (Node_5F0060 *n = m->list.First(); n; n = m->list.Next())
        if (n->m0c == o->id())
            return n;
    return 0;
}
// 5F1480 SpellManager::GetPreviousDuplicate: Same as 5F12F0 for the spell before this one in the list; unused.
Obj_5F0060 *Owner_5EFFB0::GetPreviousDuplicate(Obj_5F0060 *o)
{
    Obj_5F0060 *res = 0;
    if (!g_Mgr_5EFFB0->IsPrimarySpell(o)) {
        Node_5F0060 *p = fnd_5F1480(g_Mgr_5EFFB0, o);
        if (p) {
            Node_5F0060 *m = p->vf0c();
            if (m) {
                Obj_5F0060 *t = FindSpellById(m->m0c);
                if (t && t->m_dc == o->m_dc) {
                    int same = o->GetCaster().v == t->GetCaster().v;
                    if (same) {
                        if (o->m_dc == 0x11) {
                            int same2 = o->GetTarget().v == t->GetTarget().v;
                            if (same2)
                                res = t;
                        } else
                            res = t;
                    }
                }
            }
        }
    }
    return res;
}
// ---- 5F1610
static __inline Node_5F0060 *fnd_5F1610(Owner_5EFFB0 *m, Obj_5F0060 *o)
{
    for (Node_5F0060 *n = m->list.First(); n; n = m->list.Next())
        if (n->m0c == o->id())
            return n;
    return 0;
}
static __inline Obj_5F0060 *spl_5F1610(int id)
{
    Obj_5F0060 *e = ProcessTable_Get(id);
    if (e && !(e->b1c & 1)) {
        int t = e->GetType();
        if (!((t > 0x69 && t <= LAST_SPELL) || t == 0xa9)) e = 0;
    } else {
        e = 0;
    }
    return e;
}
// 5F1610 SpellManager::RemoveSpell: Takes an ending spell out of the list and wakes the sleeping duplicate that follows it.
void Owner_5EFFB0::RemoveSpell(Obj_5F0060 *o)
{
    Node_5F0060 *m = 0;
    Node_5F0060 *p = fnd_5F1610(this, o);
    if (p) m = p->vf08();
    if (m) {
        Obj_5F0060 *t = spl_5F1610(m->m0c);
        if (t && t->m_dc == o->m_dc) {
            int same = o->GetCaster().v == t->GetCaster().v;
            if (same) t->vf20();
        }
    }
    list.remove(p);
    if (p) delete p;
}
// ---- 5F0B70
// 5F0B70 SpellManager::RollDamage: Rolls the damage of a spell between the table minimum and maximum and adds 1 << Int for a caster with Int 1 to 3.
int SpellTbl_5F0B70::roll(int idx, Slot_5EFFB0 s)
{
    SpellData_5F0B70 *d = e[idx - 1];
    int lo = d->lo;
    int hi = d->hi;
    s.AssertValid();
    short bonus = 0;
    short lvl = g_Recs_5EFFB0[s.v].id->GetNpcRecord()->w30;
    if (lvl > bonus && lvl <= 3)
        bonus = 1 << lvl;
    return Random_Range_5E88A0_10_5E88A0_11(lo, hi) + bonus;
}
// ---- 5EFFB0
// 5EFFB0 SpellManager::FindSpellByCaster: Returns the node of a running spell with this number and caster, any target.
Node_5F0060 *Owner_5EFFB0::FindSpellByCaster(int a, Slot_5EFFB0 b)
{
    SlotI_5EFFB0 s;
    return FindSpellNode(a, b, SlotI_5EFFB0(0));
}
// ---- 5F0960
// 5F0960 SpellManager::FindSpellByCasterAndTarget: Returns the node of a running spell with this number, caster and target; used for Charm.
Node_5F0060 *Owner_5EFFB0::FindSpellByCasterAndTarget(int a, Slot_5EFFB0 b, Slot_5EFFB0 c)
{
    return FindSpellNode(a, b, SlotI_5EFFB0(c));
}
// ---- 5F0A10
// 5F0A10 SpellManager::FindActiveSpell: Returns the node of a running spell with this number and caster; second copy of 5EFFB0.
Node_5F0060 *Owner_5EFFB0::FindActiveSpell(int a, Slot_5EFFB0 b)
{
    SlotI_5EFFB0 s;
    return FindSpellNode(a, b, SlotI_5EFFB0(0));
}
// ---- 5F0AC0
// 5F0AC0 SpellManager::FindSpellOfAnyCaster: Returns the first running spell node with this number, whoever cast it; same code as 5EFF00, inlined in CastSpell.
Node_5F0060 *Owner_5EFFB0::FindSpellOfAnyCaster(int a)
{
    Slot_5EFFB0 x;
    SlotI_5EFFB0 y;
    return FindSpellNode(a, x, SlotI_5EFFB0(0));
}
// ---- 5F1760
// 5F1760 SpellManager::SaveAvatarSpellsForMapChange: Before a map change stores the state of the Avatar's Light, Infernal Armor, Ethereal Sight, Day, Invisibility and Mana Breath and ends them.
void Owner_5EFFB0::SaveAvatarSpellsForMapChange()
{
    Node_5F0060 *n = list.First();
    Slot_5EFFB0 s;
    if (n) {
        do {
            Obj_5F0060 *e = ProcessTable_Get(n->m0c);
            if (e && !(e->b1c & 1)) {
                int t = e->GetType();
                if (!((t > 0x69 && t <= LAST_SPELL) || t == 0xa9)) e = 0;
            } else {
                e = 0;
            }
            if (e) {
                s = e->GetCaster();
                int typ = e->m_dc;
                if (s.v && g_Recs_5EFFB0[s.v].id) {
                    s.AssertValid();
                    if (g_Recs_5EFFB0[s.v].id->w0a == 0) {
#if U9_VER >= 119
                        if (typ == 7 || typ == 0xb || typ == 0x1a || typ == 0x13 || typ == 0x12 || typ == 0x1c) {
#else
                        if (typ == 7 || typ == 0xb || typ == 0x1a || typ == 0x13 || typ == 0x12) {
#endif
                            Node2_5F1760 *nn = new Node2_5F1760;
                            m_d0.add(nn);
                            e->vf5c(nn);
                            if (typ == 0x12) e->b110 = 1;
                            n = n->vf08();
                            e->vf2c();
                            continue;
                        }
                    }
                }
            }
            n = n->vf08();
        } while (n);
    }
}
extern float g_si_k025;          // 0x754770 = 0.25f
// 5F0ED0 SpellManager::SpendMana: Subtracts mana from the caster, a quarter with the Arms of the Magi (at least 1), never below 0; returns the mana left.
unsigned short Owner_5EFFB0::SpendMana(unsigned char n, Slot_5EFFB0 s)
{
#if U9_VER >= 105
    unsigned char c = n;
    s.AssertValid();
#else
    s.AssertValid();
#endif
#if U9_VER >= 107
    Npc_5F0B70 *npc = g_Recs_5EFFB0[s.v].id->GetNpcRecord();
    s.AssertValid();
    if (g_Recs_5EFFB0[s.v].id->w0a == 0 && Armor_GetLevel_413D60_2(3) == 7)
#else
    if (g_Recs_5EFFB0[s.v].id->GetNpcRecord()->Find()->w0a == 0 && Armor_GetLevel_413D60_2(3) == 7)
#endif
    {
        n = (unsigned char)((float)n * g_si_k025);
#if U9_VER >= 105
        if (c > 0 && n < 1) n = 1;
#else
        if (n < 1) n = 1;
#endif
    }
#if U9_VER >= 107
    Mana_5F0ED0 *m = &npc->mana;
    if (m->v > n) m->SubtractHP(n);
    else m->v = 0;
    return m->v;
#else
    s.AssertValid();
    Npc_5F0B70 *p = g_Recs_5EFFB0[s.v].id->GetNpcRecord();
    unsigned short k = n;
    if (p->mana.v > k) p->mana.SubtractHP(k);
    else p->mana.v = 0;
    s.AssertValid();
    return g_Recs_5EFFB0[s.v].id->GetNpcRecord()->mana.v;
#endif
}

#if U9_VER == 107
// symbol-number padding (exactly 63481 typedefs, 1.07 only): the numbers wrap at 65536, as in SfxFile.cpp. FindSpellNode matches with 63481, 63482,
// 63484..., DefineSpell (above; numbered later) with 63481, 63483...: only this count suits both. Even against odd matters, so sweep in single steps.
#define ZD(a) typedef int a##0, a##1, a##2, a##3, a##4, a##5, a##6, a##7, a##8, a##9;
#define ZC(a) ZD(a##0) ZD(a##1) ZD(a##2) ZD(a##3) ZD(a##4) ZD(a##5) ZD(a##6) ZD(a##7) ZD(a##8) ZD(a##9)
#define ZB(a) ZC(a##0) ZC(a##1) ZC(a##2) ZC(a##3) ZC(a##4) ZC(a##5) ZC(a##6) ZC(a##7) ZC(a##8) ZC(a##9)
#define ZA(a) ZB(a##0) ZB(a##1) ZB(a##2) ZB(a##3) ZB(a##4) ZB(a##5) ZB(a##6) ZB(a##7) ZB(a##8) ZB(a##9)
ZA(zq1) ZA(zq2) ZA(zq3) ZA(zq4) ZA(zq5) ZA(zq6) ZB(zq7) ZB(zq8) ZB(zq9) ZC(zqa) ZC(zqb) ZC(zqc) ZC(zqd)
ZD(zqe) ZD(zqf) ZD(zqg) ZD(zqh) ZD(zqi) ZD(zqj) ZD(zqk) ZD(zql) typedef int zqm;
#endif
void zpad_A6f(){}
// 5F0060 SpellManager::FindSpellNode: Searches the running spells for a number and, if given, a caster and a target; drops dead nodes on the way and returns the node or null.
Node_5F0060 *Owner_5EFFB0::FindSpellNode(int a1, Slot_5EFFB0 a2, SlotI_5EFFB0 a3)
{
    Node_5F0060 *p = list.First();
#ifdef U9_JP
    char got, want;
    want = 0;
    got = 0;
#else
    char want = 0;
    char got = 0;
#endif
    if (a2.v && g_Recs_5EFFB0[a2.v].id) want = 1;
    if (a3.v && g_Recs_5EFFB0[a3.v].id) want |= 2;
    while (p) {
        {
            Obj_5F0060 *x = FindSpellById(p->m0c);
            if (x == 0) {
                Node_5F0060 *old = p;
                p = list.Next();
                list.remove(old);
            } else {
                int e1 = a2.v == x->GetCaster().v;
                if (e1) got |= 1;
                int e2 = a3.v == x->GetTarget().v;
                if (e2) got |= 2;
                if (x->m_dc == a1 &&
#if U9_VER >= 118
                (got & want) == want
#else
                (want & got) == want
#endif
                ) return p;
                p = list.Next();
            }
        }
    }
    return 0;
}

// 5F0410 SpellManager::GetScrollTypeOfSpell: Returns the item type of the scroll of a spell number, 0 if there is none; the reverse of 5F0220, unused.
unsigned short Owner_D4a::GetScrollTypeOfSpell(int k)
{
    switch (k) {
    case 25: return 0x14d2;
    case 1: return 0x14d7;
    case 2: return 0x14d9;
    case 3: return 0x14da;
    case 4: return 0x14db;
    case 5: return 0x14dc;
    case 18: return 0x14dd;
    case 7: return 0x14de;
    case 8: return 0x14df;
    case 9: return 0x14e0;
    case 10: return 0x14e1;
    case 11: return 0x14e3;
    case 12: return 0x14e4;
    case 17: return 0x14e5;
    case 6: return 0x14e6;
    case 15: return 0x14e7;
    case 16: return 0x14e8;
    case 29: return 0x14e9;
    case 14: return 0x14ea;
    case 19: return 0x14eb;
    case 20: return 0x14ec;
    case 21: return 0x14ed;
    case 22: return 0x14ee;
    case 23: return 0x14ef;
    case 24: return 0x14f0;
    case 13: return 0x14f1;
    case 26: return 0x14f2;
    case 27: return 0x14f3;
    case 28: return 0x14f4;
    case 30: return 0x14f5;
    case 31: return 0x14f6;
    case 32: return 0x14f7;
    case 33: return 0x14f8;
    case 34: return 0x14f9;
    case 35: return 0x14fa;
    case 36: return 0x14fb;
    }
    return 0;
}
// 5F0870 SpellManager::SetScrollInUse: Remembers the scroll from which the next spell is cast, so that the cast can delete it.
void Owner_D4a::SetScrollInUse(Slot_D4a s) { me0 = s; }
// 5F08E0 SpellManager::ClearScrollInUse: Forgets the scroll from which a spell is being cast.
void Owner_D4a::ClearScrollInUse() { me0.Release(me0.v); me0.v = 0; }
// 5F0900 SpellManager::ConsumeScrollInUse: Deletes the scroll in use, refreshes the inventory window if it was carried, and forgets it; unused copy.
void Owner_D4a::ConsumeScrollInUse()
{
    bool b;
    if (me0.obj()->fl & 0x200) b = true;
    me0.Destroy();
    if (b) g_Win_D4a->GetRoot()->RefreshContainerGumps();
    me0.Release(me0.v);
    me0.v = 0;
}

// 5F05C0 SpellManager::GetSpellIconShape: Returns the picture number of a spell for the spellbook and the quick bar; numbers from 137 are the rituals, 0x1B81 is the default.
unsigned short Owner_5EFFB0::GetSpellIconShape(int n)
{
    switch (n) {
    case 1: return 0x28e;
    case 2: return 0x27b;
    case 3: return 0x27e;
    case 4: return 0x26f;
    case 5: return 0x269;
    case 6: return 0x292;
    case 7: return 0x282;
    case 8: return 0x283;
    case 9: return 0x26a;
    case 10: return 0x284;
    case 11: return 0x27f;
    case 12: return 0x26b;
    case 13: return 0x1b62;
    case 14: return 0x296;
    case 15: return 0x273;
    case 16: return 0x276;
    case 17: return 0x268;
    case 18: return 0x272;
    case 19: return 0x26c;
    case 20: return 0x277;
    case 21: return 0x290;
    case 22: return 0x281;
    case 23: return 0x275;
    case 24: return 0x279;
    case 25: return 0x26d;
    case 26: return 0x280;
    case 27: return 0x28c;
    case 28: return 0x286;
    case 29: return 0x294;
    case 30: return 0x293;
    case 31: return 0x28f;
    case 32: return 0x278;
    case 33: return 0x271;
    case 34: return 0x285;
    case 35: return 0x1b63;
    case 36: return 0x1b64;
    case 137: return 0x2ac;
    case 138: return 0x2a8;
    case 139: return 0x2aa;
    case 140: return 0x2a9;
    case 141: return 0x2ad;
    case 142: return 0x2ab;
    case 143: return 0x2ae;
    case 144: return 0x2a7;
    case 145: return 0x2a6;
    default: return 0x1b81;
    }
}

static __inline Node_5F0060 *fnd_5F12F0(Owner_5EFFB0 *m, Obj_5F0060 *o)
{
    for (Node_5F0060 *n = m->list.First(); n; n = m->list.Next())
        if (n->m0c == o->id())
            return n;
    return 0;
}
// 5F12F0 SpellManager::GetNextDuplicate: If this spell is a second copy, returns the next spell in the list with the same number and caster (Charm: and target), else null.
Obj_5F0060 *Owner_5EFFB0::GetNextDuplicate(Obj_5F0060 *o)
{
    Obj_5F0060 *res = 0;
    if (!g_Mgr_5EFFB0->IsPrimarySpell(o)) {
        Node_5F0060 *p = fnd_5F12F0(g_Mgr_5EFFB0, o);
        if (p) {
            Node_5F0060 *m = p->vf08();
            if (m) {
                Obj_5F0060 *t = FindSpellById(m->m0c);
                if (t && t->m_dc == o->m_dc) {
                    int same = o->GetCaster().v == t->GetCaster().v;
                    if (same) {
                        if (o->m_dc == 0x11) {
                            int same2 = o->GetTarget().v == t->GetTarget().v;
                            if (same2)
                                res = t;
                        } else
                            res = t;
                    }
                }
            }
        }
    }
    return res;
}

inline WaitProcess::WaitProcess(int n)
{
    m_d8 = n;
    m_dc = 0;
    SetName(g_strWaitProcess);
    SetRunMask(-1);
    m18 = 0;
}
// 5F1950 SpellManager::RestoreAvatarSpells: After a map change creates the stored spells again; with argument 1 it starts a WaitProcess that does this one frame later. 1.07 does not free the list nodes.
void Mgr_WaitProcess::RestoreAvatarSpells(char a)
{
    if (a) {
        new WaitProcess(1);
    } else {
        List_WP *l = &m_d0;
        Node_WP *n;
#if U9_VER >= 118
        while ((n = l->First()) != 0) {
            Hnd_WP *h = CreateSpellForRestore(n->m0c->m1c);
            if (h)
                h->vf060(n);
            l->remove(n);
            delete n;
        }
#else
        // 1.07 takes the nodes out of the list but does not free them
        for (n = l->First(); n != 0; ) {
            Hnd_WP *h = CreateSpellForRestore(n->m0c->m1c);
            if (h)
                h->vf060(n);
            n = n->GetNext();
            l->remove(l->First());
        }
#endif
    }
}
