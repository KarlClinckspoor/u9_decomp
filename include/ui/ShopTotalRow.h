#pragma once
/* ShopTotalRow : BookElement : DoublyLinkedListNode (menu widget: gold totals) */
struct Rc_00742BC8 { int l, t, r, b; };
struct Own_00742BC8;
struct Ev_00742BC8 { int type; };
struct Item_00742EA0 { char _p[0x2c]; int f2c; int f30; };
struct S_00742EA0 {
    int a, b, c, d;
    S_00742EA0(int x) { a = x; d = 0; }
    ~S_00742EA0();
#ifdef U9_JP
    void SetPosition(int x, int y) { b = x; c = y; }
#endif
    void DrawText_5C5C00(const char *, int);
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_00742EA0 { int GetTextWidth(const char *); char _p[12]; };
struct Obj615c00 { ~Obj615c00(); char *GetText(); };
Obj615c00 *__fastcall MiscText_Get(int, const char *);
extern Font_00742EA0 *g_fonts_00742EA0;
extern int g_nfonts_00742EA0;
extern char g_s0_00742EA0[], g_s1_00742EA0[], g_tv_00742EA0[], g_tc_00742EA0[], g_ag_00742EA0[];
extern "C" int sprintf(char *, const char *, ...);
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
    Own_00742BC8 *f0c;
    Rc_00742BC8 rc;
    int f20;
};
class ShopTotalRow : public BookElement {
public:
    virtual ~ShopTotalRow();
    virtual void vf010();
    virtual int GetType();
    Item_00742EA0 *items[100];      /* 0x24 .. 0x1b4 */
    int f1b4;                       /* item count */
    int f1b8;                       /* buying flag */
    int f1bc;                       /* available gold */
};
