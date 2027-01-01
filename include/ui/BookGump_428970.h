#pragma once
/* 428970 (O8f): SELF-CONTAINED copy of cls/O5c_42A570.h (same class names: never include both in one file) with S_O5c::ctr added,
   plus the widgets 742DF0 (slider), 742DD0 (radio button), 742DB0 (check box) */
extern "C" { unsigned strlen(const char *); char *strcpy(char *, const char *); int sprintf(char *, const char *, ...); }
#pragma intrinsic(strlen, strcpy)
void *__cdecl operator new(unsigned);
void __cdecl operator delete(void *);
struct Rc_O5c { int l, t, r, b; Rc_O5c() {} Rc_O5c(int a, int b_, int c, int d) { r = c; t = b_; l = a; b = d; } };
class Win_O5c;
struct Ev_O5c { int type; };
class E0C_O5c { public: E0C_O5c(int a, int b) { x = a; y = b; } virtual ~E0C_O5c(); int x, y; };
class BC8_O5c : public E0C_O5c {
public:
    BC8_O5c(Win_O5c *o, int id);
    virtual ~BC8_O5c();
    virtual int vf004(Ev_O5c *, int, int);
    virtual int vf008(int);
    virtual int vf00C(int);
    virtual void vf010();
    virtual int vf014();
    virtual int vf018(unsigned);
    Win_O5c *f0c;
    Rc_O5c rc;
    int f20;
};
#ifdef U9_JP          // one fixed font: the width no longer depends on the number of the font
int __fastcall Font_GetTextWidth(const char *);
#endif
struct Font_O5c { int GetTextWidth(const char *); char _p[12]; };
extern Font_O5c *g_fonts_O5c;
extern int g_nfonts_O5c;
struct S_O5c {
    int a, b, c, d;
    S_O5c(int x, int y, int z) { a = x; b = y; c = z; d = 0; }
    ~S_O5c();
#ifdef U9_JP
    int ctr(const char *s) { return 0x80 - width(s) / 2; } int width(const char *s) { return Font_GetTextWidth(s); }
#else
    int ctr(const char *s) { return 0x80 - width(s) / 2; } int width(const char *s) { return (a < g_nfonts_O5c ? g_fonts_O5c + a : g_fonts_O5c)->GetTextWidth(s); }
#endif
};
struct List_O5c { void PushFront(BC8_O5c *); void DeleteAll(); };
struct Txt_O5c { char *p0; char _p[0xa8]; ~Txt_O5c(); char *GetText(); };
inline void kill_O5c(Txt_O5c *o) { if (o) delete o; }
Txt_O5c *__fastcall MiscText_Get(int, const char *);
char *Game_GetVersionText();
struct Npc_O5c { int KnowsSpell(int); };
extern Npc_O5c *g_Npc_O5c;
extern char *g_names_O5c[];
extern char s_b6c_O5c[], s_b74_O5c[], s_b80_O5c[], s_b88_O5c[], s_b90_O5c[], s_b98_O5c[], s_ba0_O5c[], s_ba8_O5c[], s_bac_O5c[], s_bb8_O5c[], s_bc0_O5c[], s_bc8_O5c[], s_bd8_O5c[];
extern char s_be4_O5c[], s_bf0_O5c[], s_bfc_O5c[], s_c08_O5c[];
class Win_O5c {
public:
    void GoToPage(int, int);
    void BuildVitalsPage(); void BuildHistoryPages(); void BuildBestiaryPages(); void BuildDiaryPages(); void BuildTextPages(int); void BuildSavePages();
    void BuildCreditsPages(); void BuildQuotesPages(); void BuildSpellPages(); void BuildGlossaryPages(); void BuildReagentPages(); void BuildMoongatePages(); void BuildOptionsPages();
    void BuildBuyPage(int); void BuildSellPage(int);
    char _p0[0x2c];
    const Rc_O5c &frame() const { return rc; }
    Rc_O5c rc;
    char _p1[0x70 - 0x3c];
    int f70;
    char _p2[0x7c - 0x74];
    int f7c;
    char _p3[0x124 - 0x80];
    int f124, f128;
    char _p4[0x13c - 0x12c];
    int f13c, f140;
    char _p5[0x168 - 0x144];
    List_O5c l168;
    char _p6[0x19c - 0x169];
    int f19c;
};
inline BC8_O5c::BC8_O5c(Win_O5c *o, int id) : E0C_O5c(0, 0) { f0c = o; rc = o->frame(); f20 = id; }
class D18_O5c : public BC8_O5c {
public:
    D18_O5c(Win_O5c *o, int id, int x, int y, const char *s, int z) : BC8_O5c(o, id) {
        f28 = z;
        f24 = (char *)operator new(strlen(s) + 1);
        strcpy(f24, s);
        rc.l = x; rc.r = x; rc.t = y; rc.b = y;
    }
    virtual ~D18_O5c();
    virtual void vf010();
    virtual int vf014();
    char *f24;
    int f28;
};
class E30_O5c : public BC8_O5c {
public:
    E30_O5c(Win_O5c *o, int id, Rc_O5c r, int a, int b) : BC8_O5c(o, id) { rc = r; f24 = a; f28 = b; }
    virtual ~E30_O5c();
    virtual int vf004(Ev_O5c *, int, int);
    virtual int vf014();
    int f24, f28;
};
class E10_O5c : public BC8_O5c {
public:
    E10_O5c(Win_O5c *o, int id, Rc_O5c r) : BC8_O5c(o, id) { rc = r; }
    virtual ~E10_O5c();
    virtual int vf004(Ev_O5c *, int, int);
    virtual int vf014();
};
class D90_O5c : public BC8_O5c {
public:
    D90_O5c(Win_O5c *, int, int);
    virtual ~D90_O5c();
    int f24;
};

