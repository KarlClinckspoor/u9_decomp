// vc5flags: /Oa
// symbol-number padding (narrow: 1 or 2)
typedef int zy0;
/* Pk_S11f: fun_005c91a0, fun_005c93b0, fun_005c94a0, fun_005c9560, fun_005c9f60, fun_005ca480, fun_005ca9a0, fun_005caa70, fun_005cab10, fun_005cab50, fun_005cb170, fun_005cb1b0 (S11f_sonnet) */
/* BackpackGump: fun_005ca9a0, fun_005cab10, fun_005cab50, fun_005cb170 (Z14b_sonnet) */
#include "ui/ContainerGump_7534F0.h"
#pragma optimize("a", off)
struct It_5CA480 : public Ent { char pad[0x80 - 4]; int f80; int f84; void MoveTo_5C5100(int, int); };
struct Cls_5CD090 { Cls_5CD090(ContainerGump *, ElemSlot, int, int, int, int, int); char _b[0x9c]; };
typedef int z0_480;
typedef int z1_480;
typedef int z2_480;
typedef int z3_480;
typedef int z4_480;
typedef int z5_480;
typedef int z6_480;
typedef int z7_480;
typedef int z8_480;
typedef int z9_480;
typedef int z10_480;
typedef int z11_480;
typedef int z12_480;
typedef int z13_480;
typedef int z14_480;
typedef int z15_480;
typedef int z16_480;
typedef int z17_480;
typedef int z18_480;
typedef int z19_480;
typedef int z20_480;
typedef int z21_480;
typedef int z22_480;
typedef int z23_480;
typedef int z24_480;
typedef int z25_480;
typedef int z26_480;
typedef int z27_480;
typedef int z28_480;
typedef int z29_480;
typedef int z30_480;
typedef int z31_480;
typedef int z32_480;
typedef int z33_480;
typedef int z34_480;
typedef int z35_480;
typedef int z36_480;
typedef int z37_480;
typedef int z38_480;
typedef int z39_480;
typedef int z40_480;
typedef int z41_480;
typedef int z42_480;
typedef int z43_480;
typedef int z44_480;
typedef int z45_480;
typedef int z46_480;
typedef int z47_480;
typedef int z48_480;
typedef int z49_480;
typedef int z50_480;
typedef int z51_480;
typedef int z52_480;
typedef int z53_480;
typedef int z54_480;
typedef int z55_480;
typedef int z56_480;
typedef int z57_480;
typedef int z58_480;
typedef int z59_480;
Ent *ContainerGump::PlaceItem(ElemSlot e, int out, int x, int y, int flag) {
    It_5CA480 *p = 0;
    Cell_5C98E0 *c = FindCell(x, y, flag);
    if (!c || c->flag)
        c = FindFreeCell();
    c->flag = 1;
    e.touch();
    int row = c->row;
    int col = c->col;
    g_Recs[e.v].id->SetInventoryPosition(col, row);
    *(int *)out = (row - 1) * f98 + col - 1;
    while (m18.FindNextOfKind(0xd, (Ent **)&p) && g_Recs[p->f80].id != g_Recs[e.v].id)
        ;
    if (!p)
        p = (It_5CA480 *)new Cls_5CD090(this, e, 0, 0, c->col, c->row, 0);
    p->MoveTo_5C5100(c->x0, c->y0);
    p->f84 = *(int *)out;
    RequestRedraw();
    return p;
}

