#ifdef U9_JP
#define MB_PAGE 1       /* CP_OEMCP: the Japanese version converts from the code page of the console */
#else
#define MB_PAGE 0       /* CP_ACP */
#endif
#include "ai/AI_VampireBat_5B1560.h"
// ---- 5B1560
// 5B1560 PlayerControl::SetYaw: Turns the view to an angle; at the helm the ship gets the order to steer there instead.
void Obj_5B1560::SetYaw(float a, int b)
{
    if (b) { g_Mgr_5B1560->cam->f44 = a; return; }
    if (f20 == 0) g_Mgr_5B1560->cam->f44 = a;
    if (f20) {
        Tg_5B1560 *t = MovingSupport_FindByCarrier(s4);
        if (t) t->v30(1, 0, a, 0);
    }
}

// ---- 5B15D0
// 5B15D0 PlayerControl::SetPitch: Sets how far the view looks up or down.
void __stdcall SetPitch(int a) { g_Mgr_5B1560->cam->f4c = a; }

// ---- 5B15F0
// 5B15F0 KeyCommand_ToggleMovementSpeed: Key command: changes between walking and running as normal speed.
void __stdcall KeyCommand_ToggleMovementSpeed(int a, int b, int c, int d, int e, unsigned f, int g, int h) { if (f & 0x20) g_Glob_5B1740->f10 ^= 1; }

// ---- 5B22A0
// 5B22A0 PlayerControl::ReleaseHandles: Forgets the controlled body and releases both handles.
void Pair_5B22A0::ReleaseHandles()
{
    f0 = 0;
    Slot3_5B22A0 *p = &a; p->Release(p->v); p->v = 0;
    p = &b; p->Release(p->v); p->v = 0;
}

// ---- 5B22E0
// 5B22E0 DialogTemplate_AddText: Unused. Appends a text as wide characters to a dialog template in memory.
void __fastcall DialogTemplate_AddText(Wbuf_5B22E0 *w, const char *s)
{
    int n = g_lstrlenA_5B22E0(s);
    unsigned short *d = w->p;
    int k = g_MBTWC_5B22E0(MB_PAGE, 0, s, n, d, n);
    d[k] = 0;
    w->p = (unsigned short *)((char *)w->p + k * 2 + 2);
}

// ---- 5B2320
extern "C" __declspec(dllimport) int __stdcall lstrlenA(const char *);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);
// 5B2320 DialogTemplate_AddControl: Unused. Appends a control to a dialog template in memory.
void __fastcall DialogTemplate_AddControl(Wbuf_5B22E0 *w, unsigned style, short x, short y, short cx, short cy, short id, const char *t1, const char *t2)
{
    DlgItem_5B2320 *p = (DlgItem_5B2320 *)(((int)w->p + 3) & ~3);
    p->style = style | 0x50000000;
    p->x = x;
    p->y = y;
    p->cx = cx;
    p->z = 0;
    p->cy = cy;
    p->id = id;
    w->p = (unsigned short *)((char *)p + 0x12);
    int n = lstrlenA(t1);
    unsigned short *d = w->p;
    int k = MultiByteToWideChar(MB_PAGE, 0, t1, n, d, n);
    d[k] = 0;
    w->p = (unsigned short *)((char *)w->p + k * 2 + 2);
    n = lstrlenA(t2);
    d = w->p;
    k = MultiByteToWideChar(MB_PAGE, 0, t2, n, d, n);
    d[k] = 0;
    w->p = (unsigned short *)((char *)w->p + k * 2 + 4);
}

// ---- 5B2160
// ---- 5B2B60
// ---- 5B3320
// 5B3320 AI_VampireBat::AttachHeadEffect: Attaches the effect model 9DD to the node HEAD.
void VBat_5B2B60::AttachHeadEffect()
{
    Inner_5B3320 *a = g_Fac_5B3320->Appearance_Load(0x9dd, 1);
    Obj_5B3320 *o = a->RemoveAttachment(0);
    o->f9c = 0x7fffffff;
    o->fc4 |= 8;
    delete a;
    V3i_5B3320 p(0, 0xc0a00000, 0);
    V3i_5B3320 s(0x3f800000, 0x3f800000, 0x3f800000);
    Q_5B3320 q;
    o->SetRotation(&q);
    o->SetPosition(&p);
    o->SetScale(&s);
    Inner_5B3320 *b = slot18.obj()->GetAppearance();
    if (g_Cached_5B3320 == -1) g_Cached_5B3320 = g_Str_5B3320->FindId(g_Name_5B3320);
    f2b0 = b->AttachElement(o, g_Cached_5B3320, 0);
    f2b4 = o;
    slot18.RebuildCollisionBody(1);
    b->MarkDirty();
}

// ---- 5B30E0