class DF0_O8f : public BC8_O5c {
public:
    DF0_O8f(Win_O5c *o, int id, int y, float *p, int mode) : BC8_O5c(o, id) {
        f2c = mode;
        f24 = p;
        f28 = *p;
        rc.l = 0x34; rc.r = 0xcf; rc.t = y + 7; rc.b = y + 0x16;
    }
    virtual ~DF0_O8f();
    virtual int vf004(Ev_O5c *, int, int);
    virtual void vf010();
    virtual int vf014();
    float *f24;
    float f28;
    int f2c;
};
class DD0_O8f : public BC8_O5c {
public:
    DD0_O8f(Win_O5c *o, int id, int x, int y, int *p, int v) : BC8_O5c(o, id) {
        f24 = p;
        f28 = v;
        rc.l = x; rc.r = x + 0x20; rc.t = y; rc.b = y + 0x20;
        f2c = *p == v;
    }
    virtual ~DD0_O8f();
    virtual int vf004(Ev_O5c *, int, int);
    virtual void vf010();
    virtual int vf014();
    int *f24;
    int f28, f2c;
};
class DB0_O8f : public BC8_O5c {
public:
    DB0_O8f(Win_O5c *o, int id, int x, int y, int *p) : BC8_O5c(o, id) {
        f24 = p;
        rc.l = x; rc.r = x + 0x20; rc.t = y; rc.b = y + 0x20;
    }
    virtual ~DB0_O8f();
    virtual int vf004(Ev_O5c *, int, int);
    virtual void vf010();
    virtual int vf014();
    int *f24;
};
extern char s_a38_O8f[], s_a4c_O8f[], s_a64_O8f[], s_a6c_O8f[], s_a74_O8f[], s_a78_O8f[], s_a94_O8f[], s_a9c_O8f[], s_aa4_O8f[], s_aac_O8f[], s_abc_O8f[];
extern char s_ac4_O8f[], s_ad0_O8f[], s_adc_O8f[], s_aec_O8f[], s_afc_O8f[], s_b14_O8f[], s_b1c_O8f[], s_b2c_O8f[], s_b3c_O8f[], s_b4c_O8f[], s_b5c_O8f[];
