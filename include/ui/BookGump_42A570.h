#pragma once
/* 42A570: open page `page` of the book window (journal, spell book, shop); widgets 742D18 (text), 742E30 (link), 742E10 (quit), 742D90 (item) */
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
    int width(const char *s) { return Font_GetTextWidth(s); }
#else
    int width(const char *s) { return (a < g_nfonts_O5c ? g_fonts_O5c + a : g_fonts_O5c)->GetTextWidth(s); }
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
