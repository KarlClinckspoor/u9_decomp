#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1;
#endif
#include "ui/ToolbeltGump_753590.h"
extern "C" unsigned long (__stdcall *g_GetTickCount)(void);
// 5CB7E0 ToolbeltGump::IsTransparentAt: Returns 1 while the belt is hidden, else the base test.
char ToolbeltGump::IsTransparentAt(int a, int b, int c) {
    if (f3c & 1)
        return ContainerGump::IsTransparentAt(a, b, c);
    return 1;
}
// 5CC390 ToolbeltGump::OnMouse: Returns 1 if the belt is visible at the point, so the click does not reach the world.
int ToolbeltGump::OnMouse(int *p) {
    return !((Slot44_00753590 *)this)->s44(p[1] - f2c, p[2] - f30, -1);
}
// 5CB320 ToolbeltGump::ToolbeltGump: Constructor: window kind 2.
ToolbeltGump::ToolbeltGump(int a) : ContainerGump(a) {
    fd0 = 0;
    fd1 = 0;
    fd4 = 0;
    fd8 = 0;
    f80 = 2;
}
// 5CB870 ToolbeltGump::AddItem: Marks an item as being on the belt and adds it if there is a place; returns 1 on success.
char ToolbeltGump::AddItem(ElemSlot *s, int a, int b, int c, int d, int e) {
    if (FindFreeCell()) {
        s->snd(0x70, 1);
        return ContainerGump::AddItem(s, a, b, c, d, e);
    }
    return 0;
}
// 5CB800 ToolbeltGump::CanHold: Returns 1 if the belt has a free place.
char ToolbeltGump::CanHold(ElemSlot s) {
    if (FindFreeCell())
        return 1;
    return 0;
}
// 5CB370 ToolbeltGump::Open: Base function, then forgets the last used cell.
void ToolbeltGump::Open(ElemSlot s) {
    ContainerGump::Open(ElemSlot(s, 0));
    fc8 = 0;
    fcc = 0;
}
// 5CB3F0 ToolbeltGump::OpenAt: Base function, then forgets the last used cell.
void ToolbeltGump::OpenAt(ElemSlot s, int a, int b) {
    ContainerGump::OpenAt(s, a, b);
    fc8 = 0;
    fcc = 0;
}
// 5CB8C0 ToolbeltGump::PlaceItem: Base function; hides the picture if the belt is hidden.
Ent *ToolbeltGump::PlaceItem(ElemSlot s, int a, int b, int c, int d) {
    Ent *p = ContainerGump::PlaceItem(s, a, b, c, d);
    if (p && !(f3c & 1))
        p->e28();
    return p;
}
#pragma optimize("a", on)   /* 0x005CBDD0 on: the UI library was built with /Oa */
#if U9_VER >= 119   // symbol-number padding
typedef int zp0_5CBDD0;
typedef int zp1_5CBDD0;
typedef int zp2_5CBDD0;
#endif
#if U9_VER < 105
typedef int zp3_5CBDD0;
typedef int zp4_5CBDD0;
#endif
// 5CBDD0 ToolbeltGump::UseSlot: Uses the item in a place of the belt, as the number keys do.
void ToolbeltGump::UseSlot(int i) {
    int n = f9c * f98; if (i < 0 || i >= n || !fb8[i].f18) return; Peer *p = 0; while (m18.FindNextOfKind(13, (Ent **)&p)) { if (p->f84 == i) { fd0 = 1; UseItem(p); return; } }
}
#pragma optimize("a", on)   /* 0x005CC250: the UI library was built with /Oa */
// 5CC250 ToolbeltGump::Draw: Draws belt or flash animation and the items.
void ToolbeltGump::Draw(int a, int b, int c) {
    Rect4 r;
    r.x1 = f34 - f2c + b;
    r.y0 = c;
    r.y1 = f38 - f30 + c;
    r.x0 = b;
    r.ClipTo(a);
    if (f3c & 1) {
        Obj5E *o = fc0;
        int n = o->n;
        int idx = n - 1;
        if (fd1) {
            unsigned t = (g_GetTickCount() - fd8) * fd4;
            idx = (int)(t * 0.001f);
            if (idx >= n - 1)
                idx = n - 1;
            if (idx == n - 1)
                fd1 = 0;
            fbc = 1;
        }
        g_objG->DrawSprite((int)o->at(idx), b, c);
        if (!fd1) {
            vf034(&r.x0, b, c);
            fbc = 0;
        }
    }
}
#pragma optimize("", on)
