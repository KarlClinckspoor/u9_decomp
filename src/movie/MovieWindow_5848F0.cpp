// vc5flags: /Od /Ox /Gy
#ifdef U9_JP
#define MB_PAGE 1       /* CP_OEMCP: the Japanese version converts from the code page of the console */
#else
#define MB_PAGE 0       /* CP_ACP */
#endif
#include "movie/MovieWindow_5848F0.h"
#include "math/Quat_583E30.h"

/* Pk_V119a: fun_005848f0 (V119a_sonnet) */
// 5848F0 MovieWindow::Start: Puts the game's renderer to sleep, switches the screen to 640 x 480 and starts the movie; on any failure shows an error and closes.
#if U9_VER >= 118
void Mov_583E30::Start_5848F0()
{
    DDraw_5848F0 *dd;
    Desc_5848F0 desc;
    m_c0 = 0;
    if (g_Mgr_583E30 && g_Mgr_583E30->fbc && g_Mgr_583E30->fbc->f4)
        g_Mgr_583E30->fbc->f4->yD0();
    m_b4 = 0;
    if (DirectDrawCreate(0, &dd, 0) >= 0) {
        if (dd->SetCooperativeLevel(g_Mgr_583E30->hwnd, 0x13) >= 0) {
            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            if (dd->GetDisplayMode(&desc) >= 0) {
                m_b8 = desc.dwRGBBitCount;
                DD_5848F0 = dd;
                if (DD_5848F0) {
                    if (DD_5848F0->SetDisplayMode(640, 480, m_b8) < 0) {
                        MessageBoxA(0, "Couldn't set display mode to 640x480 for movie!", "Ultima IX Error!", 0x30);
                        DD_5848F0->SetCooperativeLevel(g_Mgr_583E30->hwnd, 8);
                        m_b4 = 0;
                        Stop_584E40();
                        return;
                    }
                    if (PlayFile(m_bc)) {
                        g_AEA244_583E30 = 1;
                        return;
                    }
                } else
                    MessageBoxA(0, "DirectDraw surface went away while trying to play movie!", "Ultima IX Error!", 0x30);
            } else
                MessageBoxA(0, "Couldn't get display mode", "DirectDraw Error", 0x30);
        } else
            MessageBoxA(0, "Couldn't set CooperativeLevel", "DirectDraw Error", 0x30);
    } else
        MessageBoxA(0, "Couldn't create DirectDraw Surface for movie!", "Ultima IX Error!", 0x30);
    Stop_584E40();
}
#else
// 1.07: no error messages; the movie is started even if the screen could not be switched.
void Mov_583E30::Start_5848F0()
{
    DDraw_5848F0 *dd;
    Desc_5848F0 desc;
    m_c0 = 0;
    if (g_Mgr_583E30 && g_Mgr_583E30->fbc && g_Mgr_583E30->fbc->f4)
        g_Mgr_583E30->fbc->f4->yD0();
    m_b4 = 0;
    if (DirectDrawCreate(0, &dd, 0) == 0) {
        if (dd->SetCooperativeLevel(g_Mgr_583E30->hwnd, 0x13) == 0) {
            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(desc);
            if (dd->GetDisplayMode(&desc) == 0) {
                m_b8 = desc.dwRGBBitCount;
                DD_5848F0 = dd;
            }
        }
    }
    if (DD_5848F0) {
        if (DD_5848F0->SetDisplayMode(640, 480, m_b8)) {
            DD_5848F0->SetCooperativeLevel(g_Mgr_583E30->hwnd, 8);
            m_b4 = 0;
        }
    }
    PlayFile(m_bc);
    g_AEA244_583E30 = 1;
}
#endif