#pragma optimize("", on)
// 5CAB50 BackpackGump::UseItem: Runs the base function.
void BackpackGump::UseItem(Peer *p) { ContainerGump::UseItem(p); }
// 5CAB10 BackpackGump::AddItem: Clears the belt mark of an item and adds it.
char BackpackGump::AddItem(ElemSlot *s, int a, int b, int c, int d, int e) {
    s->snd(0x70, 0);
    return ContainerGump::AddItem(s, a, b, c, d, e);
}
// 5CB170 BackpackGump::OnMouse: A click on map, journal or spellbook opens it, then the base function.
int BackpackGump::OnMouse(int *p) {
    switch (*p) {
    case 2:
        if (!f4d)
            OpenBookAt(p[1] - f2c, p[2] - f30);
    }
    return ContainerGump::OnMouse(p);
}
#pragma optimize("a", on)
// 5CA9A0 BackpackGump::BackpackGump: Constructor: window kind 1, loads digits and pictures of map, journal and spellbook.
BackpackGump::BackpackGump(int a) : ContainerGump(a) {
    f80 = 1;
    fd8 = g_ActiveBitmapFlx_0084F7F4->LoadBitmap(0x236);
    fcc = g_ActiveBitmapFlx_0084F7F4->LoadFrame(0x21a, 0);
    fd0 = g_ActiveBitmapFlx_0084F7F4->LoadFrame(0x219, 0);
    fd4 = g_ActiveBitmapFlx_0084F7F4->LoadFrame(0x21b, 0);
    fc8 = g_ActiveBitmapFlx_0084F7F4->LoadBitmap(0x231);
}
#pragma optimize("", on)

// 5C93B0 ContainerGump::RequestRedraw: Marks the window to be drawn again.
void ContainerGump::RequestRedraw() { fbc = 1; }

#if U9_VER < 119   // symbol-number padding
typedef int zv118_0;
typedef int zv118_1;
typedef int zv118_2;
typedef int zv118_3;
#endif
#if U9_VER < 118                // padding: 4 unused names change the order in which VC5 multiplies or adds two members
typedef int zp0; typedef int zp1; typedef int zp2; typedef int zp3;
#endif
#if U9_VER < 107                // padding: five more for 1.05
typedef int zp4; typedef int zp5; typedef int zp6; typedef int zp7; typedef int zp8;
#endif
// 5C9560 ContainerGump::FindFreeCell: Returns the first empty grid cell or null.
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2;
#endif
Cell_5C98E0 *ContainerGump::FindFreeCell() {
    int n = f9c * f98;
    for (int i = 0; i < n; i++)
        if (!fb8[i].flag)
            return &fb8[i];
    return 0;
}

struct Pt_5C94A0 { long x, y; Pt_5C94A0(long a, long b) { x = a; y = b; } };
extern "C" __declspec(dllimport) int __stdcall PtInRect(const void *, Pt_5C94A0);
typedef int q0_94;
typedef int q1_94;
// 5C94A0 ContainerGump::FindCell: Returns the grid cell under a point or with a column and row, or null.
Cell_5C98E0 *ContainerGump::FindCell(int x, int y, int flag) {
    int n = f9c * f98;
    for (int i = 0; i < n; i++) {
        if ((char)flag) {
            if (fb8[i].col == x && fb8[i].row == y)
                return &fb8[i];
        } else {
            if (PtInRect(&fb8[i], Pt_5C94A0(x, y)))
                return &fb8[i];
        }
    }
    return 0;
}

// 5C91A0 ContainerGump::~ContainerGump: Destructor: frees grid and picture and lets the world window choose hand or look mode.
ContainerGump::~ContainerGump() {
    delete fc0;
    delete fb8;
    Rr *r = g_ObjMgr->GetRoot();
#if U9_VER >= 107
    if (r)
#endif
        r->UpdateHandMode();
}

// 5CAA70 BackpackGump::~BackpackGump: Destructor: frees the five pictures.
BackpackGump::~BackpackGump() {
    delete fd8;
    operator delete((void *)fcc);
    operator delete((void *)fd0);
    operator delete((void *)fd4);
    delete fc8;
}

struct Hd_5CB1B0 { int a, w, h; };
struct Rx_5CB1B0 { char pad[0xd8]; Hx_007534F0 *fd8; };
// 5CB1B0 BackpackGump::OpenBookAt: Opens map, journal or spellbook if one is at the point.
void BackpackGump::OpenBookAt(int x, int y) {
    Hd_5CB1B0 *h = !fd8 ? 0 : (Hd_5CB1B0 *)((char *)fd8 + fd8->off);
    if (x >= 0 && x < h->w && y >= 0 && y < h->h) {
        if (!fd8->IsTransparentAt(x, y, 0)) {
            Rx_5CB1B0 *r = (Rx_5CB1B0 *)g_ObjMgr->GetRoot();
            Hx_007534F0 *p = r->fd8;
            if (y < 0x76 && p->IsElementEnabled(10))
                BackpackGump_OpenMap();
            else if (x < 0xc2 && p->IsElementEnabled(8))
                BackpackGump_OpenJournal();
            else if (p->IsElementEnabled(7))
                BackpackGump_OpenSpellbook();
        }
    }
}

