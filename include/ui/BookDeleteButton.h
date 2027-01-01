#pragma once
struct Pt_00742D50 { long x, y; Pt_00742D50(long a, long b) { x = a; y = b; } };
extern "C" unsigned char (__stdcall *g_PtInRect)(const void *, Pt_00742D50);
struct BMgr { int LoadFrame(int, int); };
struct ObjG { void DrawSprite(int, int, int); };
struct Rc_00742BC8 { int l, t, r, b; };
struct Dlg_00742D50 { char _a[0x4c]; char f4c; char _b[0xcc - 0x4d]; Dlg_00742D50(void *, char *, int, int, int); };
struct Own_00742D50 { char _p[0x134]; int f134; char _q[0x1b0 - 0x138]; Dlg_00742D50 *f1b0; };
struct Ev_00742BC8 { int type; };
struct S_00742D50 {
    int a, b, c, d;
    S_00742D50(int x) { a = x; b = 0; c = 0; d = 0; }
    ~S_00742D50();
#ifdef U9_JP
    void SetPosition(int x, int y) { b = x; c = y; }
#endif
    void DrawText_5C5C00(const char *, int);
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_00742D50 { int GetTextWidth(const char *); char _p[12]; };
struct Obj615c00 {
    char *p0;
    char _p[0xa8];
    ~Obj615c00();
    char *GetText();
};
Obj615c00 * __fastcall MiscText_Get(int, const char *);
struct Mgr_ADP_00742D50 { void *GetRoot(); };
extern Mgr_ADP_00742D50 *g_Mgr_ADP_00742D50;
extern BMgr *g_ActiveBitmapFlx_0084F7F4;
extern ObjG *g_objG;
extern Font_00742D50 *g_fonts_00742E60;
extern int g_nfonts_00742E60;
extern int g_83d390;
extern char g_txt_839050[];
extern char g_strDelete[], g_strAreYouSure[];
void operator delete(void *);
class BookElement {
public:
    virtual ~BookElement();
    virtual int vf004(Ev_00742BC8 *, int, int);
    virtual int vf008(int);
    virtual int vf00C(int);
    virtual void vf010();
    virtual int GetType();
    virtual int vf018(unsigned);
    int f4, f8;
    Own_00742D50 *f0c;
    Rc_00742BC8 rc;
    int f20;
};
class BookDeleteButton : public BookElement {
public:
    virtual ~BookDeleteButton();
    virtual int vf004(Ev_00742BC8 *, int, int);
    virtual void vf010();
    virtual int GetType();
    int f24;
};
