#pragma once
struct Pt_00742E60 { long x, y; Pt_00742E60(long a, long b) { x = a; y = b; } };
extern "C" unsigned char (__stdcall *g_PtInRect)(const void *, Pt_00742E60);
struct BMgr { int LoadFrame(int, int); };
struct ObjG { void DrawSprite(int, int, int); };
struct Rc_00742BC8 { int l, t, r, b; };
struct Own_00742E60 { char _p[0x6c]; int f6c; };
struct Ev_00742BC8 { int type; };
struct S_00742E60 {
    int a, b, c, d;
    S_00742E60(int x) { a = x; d = 0; }
    ~S_00742E60();
#ifdef U9_JP
    void SetPosition(int x, int y) { b = x; c = y; }
#endif
    void DrawText_5C5C00(const char *, int);
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_00742E60 { int GetTextWidth(const char *); char _p[12]; };
extern BMgr *g_ActiveBitmapFlx_0084F7F4;
extern ObjG *g_objG;
extern Font_00742E60 *g_fonts_00742E60;
extern int g_nfonts_00742E60;
extern char g_s0_00742E60[], g_s1_00742E60[], g_s2_00742E60[], g_s3_00742E60[];
extern "C" int sprintf(char *, const char *, ...);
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
    Own_00742E60 *f0c;
    Rc_00742BC8 rc;
    int f20;
};
class ShopItemRow : public BookElement {
public:
    virtual ~ShopItemRow();
    virtual int vf004(Ev_00742BC8 *, int, int);
    virtual void vf010();
    virtual int GetType();
    int f24, f28, f2c, f30, f34;
    char *f38;
};