struct Pt3_5C9F60 { int x, y, z; Pt3_5C9F60(int *); Pt3_5C9F60(const Pt3_5C9F60 &); };
struct Ref2_5C9F60 { int v; void AddReference(int); Ref2_5C9F60(const ElemSlot &o) { v = o.v; AddReference(o.v); } };
struct Pn_5C9F60 { int GetElementForItem(Ref2_5C9F60); char IsElementEnabled(int); void EnableElement(int, int); void SignalItemTaken(ElemSlot, int, int); };
struct Rx_5C9F60 { char pad[0xd8]; Pn_5C9F60 *fd8; };
struct Q_C43 { void GetEquippedItem(int, ElemSlot *); void Equip(int, ElemSlot *, ElemSlot *); };
void __fastcall Object_DeleteFromMap(Obj_C43 *, int);
void __fastcall Arrows_SplitForAvatar(ElemSlot *, ElemSlot *);
void __fastcall Gold_SplitForAvatar(ElemSlot *, ElemSlot *);
char ContainerGump::AddItem(ElemSlot *s, int a, int b, int c, int d, int e) {
    ElemSlot h2;
    ElemSlot h1;
    m84.touch();
    short w = g_Recs[m84.v].id->w0a;
#if U9_VER >= 105
    char f2 = 0;
    if (w != 0) {
        m84.touch();
        Obj_C43 *q = g_Recs[m84.v].id->GetOutermostOwner();
        if (q && q->w0a == 0)
            f2 = 1;
    }
#endif
    Pn_5C9F60 *pn = ((Rx_5C9F60 *)g_ObjMgr->GetRoot())->fd8;
    int r = pn->GetElementForItem(*s);
    char f6 = pn->IsElementEnabled(6);
#if U9_VER >= 105
    if (w == 0 || f2)
#else
    if (w == 0)     // 1.03: only the Avatar, not a bag that the Avatar carries
#endif
    {
        if (r != -1 && r >= 5) {
            pn->EnableElement(r, 1);
            Object_DeleteFromMap(g_Recs[s->v].id, 0);
            return 1;
        }
    }
    Obj_C43 *o = g_Recs[s->v].id;
    m84.touch();
    char ch;
    if (g_Recs[m84.v].id->CanTakeItem(o, &ch)) {
        m84.touch();
        Obj_C43 *q = g_Recs[m84.v].id->GetOutermostOwner();
        if (q && q->w0a == 0) {
            if (r != -1 && r < 5)
                pn->EnableElement(r, 1);
            pn->SignalItemTaken(*s, 0, 1);
        }
        s->touch();
        Obj_C43 *o2 = g_Recs[s->v].id;
        unsigned short k = g_Recs16[o2->w0a].k;
        bool isw = k == 0x512 || k == 0x38c;
        if (w == 0 && isw) {
            if (k == 0x512)
                Arrows_SplitForAvatar(s, &h2);
            else
                Gold_SplitForAvatar(s, &h2);
            Obj_C43 *o3 = g_Recs[s->v].id;
            m84.touch();
            s->set(g_Recs[m84.v].id->AddItem(o3, (char *)a, f6));
            if (f6)
                s->snd(0x74, 1);
            if (k == 0x512 && f6) {
                m84.touch();
                Q_C43 *qq = g_Recs[m84.v].id->GetNpcRecord_4BF6A0();
                qq->GetEquippedItem(5, &h1);
                if (!h1.live())
                    qq->Equip(5, s, &h1);
            }
            if (h2.live()) {
#if U9_VER >= 107
                int tmp[3];
                h2.PlaceNear(Pt3_5C9F60(m84.getx()->GetWorldCenter(tmp)));
#else
                h2.PlaceNearPoint(m84.get()->GetPosition());
#endif
            }
        } else {
            m84.touch();
            s->set(g_Recs[m84.v].id->AddItem(o2, (char *)a, 0));
        }
        if (!*(char *)a)
            PlaceItem(*s, b, c, d, e);
        return 1;
    }
    s->snd(0x70, 0);
    return 0;
}

