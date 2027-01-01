
/* 42C830: shop window (O1k_shop.h with the argument order of 742E60 corrected: frame before the name)
   shop window (buy and sell pages); widgets 742D18 (text), 742E60 (goods line), 742E80 (scroll arrow), 742EA0 (totals) */
extern "C" { unsigned strlen(const char *); char *strcpy(char *, const char *); char *__cdecl strncpy(char *, const char *, unsigned); }
#pragma intrinsic(strlen, strcpy)
void *__cdecl operator new(unsigned);
void __cdecl operator delete(void *);
struct Rc_O5s { int l, t, r, b; };
struct Own_O5s { char pad[0x2c]; Rc_O5s rc; };
struct Ev_O5s { int type; };
class E0C_O5s { public: E0C_O5s(int a, int b) { x = a; y = b; } virtual ~E0C_O5s(); int x, y; };
class BC8_O5s : public E0C_O5s {
public:
    BC8_O5s(Own_O5s *o, int id) : E0C_O5s(0, 0) { f0c = o; rc = o->rc; f20 = id; }
    virtual ~BC8_O5s();
    virtual int vf004(Ev_O5s *, int, int);
    virtual int vf008(int);
    virtual int vf00C(int);
    virtual void vf010();
    virtual int vf014();
    virtual int vf018(unsigned);
    Own_O5s *f0c;
    Rc_O5s rc;
    int f20;
};
class D18_O5s : public BC8_O5s {
public:
    D18_O5s(Own_O5s *o, int id, int x, int y, const char *s, int z) : BC8_O5s(o, id) {
        f28 = z;
        f24 = (char *)operator new(strlen(s) + 1);
        strcpy(f24, s);
        rc.l = x; rc.r = x; rc.t = y; rc.b = y;
    }
    virtual ~D18_O5s();
    virtual void vf010();
    virtual int vf014();
    char *f24;
    int f28;
};
class E60_O5s : public BC8_O5s {
public:
    E60_O5s(Own_O5s *o, int y, int frame, const char *s, int id, int price, int max) : BC8_O5s(o, 0) {
        rc.l = 0; rc.t = y; rc.r = 0xff; rc.b = y + 0x1f;
        f24 = id; f28 = frame; f2c = price; f30 = 0; f34 = max;
        f38 = (char *)operator new(strlen(s) + 1);
        strcpy(f38, s);
    }
    virtual ~E60_O5s();
    virtual int vf004(Ev_O5s *, int, int);
    virtual void vf010();
    virtual int vf014();
    int f24, f28, f2c, f30, f34;
    char *f38;
};
class E80_O5s : public BC8_O5s {
public:
    E80_O5s(Own_O5s *o, int x, int y, int up) : BC8_O5s(o, 0) {
        f1b8 = up;
        rc.l = x; rc.t = y; rc.r = x + 8; rc.b = y + 0xc;
        f1b4 = 0;
    }
    virtual ~E80_O5s();
    virtual int vf004(Ev_O5s *, int, int);
    virtual void vf010();
    virtual int vf014();
    void add(E60_O5s *p) { items[f1b4] = p; f1b4++; }
    E60_O5s *items[100];
    int f1b4, f1b8;
};
int __fastcall Gold_GetAvatarAmount_4AD2F0_5();
class EA0_O5s : public BC8_O5s {
public:
    EA0_O5s(Own_O5s *o, int y, int buy) : BC8_O5s(o, 0) {
        f1b8 = buy;
        rc.l = 0; rc.t = y; rc.r = 0xff; rc.b = y + 0x10;
        f1b4 = 0;
        f1bc = Gold_GetAvatarAmount_4AD2F0_5();
    }
    virtual ~EA0_O5s();
    virtual void vf010();
    virtual int vf014();
    void add(E60_O5s *p) { items[f1b4] = p; f1b4++; }
    E60_O5s *items[100];
    int f1b4, f1b8, f1bc;
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_O5s { int GetTextWidth(const char *); char _p[12]; };
extern Font_O5s *g_fonts_O5s;
extern int g_nfonts_O5s;
struct S_O5s {
    int a, b, c, d;
    S_O5s(int x, int y, int z) { a = x; b = y; c = z; d = 0; }
    ~S_O5s();
#ifdef U9_JP
    int width(const char *s) { return Font_GetTextWidth(s); }
#else
    int width(const char *s) { return (a < g_nfonts_O5s ? g_fonts_O5s + a : g_fonts_O5s)->GetTextWidth(s); }
#endif
};
struct List_O5s { void PushFront(BC8_O5s *); };
struct Txt_O5s { char *p0; char _p[0xa8]; ~Txt_O5s(); char *GetText(); };
Txt_O5s *__fastcall MiscText_Get_616120(int, const char *);
char *__fastcall Books_GetText_42E560_7(int);
struct Shp_O5s { char GetInventoryPicture(unsigned short, unsigned short *); };
extern Shp_O5s *g_ae7c84_O5s;
extern char s_item_O5s[], s_cost_O5s[], s_amt_O5s[], s_item2_O5s[], s_value_O5s[], s_amt2_O5s[];
struct Rec12 { int a, b, id; };
extern Rec12 *g_Recs;
struct ElemSlot {
    int v;
    void Release(int);
    int *acquire(int);
    ElemSlot() { v = 0; }
    void set(int id) { Release(v); v = (int)acquire(id); }
    ~ElemSlot() { Release(v); v = 0; }
};
struct Obj;
struct Holder { Obj *Find(); };
extern Holder *g_NpcTable;
void __fastcall Inventory_ListItemTypes(int **, int *);
class Win_O5s {
public:
    void BuildBuyPage(int);
    void BuildSellPage(int);
    char _p0[0x13c];
    int f13c, f140;
    char _p1[0x168 - 0x144];
    List_O5s l168;
};
