#pragma once
struct Rc_00742BC8 { int l, t, r, b; };
struct Own_00742BC8 { char pad[0x2c]; Rc_00742BC8 rc; };
struct Ev_00742BC8 { int type; };
struct BMgr { int LoadFrame(int, int); };
struct ObjG { void DrawSprite(int, int, int); };
struct Mgr_00742D90 { unsigned GetSpellIconShape(int); };
struct S_00742D90 {
    int a, b, c, d;
    S_00742D90(int x) { a = x; b = 0; c = 0; d = 0; }
    ~S_00742D90();
    void DrawText_5C5C00(const char *, int);
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_00742D90 { int GetTextWidth(const char *); char _p[12]; };
struct Obj615c00 {
    char *p0;
    char _p[0xa8];
    ~Obj615c00();
    char *GetText();
};
Obj615c00 * __fastcall MiscText_Get(int, const char *);
struct Strm_00742C30 {
    int f0; char _p1[0x1c - 4]; int f1c; char _p2[0x50 - 0x20];
    Strm_00742C30();
    ~Strm_00742C30();
    void Paginate(void *, int *, int, int);
    void Rewind();
    void DrawPage(int);
};
struct R_00742CF8 { int l, t, r, b; unsigned char c0, c1, c2; };
struct P_00742CF8 { int mode; R_00742CF8 *r; P_00742CF8(R_00742CF8 *, int); };
extern BMgr *g_ActiveBitmapFlx_0084F7F4;
extern ObjG *g_objG;
extern Mgr_00742D90 *g_Mgr_00742D90;
extern Font_00742D90 *g_fonts_00742D90;
extern int g_nfonts_00742D90;
extern const char *g_sA_00742D90[];
extern const char *g_sB_00742D90[];
extern char g_buf_00742D90[];
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
void operator delete(void *);
class BookElement {
public:
    BookElement(Own_00742BC8 *o, int id) : f4(0), f8(0), f0c(o) { rc = o->rc; f20 = id; }
    virtual ~BookElement();
    virtual int vf004(Ev_00742BC8 *, int, int);
    virtual int vf008(int);
    virtual int vf00C(int);
    virtual void vf010();
    virtual int GetType();
    virtual int vf018(unsigned);
    int f4, f8;
    Own_00742BC8 *f0c;
    Rc_00742BC8 rc;
    int f20;
};
class BookRitualEntry : public BookElement {
public:
    BookRitualEntry(Own_00742BC8 *o, int id, int p);
    virtual ~BookRitualEntry();
    virtual void vf010();
    virtual int GetType();
    int f24;
};