/* fun_00584a70 (promote_one) */
extern "C" int (__stdcall *g_MessageBoxA_7403F8)(int, const char *, const char *, unsigned);   // IAT slot 0x7403F8
#define MessageBoxA g_MessageBoxA_7403F8
extern "C" char *__cdecl strcpy(char *, const char *);
extern "C" char *__cdecl strcat(char *, const char *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strcpy, strcat, strlen)
struct Options; extern Options g_opt;   // 0x98F538
#if U9_VER >= 118
#define g_Dir_583E30 ((char *)&g_opt + 0x1918)   // 0x990E50 (inside g_opt)
#elif U9_VER >= 107
#define g_Dir_583E30 ((char *)&g_opt + 0x1620)   // 1.07: Options is smaller
#else
#define g_Dir_583E30 ((char *)&g_opt + 0x14f0)   // 1.05: four settings fewer again
#endif
extern const char *g_Names_583E30[];   // 0x795098
extern int g_Heights_583E30[];         // 0x7950D0
extern char fA_583E30[], fB_583E30[], fC_583E30[], fD_583E30[], fE_583E30[], fF_583E30[];
extern char tA_583E30[], tB_583E30[], tC_583E30[], tD_583E30[], tE_583E30[], tF_583E30[], tG_583E30[];
extern char g_Clsid_583E30[], g_Iid0_583E30[], g_Iid1_583E30[], g_Iid2_583E30[], g_Iid3_583E30[];
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
// 584A70 MovieWindow::PlayFile: Builds a DirectShow graph for one of the 13 movie files, places the picture in the middle of the screen and runs it; returns 1 on success.
#if U9_VER >= 118
char Mov_583E30::PlayFile(int idx)
{
    char errtext[0x100];
    char path[0x100];
    char msg[0x400];
    unsigned short wbuf[0x104];
    long hr;
    strcpy(path, g_Dir_583E30);
    if (path[strlen(path) - 1] != '\\')
        strcat(path, "\\");
    strcat(path, g_Names_583E30[idx]);
    MultiByteToWideChar(MB_PAGE, 0, path, -1, wbuf, 0x104);
    if (CoCreateInstance(g_Clsid_583E30, 0, 1, g_Iid0_583E30, (void **)&m_90) >= 0) {
    hr = m_90->QI(g_Iid1_583E30, (void **)&m_94);
    if (hr < 0) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fA_583E30, path, errtext);
        MessageBoxA(0, msg, tA_583E30, 0x30);
        return 0;
    }
    hr = m_90->QI(g_Iid2_583E30, (void **)&m_98);
    if (hr < 0) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fB_583E30, path, errtext);
        MessageBoxA(0, msg, tB_583E30, 0x30);
        return 0;
    }
    hr = m_90->QI(g_Iid3_583E30, (void **)&m_9c);
    if (hr < 0) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fC_583E30, path, errtext);
        MessageBoxA(0, msg, tC_583E30, 0x30);
        return 0;
    }
    hr = m_90->RenderFile(wbuf, 0);
    if (hr) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fD_583E30, path, errtext);
        MessageBoxA(0, msg, tD_583E30, 0x30);
        return 0;
    }
    m_9c->Owner(m_6c);
    m_9c->Style(0x46000000);
    m_98->Notify(m_6c, 0x40d, 0);
    if (!GetClientRect(m_6c, m_7c)) {
        MessageBoxA(0, "Can't get movie window size!", tG_583E30, 0x30);
        return 0;
    }
    hr = m_9c->Pos(0, 0xf0 - (g_Heights_583E30[idx] >> 1), 0x280, g_Heights_583E30[idx]);
    if (hr < 0) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fE_583E30, path, errtext);
        MessageBoxA(0, msg, tE_583E30, 0x30);
        return 0;
    }
    hr = m_94->Trigger_RunScript();
    if (hr < 0) {
        AMGetErrorTextA(hr, errtext, 0x100);
        sprintf(msg, fF_583E30, path, errtext);
        MessageBoxA(0, msg, tF_583E30, 0x30);
        return 0;
    }
    return 1;
    }
    sprintf(errtext, "Unable to create graphbuilder for movie %s", g_Names_583E30[idx]);
    MessageBoxA(0, errtext, "Playing Movie", 0x30);
    return 0;
}
#else
// 1.07: does not look at any result but the two of the builder and of RenderFile.
void Mov_583E30::PlayFile(int idx)
{
    char path[0x100];
    unsigned short wbuf[0x104];
    long hr;
    strcpy(path, g_Dir_583E30);
    if (path[strlen(path) - 1] != '\\')
        strcat(path, "\\");
    strcat(path, g_Names_583E30[idx]);
    MultiByteToWideChar(MB_PAGE, 0, path, -1, wbuf, 0x104);
    if (CoCreateInstance(g_Clsid_583E30, 0, 1, g_Iid0_583E30, (void **)&m_90) >= 0) {
        m_90->QI(g_Iid1_583E30, (void **)&m_94);
        m_90->QI(g_Iid2_583E30, (void **)&m_98);
        m_90->QI(g_Iid3_583E30, (void **)&m_9c);
        hr = m_90->RenderFile(wbuf, 0);
        m_9c->Owner(m_6c);
        m_9c->Style(0x46000000);
        m_98->Notify(m_6c, 0x40d, 0);
        GetClientRect(m_6c, m_7c);
        m_9c->Pos(0, 0xf0 - (g_Heights_583E30[idx] >> 1), 0x280, g_Heights_583E30[idx]);
        if (hr >= 0)
            m_94->Trigger_RunScript();
    }
}
#endif
