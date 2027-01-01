#ifdef U9_JP
#define MB_PAGE 1       /* CP_OEMCP: the Japanese version converts from the code page of the console */
#else
#define MB_PAGE 0       /* CP_ACP */
#endif
#include "render/directx6/D3DUtil_441FE0.h"
#include "render/directx6/D3DSelect.h"

// 4475A0 D3DUtil_InitLight: Fills a white light with type, position and direction.
void __fastcall D3DUtil_InitLight(D_4475A0 *d, int a, float x, float y, float z)
{
    memset(d, 0, sizeof(D_4475A0));
    d->size = 0x4c;
    d->f4 = a;
    d->f8 = 1.0f; d->fc = 1.0f; d->f10 = 1.0f;
    d->f18 = d->f24 = x;
    d->f1c = d->f28 = y;
    d->f20 = d->f2c = z;
}

inline void __fastcall DialogTemplate_AddText(Wp_D3e *w, const char *s)
{
    int n = lstrlenA(s);
    unsigned short *d = w->p;
    int k = MultiByteToWideChar(MB_PAGE, 0, s, n, d, n);
    d[k] = 0;
    w->p = (unsigned short *)((char *)w->p + k * 2 + 2);
}
inline void __fastcall DialogTemplate_AddControl(Wp_D3e *w, unsigned style, short x, short y, short cx, short cy, unsigned short id, const char *t1, const char *t2)
{
    Item_D3e *p = (Item_D3e *)(((int)w->p + 3) & ~3);
    p->style = style | 0x50000000;
    p->z = 0;
    p->x = x;
    p->y = y;
    p->cx = cx;
    p->cy = cy;
    p->id = id;
    w->p = (unsigned short *)((char *)p + 0x12);
    DialogTemplate_AddText(w, t1);
    DialogTemplate_AddText(w, t2);
    w->p++;
}
// 5B23D0 D3DSelect_BuildDialogTemplate: Unused. Builds the dialog for the choice of driver, device and screen mode in memory.
void *__fastcall D3DSelect_BuildDialogTemplate()
{
    Wp_D3e w;
    Tmpl_D3e *t = (Tmpl_D3e *)malloc_D3e(900);
    if (t == 0) return 0;
    memset(t, 0, 900);
    t->style = 0x90c80bc4;
    t->ex = 0;
    t->cdit = 8;
    t->x = 0;
    t->y = 0;
    t->cx = 0xb3;
    t->cy = 0x54;
    w.p = (unsigned short *)((char *)t + 0x12);
    *w.p = 0; w.p++;
    *w.p = 0; w.p++;
    int n = lstrlenA(s978_D3e);                 // same text as put_D3e; written out it leaves the inline budget the original shows
    unsigned short *d = w.p;
    int k = MultiByteToWideChar(MB_PAGE, 0, s978_D3e, n, d, n);
    d[k] = 0;
    w.p += k + 1;
    *w.p = 8; w.p++;
    DialogTemplate_AddText(&w, s994_D3e);
    DialogTemplate_AddControl(&w, 0x10000, 0x41, 0x41, 0x33, 0xe, 1, s9a0_D3e, s99c_D3e);
    DialogTemplate_AddControl(&w, 0x10000, 0x7b, 0x41, 0x33, 0xe, 2, s9b0_D3e, s9a8_D3e);
    DialogTemplate_AddControl(&w, 0x210003, 0x24, 5, 0x8a, 0x2d, 0x3e8, s9b8_D3e, e68c_D3e);
    DialogTemplate_AddControl(&w, 0x210003, 0x24, 0x18, 0x8a, 0x2d, 0x3e9, s9c4_D3e, e690_D3e);
    DialogTemplate_AddControl(&w, 0x210003, 0x24, 0x2c, 0x8a, 0x2d, 0x3ea, s9d0_D3e, e694_D3e);
    DialogTemplate_AddControl(&w, 0, 5, 5, 0x16, 0xd, -1, s9e4_D3e, s9dc_D3e);
    DialogTemplate_AddControl(&w, 0, 5, 0x18, 0x19, 0xd, -1, s9f4_D3e, s9ec_D3e);
    DialogTemplate_AddControl(&w, 0, 5, 0x2c, 0x16, 0xd, -1, sa04_D3e, s9fc_D3e);
    return t;
}
// 5B2720 D3DSelect_FillLists: Unused. Fills the lists of the dialog with drivers, devices and screen modes.
void __fastcall D3DSelect_FillLists(void *dlg, Drv_D3e **ppDrv, Dev_D3e **ppDev, Mode_D3e **ppMode, int bWin)
{
    if (ppDrv == 0 || ppDev == 0 || ppMode == 0) return;
    if (*ppDrv == 0) *ppDrv = D3DEnum_GetFirstDriver();
    if (*ppDev == 0) *ppDev = (*ppDrv)->devs;
    SendDlgItemMessageA(dlg, 1000, 0x14b, 0, 0);
    SendDlgItemMessageA(dlg, 1001, 0x14b, 0, 0);
    SendDlgItemMessageA(dlg, 1002, 0x14b, 0, 0);
    for (Drv_D3e *d = D3DEnum_GetFirstDriver(); d; d = d->next) {
        int i = SendDlgItemMessageA(dlg, 1000, 0x143, 0, (long)d->name);
        SendDlgItemMessageA(dlg, 1000, 0x151, i, (long)d);
        if (d == *ppDrv) SendDlgItemMessageA(dlg, 1000, 0x14e, i, 0);
    }
    for (Dev_D3e *v = (*ppDrv)->devs; v; v = v->next) {
        int i = SendDlgItemMessageA(dlg, 1001, 0x143, 0, (long)v->name);
        SendDlgItemMessageA(dlg, 1001, 0x151, i, (long)v);
        if (v == *ppDev) SendDlgItemMessageA(dlg, 1001, 0x14e, i, 0);
    }
    if (((*ppDrv)->caps2 & 0x80000) && (*ppDev)->canWindow) {
        int i = SendDlgItemMessageA(dlg, 1002, 0x143, 0, (long)sa0c_D3e);
        SendDlgItemMessageA(dlg, 1002, 0x151, i, 0);
        if (bWin) SendDlgItemMessageA(dlg, 1002, 0x14e, i, 0);
    }
    for (Mode_D3e *m = (*ppDev)->modes; m; m = m->next) {
        int i = SendDlgItemMessageA(dlg, 1002, 0x143, 0, (long)m->name);
        SendDlgItemMessageA(dlg, 1002, 0x151, i, (long)m);
        if (!bWin && m == *ppMode) SendDlgItemMessageA(dlg, 1002, 0x14e, i, 0);
    }
}
// 5B2910 D3DSelect_DialogProc: Unused. Window procedure of the dialog for the choice of the Direct3D driver.
int __stdcall D3DSelect_DialogProc(void *dlg, unsigned msg, unsigned wp, long lp)
{
    if (msg == 0x110) {
        g_newDrv_D3e = g_oldDrv_D3e = g_drv_D3e;
        g_newDev_D3e = g_oldDev_D3e = g_newDrv_D3e->dev;
        g_newMode_D3e = g_oldMode_D3e = g_newDev_D3e->mode;
        g_newWin_D3e = g_oldWin_D3e = g_newDev_D3e->bWindowed;
        D3DSelect_FillLists(dlg, &g_oldDrv_D3e, &g_oldDev_D3e, &g_oldMode_D3e, g_oldWin_D3e);
        return 1;
    }
    if (msg == 0x111) {
        if ((unsigned short)wp == 1) {
            if (g_oldDrv_D3e == g_newDrv_D3e && g_oldDev_D3e == g_newDev_D3e && g_oldMode_D3e == g_newMode_D3e && g_oldWin_D3e == g_newWin_D3e) {
                EndDialog(dlg, 2);
                return 1;
            }
            g_drv_D3e = g_newDrv_D3e;
            g_drv_D3e->dev = g_newDev_D3e;
            g_drv_D3e->dev->mode = g_newMode_D3e;
            g_drv_D3e->dev->bWindowed = g_newWin_D3e;
            EndDialog(dlg, 1);
            return 1;
        } else if ((unsigned short)wp == 2) {
            EndDialog(dlg, 2);
            return 1;
        } else if ((short)(wp >> 16) == 9) {
            int i = SendMessageA((void *)lp, 0x147, 0, 0);
            int d = SendMessageA((void *)lp, 0x150, i, 0);
            if (i == -1) return 1;
            switch ((unsigned short)wp) {
            case 1000:
                if (d && d != (int)g_newDrv_D3e) {
                    g_newDrv_D3e = (Drv_D3e *)d;
                    g_newDev_D3e = g_newDrv_D3e->dev;
                    g_newMode_D3e = g_newDev_D3e->mode;
                    g_newWin_D3e = g_newDev_D3e->bWindowed;
                }
                break;
            case 1001:
                if (d && d != (int)g_newDev_D3e) {
                    g_newDev_D3e = (Dev_D3e *)d;
                    g_newMode_D3e = g_newDev_D3e->mode;
                    g_newWin_D3e = g_newDev_D3e->bWindowed;
                }
                break;
            case 1002:
                if (d) { g_newMode_D3e = (Mode_D3e *)d; g_newWin_D3e = 0; }
                else g_newWin_D3e = 1;
                break;
            }
            D3DSelect_FillLists(dlg, &g_newDrv_D3e, &g_newDev_D3e, &g_newMode_D3e, g_newWin_D3e);
            return 1;
        }
    }
    return 0;
}
