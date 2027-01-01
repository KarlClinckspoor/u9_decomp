#include "ui/BookGump_5D48E0.h"
#include "ui/BookGump_42A570.h"
#include "ui/BookGump_42A570_2.h"
#include "ui/BookGump_42BEA0.h"
#include "ui/BookGump_42C6A0.h"

inline Cfg_5D48E0 MkCfg_5D48E0(unsigned a) { return Cfg_5D48E0(a, ~a, 0); }
// 5D48E0 ScrollBar::ScrollBar: Constructor: two arrow buttons and the block, upright or level.
Sb_5D48E0::Sb_5D48E0(int id, int parent, int size, int p4, int p5, int p6, int vert, int dim)
    : Base_5D48E0(MkCfg_5D48E0(id | 0x40000), parent, 0x100000) {
    r2c = vert ? Rc4_5D48E0(0, 0, dim - 1, size) : Rc4_5D48E0(0, 0, size, dim - 1);
    int w, h;
    Btn_5D48E0 *a, *b;
    if (vert) {
        w = r2c.w() - 1;
        h = r2c.w() - 1;
        Rc4_5D48E0 rr(0, 0, w, h);
        a = new BtnA_5D48E0(1, (int)this, rr, g_pcol_5D4540[5]);
        b = new BtnB_5D48E0(2, (int)this, rr, g_pcol_5D4540[5]);
    } else {
        w = r2c.h() - 1;
        h = r2c.h() - 1;
        Rc4_5D48E0 rr(0, 0, w, h);
        a = new BtnC_5D48E0(1, (int)this, rr, g_pcol_5D4540[5]);
        b = new BtnD_5D48E0(2, (int)this, rr, g_pcol_5D4540[5]);
    }
    a->MoveTo_5C5100(0, 0);
    b->MoveTo_5C5100(r2c.r - w - 1, r2c.b - h);
    int len = size - (vert ? h - 1 : w - 1);
    f6c = (int)new Th_5D48E0((int)this, vert ? Rc4_5D48E0(0, h - 1, r2c.w() - 1, len) : Rc4_5D48E0(w - 1, 0, len, r2c.h() - 1), vert, p4);
    r2c.MoveTo(p5, p6);
}
static inline void Num(char *&p, int &v) { v = 0; while (*p >= '0' && *p <= '9') v = v * 10 + *p++ - '0'; }
// 42C830 BookGump::BuildBuyPage: Reads the price list of a trader from a book text and makes one row per item, at most 100.
void Win_O5s::BuildBuyPage(int page) {
    unsigned short frames[100];
    char *names[100];
    int ids[100];
    int prices[100];
#if U9_VER < 118
    char *title = 0;
#endif
    int n = 0;
    char *txt = Books_GetText_42E560_7(page);
    if (txt) {
        char *p = txt;
        while (*p) {
            if (*p == '#' && n < 100) {
                p++;
                ids[n] = 0;
                while (*p >= '0' && *p <= '9') ids[n] = ids[n] * 10 + *p++ - '0';
                g_ae7c84_O5s->GetInventoryPicture(ids[n], &frames[n]);
                while (*p && *p != '"') p++;
                int len = 0;
                for (char *c = p + 1; *c && *c != '"'; c++) len++;
                names[n] = new char[len + 1];
                strncpy(names[n], p + 1, len);
                names[n][len] = 0;
                p += len + 1;
                while (*p && *p != '$') p++;
                p++;
                Num(p, prices[n]);
                n++;
#if U9_VER >= 118   // 1.07 copies the title of the shop (and frees neither it nor the text)
            } else if (*p != '!') {
                int k = 0;
                for (char *c = p; *c && *c != '\n' && *c != '\r'; c++) k++;
                if (k) p += k;
            }
#else
            } else if (*p != '!' && !title) {
                int k = 0;
                for (char *c = p; *c && *c != '\n' && *c != '\r'; c++) k++;
                if (k) {
                    title = new char[k + 1];
                    strncpy(title, p, k);
                    title[k] = 0;
                    p += k;
                }
            }
#endif
            while (*p && *p != '\n' && *p != '\r') p++;
            while (*p == '\n' || *p == '\r') p++;
        }
    }
#if U9_VER >= 118
    operator delete(txt);
#endif
    S_O5s st(0xc, 0, 0);
    Txt_O5s *o = MiscText_Get_616120(0x5a, s_item_O5s);
    char *x = o->GetText();
    l168.PushFront(new D18_O5s((Own_O5s *)this, 0, 0x22, 0xf, x, 0xc));
    delete o;
    o = MiscText_Get_616120(0x5b, s_cost_O5s);
    x = o->GetText();
    l168.PushFront(new D18_O5s((Own_O5s *)this, 0, 0xc8 - st.width(x), 0xf, x, 0xc));
    delete o;
    o = MiscText_Get_616120(0x5c, s_amt_O5s);
    x = o->GetText();
    l168.PushFront(new D18_O5s((Own_O5s *)this, 0, 0x100 - st.width(x), 0xf, x, 0xc));
    delete o;
    int y = n * 0x21 + 0x11;
    if (n > 6) y = 0xdd;
    EA0_O5s *tot = new EA0_O5s((Own_O5s *)this, y, 1);
    E80_O5s *up = 0;
    E80_O5s *dn = 0;
    if (n > 6) {
        up = new E80_O5s((Own_O5s *)this, 0xc, 0xd6, 1);
        dn = new E80_O5s((Own_O5s *)this, 0xc, 0, 0);
    }
    for (int i = 0; i < n; i++) {
        E60_O5s *e = new E60_O5s((Own_O5s *)this, i * 0x21 + 0x10, frames[i], names[i], ids[i], prices[i], 9);
        tot->add(e);
        if (n > 6) {
            up->add(e);
            dn->add(e);
        }
        l168.PushFront(e);
        operator delete(names[i]);
    }
    l168.PushFront(tot);
    if (n > 6) {
        l168.PushFront(up);
        l168.PushFront(dn);
    }
    f140 = 0;
    f13c = 1;
}
#if U9_VER >= 118
#define LEAK_O5c(o) kill_O5c(o)
#else
#define LEAK_O5c(o)             // 1.07 never freed the texts of the first page of the spellbook
struct Book_427E10 { void BuildRitualPages(); };
#endif
#ifdef U9_JP
#define WIDTH_O5c(x) Font_GetTextWidth(x)
#else
#define WIDTH_O5c(x) st.width(x)
#endif
// 42A570 BookGump::GoToPage: Goes to a section and page and builds the elements of the section when it changes; page -1 is the last one.
void Win_O5c::GoToPage(int page, int sub) {
    Txt_O5c *o;
    char *x;
    char buf[4];
    if (f124 != page) {
        f124 = page;
        l168.DeleteAll();
        if (f70 == 0) {
            S_O5c st(0xb, 0, 0);
            switch (f124) {
            case 0: {
                f13c = 2; f7c = 0;
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(20, 195, 140, 210), 5, 0));
                o = MiscText_Get(17, s_b6c_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0x50 - WIDTH_O5c(x) / 2, 0xd0, x, 0xb));
#if U9_VER >= 118
                kill_O5c(o);
#else
                delete o;
#endif
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(20, 225, 140, 240), 6, 0));
                o = MiscText_Get(18, s_b74_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0x50 - WIDTH_O5c(x) / 2, 0xef, x, 0xb));
                kill_O5c(o);
                l168.PushFront(new E10_O5c(this, 0, Rc_O5c(0x9b, 0xc3, 0xeb, 0xd2)));
                o = MiscText_Get(19, s_b80_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0xc3 - WIDTH_O5c(x) / 2, 0xd0, x, 0xb));
                kill_O5c(o);
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(155, 225, 235, 240), 7, 0));
                o = MiscText_Get(20, s_b88_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0xc3 - WIDTH_O5c(x) / 2, 0xef, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x16, s_b90_O5c);
                x = o->GetText();
                sprintf(buf, x[0] <= 'M' ? s_b98_O5c : s_ba0_O5c, x[0]);
                l168.PushFront(new D18_O5c(this, 1, 0x3c, 0x50, buf, 0x11));
                l168.PushFront(new D18_O5c(this, 1, 0x6e, 0x50, x + 1, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x17, s_ba8_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x37, 0x69, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x18, s_bac_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x5a, 0x6e, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x19, s_bb8_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x46, 0x87, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x1a, s_bc0_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x46, 0x97, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x1b, s_bc8_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x46, 0xa7, x, 0xb));
                kill_O5c(o);
                o = MiscText_Get(0x1c, s_bd8_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x46, 0xb7, x, 0xb));
                kill_O5c(o);
                l168.PushFront(new E30_O5c(this, 1, Rc_O5c(45, 0x79, 185, 0x88), 1, 0));
                l168.PushFront(new E30_O5c(this, 1, Rc_O5c(45, 0x89, 185, 0x98), 2, 0));
                l168.PushFront(new E30_O5c(this, 1, Rc_O5c(45, 0x99, 185, 0xa8), 3, 0));
                l168.PushFront(new E30_O5c(this, 1, Rc_O5c(45, 0xa9, 185, 0xb8), 4, 0));
                l168.PushFront(new D18_O5c(this, 1, 0x88, 0x38, Game_GetVersionText(), 0xb));
                break; }
            case 1: BuildVitalsPage(); break;
            case 2: BuildHistoryPages(); break;
            case 3: BuildDiaryPages(); break;
            case 4: BuildBestiaryPages(); break;
            case 5: BuildOptionsPages(); break;
            case 6: BuildSavePages(); break;
            case 7: BuildCreditsPages(); break;
            case 8: BuildQuotesPages(); break;
            default: f13c = 2; f7c = 0; break;
            }
        } else if (f70 == 1) {
            S_O5c st(0xc, 0, 0);
            switch (f124) {
            case 0: {
                f13c = 2; f7c = 0;
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(60, 0x9e, 200, 0xb0), 3, 0));
                o = MiscText_Get(0x100, s_be4_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0x5a, 0xae, x, 0xc));
                LEAK_O5c(o);
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(60, 0xb1, 200, 0xc3), 4, 0));
                o = MiscText_Get(0x101, s_bf0_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0x5a, 0xc1, x, 0xc));
                LEAK_O5c(o);
                l168.PushFront(new E30_O5c(this, 0, Rc_O5c(60, 0xc4, 200, 0xd6), 5, 0));
                o = MiscText_Get(0xe4, s_bfc_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 0, 0x5a, 0xd4, x, 0xc));
                LEAK_O5c(o);
                for (int i = 0; i <= 8; i++) {
                    l168.PushFront(new E30_O5c(this, 1, Rc_O5c(60, (i + 2) * 16, 200, i * 16 + 0x32), 1, i * 2));
                    o = MiscText_Get(i ? i + 0x3c : 0xef, g_names_O5c[i]);
                    x = o->GetText();
                    l168.PushFront(new D18_O5c(this, 1, 0x50, i * 16 + 0x2f, x, 0xc));
                    kill_O5c(o);
                }
                l168.PushFront(new E30_O5c(this, 1, Rc_O5c(60, 190, 200, 208), 2, 0));
                o = MiscText_Get(258, s_c08_O5c);
                x = o->GetText();
                l168.PushFront(new D18_O5c(this, 1, 0x82 - st.width(x) / 2, 0xcd, x, 0xc));
                LEAK_O5c(o);
                break; }
            case 1: BuildSpellPages(); break;
            case 2: {
#if U9_VER >= 118
                int n = 0;
                for (int k = 0x89; k <= 0x91; k++)
                    if (g_Npc_O5c->KnowsSpell(k - 100)) l168.PushFront(new D90_O5c(this, n++, k));
                f7c = 0;
                f13c = (n + 1) & ~1;
#else
                ((Book_427E10 *)this)->BuildRitualPages();
#endif
                break; }
            case 3: BuildGlossaryPages(); break;
            case 4: BuildReagentPages(); break;
            case 5: BuildMoongatePages(); break;
            default: f13c = 2; f7c = 0; break;
            }
        } else if (f19c == 2) BuildBuyPage(f70 - 1);
        else if (f19c == 3) BuildSellPage(f70 - 1);
        else BuildTextPages(f70 - 1);
    }
    if (sub < 0) sub = (f13c - 1) & ~1;
    f128 = sub;
}

struct P8 { int a, b; };
#pragma intrinsic(memcpy)
// 42BEA0 BookGump::TurnPageForward: Turns to the next two pages or the next section with animation and sound.
void Cls_42BEA0::TurnPageForward()
{
    if (m128 + 2 >= m13c) {
        if (m124 + 1 < m138) {
            m12c = 1;
            Surface_754348 bm;
            char *src = *g_pal_42BEA0 ? *g_pal_42BEA0 + 4 : 0;
            memcpy(bm.pal, src, 0x400);
#if U9_VER >= 118
            if (g_g_42BEA0->m8)
                bm.Create_5E1410(0x100, 0x100, 0x10, 0, 0);
            else
                bm.Create_5E1410(0x100, 0x100, 8, 0, 1);
#else
            bm.Create_5E1410(0x100, 0x100, g_g_42BEA0->m8 ? 0x10 : 8, 0, 1);
#endif
            RenderPage(1, 0xe83, mb4, &bm);
            if (m184) {
                m134 = 1;
                m1b4 = 0;
                m198 = 0x1f6;
                g_a838fb0_42BEA0 = 0x1f6;
                g_f838fc0_42BEA0 = m1bc;
                if (m1bc < 3.0f)
                    m1bc = m1bc - g_k25_42BEA0;
                if (m184) {
                    int a;
                    if (m1c4 != 0xffff) {
                        switch (g_a838fb0_42BEA0) {
                        case 0x1f5: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1c9, 0, &a); break;
                        case 0x1f6:
                        case 0x1f7: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1ca, 0, &a); break;
                        }
                    }
                    m184->PlayAnimation(&g_a838fb0_42BEA0);
                }
            }
            GoToPage(m124 + 1, 0);
        }
    } else {
        m12c = 1;
        Surface_754348 bm;
        char *src = *g_pal_42BEA0 ? *g_pal_42BEA0 + 4 : 0;
        memcpy(bm.pal, src, 0x400);
#if U9_VER >= 118
        if (g_g_42BEA0->m8)
            bm.Create_5E1410(0x100, 0x100, 0x10, 0, 0);
        else
            bm.Create_5E1410(0x100, 0x100, 8, 0, 1);
#else
        bm.Create_5E1410(0x100, 0x100, g_g_42BEA0->m8 ? 0x10 : 8, 0, 1);
#endif
        RenderPage(1, 0xe83, mb4, &bm);
        if (m184) {
            m134 = 1;
            m1b4 = 0;
            m198 = 0x1f6;
            g_a838fb0_42BEA0 = 0x1f6;
            g_f838fc0_42BEA0 = m1bc;
            if (m1bc < 3.0f)
                m1bc = m1bc - g_k25_42BEA0;
            if (m184) {
                int a;
                if (m1c4 != 0xffff) {
                    switch (g_a838fb0_42BEA0) {
                    case 0x1f5: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1c9, 0, &a); break;
                    case 0x1f6:
                    case 0x1f7: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1ca, 0, &a); break;
                    }
                }
                m184->PlayAnimation(&g_a838fb0_42BEA0);
            }
        }
        GoToPage(m124, m128 + 2);
    }
    if (m12c == 1) {
        m130 = 1;
        int *q = &m90;
        m1b4 = 0;
        int *p = q;
        for (int i = 2; i; i--) {
            if (*p) {
                RestoreTexture(m84, mc4, p[5]);
                g_bm_42BEA0->FreeMemoryBitmap(PrC_42BEA0(p[5], 0));
                operator delete((void *)*p);
            }
            p++;
        }
        m90 = m88; m94 = m8c; m8c = 0; m88 = 0; ma4[0] = m9c; ma4[1] = ma0; ma0 = 0; m9c = 0;
    }
}
// 42C2A0 BookGump::TurnPageBack: Turns to the two pages before or the end of the section before with animation and sound.
void Cls_42BEA0::TurnPageBack()
{
    if (m128 < 2) {
        if (m124 > 0) {
            m12c = -1;
            Surface_754348 bm;
            char *src = *g_pal_42BEA0 ? *g_pal_42BEA0 + 4 : 0;
            memcpy(bm.pal, src, 0x400);
#if U9_VER >= 118
            if (g_g_42BEA0->m8)
                bm.Create_5E1410(0x100, 0x100, 0x10, 0, 0);
            else
                bm.Create_5E1410(0x100, 0x100, 8, 0, 1);
#else
            bm.Create_5E1410(0x100, 0x100, g_g_42BEA0->m8 ? 0x10 : 8, 0, 1);
#endif
            RenderPage(0, 0xe73, mb0, &bm);
            if (m184) {
                m134 = 1;
                m1b4 = 0;
                m198 = 0x1f7;
                g_a838fb0_42BEA0 = 0x1f7;
                g_f838fc0_42BEA0 = m1bc;
                if (m1bc < 3.0f)
                    m1bc = m1bc - g_k25b_42BEA0;
                if (m184) {
                    int a;
                    if (m1c4 != 0xffff) {
                        switch (g_a838fb0_42BEA0) {
                        case 0x1f5: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1c9, 0, &a); break;
                        case 0x1f6:
                        case 0x1f7: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1ca, 0, &a); break;
                        }
                    }
                    m184->PlayAnimation(&g_a838fb0_42BEA0);
                }
            }
            GoToPage(m124 - 1, -1);
        }
    } else {
        m12c = -1;
        Surface_754348 bm;
        char *src = *g_pal_42BEA0 ? *g_pal_42BEA0 + 4 : 0;
        memcpy(bm.pal, src, 0x400);
#if U9_VER >= 118
        if (g_g_42BEA0->m8)
            bm.Create_5E1410(0x100, 0x100, 0x10, 0, 0);
        else
            bm.Create_5E1410(0x100, 0x100, 8, 0, 1);
#else
        bm.Create_5E1410(0x100, 0x100, g_g_42BEA0->m8 ? 0x10 : 8, 0, 1);
#endif
        RenderPage(0, 0xe73, mb0, &bm);
        if (m184) {
            m134 = 1;
            m1b4 = 0;
            m198 = 0x1f7;
            g_a838fb0_42BEA0 = 0x1f7;
            g_f838fc0_42BEA0 = m1bc;
            if (m1bc < 3.0f)
                m1bc = m1bc - g_k25b_42BEA0;
            if (m184) {
                int a;
                if (m1c4 != 0xffff) {
                    switch (g_a838fb0_42BEA0) {
                    case 0x1f5: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1c9, 0, &a); break;
                    case 0x1f6:
                    case 0x1f7: g_snd_42BEA0->PlayInterfaceTemplate(m1c4, m1ca, 0, &a); break;
                    }
                }
                m184->PlayAnimation(&g_a838fb0_42BEA0);
            }
        }
        GoToPage(m124, m128 - 2);
    }
    if (m12c == -1) {
        m1b4 = 0;
        int *q = &m90;
        m130 = 1;
        int *p = q;
        for (int i = 2; i; i--) {
            if (*p) {
                RestoreTexture(m84, mc4, p[5]);
                g_bm_42BEA0->FreeMemoryBitmap(PrC_42BEA0(p[5], 0));
                operator delete((void *)*p);
            }
            p++;
        }
        m90 = m88; m94 = m8c; m8c = 0; m88 = 0; ma4[0] = m9c; ma4[1] = ma0; ma0 = 0; m9c = 0;
    }
}

extern "C" void *memset(void *, int, unsigned);
#pragma intrinsic(memset)
// 300 unused names: with fewer the size product starts with img->bpp
#define ZT1(n) typedef int zt##n;
#define ZT10(n) ZT1(n##0) ZT1(n##1) ZT1(n##2) ZT1(n##3) ZT1(n##4) ZT1(n##5) ZT1(n##6) ZT1(n##7) ZT1(n##8) ZT1(n##9)
#define ZT100(n) ZT10(n##0) ZT10(n##1) ZT10(n##2) ZT10(n##3) ZT10(n##4) ZT10(n##5) ZT10(n##6) ZT10(n##7) ZT10(n##8) ZT10(n##9)
#define ZT1000(n) ZT100(n##0) ZT100(n##1) ZT100(n##2) ZT100(n##3) ZT100(n##4) ZT100(n##5) ZT100(n##6) ZT100(n##7) ZT100(n##8) ZT100(n##9)
#define ZT10000(n) ZT1000(n##0) ZT1000(n##1) ZT1000(n##2) ZT1000(n##3) ZT1000(n##4) ZT1000(n##5) ZT1000(n##6) ZT1000(n##7) ZT1000(n##8) ZT1000(n##9)
ZT100(q0_) ZT100(q1_) ZT100(q2_)
// 42C6A0 BookGump::CreatePageBitmap: Returns a new picture in the bitmap format with the content of the drawn page.
int *Win_42C6A0::CreatePageBitmap(Img_42C6A0 *img)
{
    int w = img->w;
    int h = img->h;
    int lg = 8;
    if (h == 0x80)
        lg = 7;
    int size = h * w * img->bpp;
    // cur walks over the blob: header, frame table, frame, row table, pixels
    char *cur = (char *)operator new(size + h * 4 + 0x2c);
    int *blob = (int *)cur;
    Hd_42C6A0 *hd = (Hd_42C6A0 *)cur;
    cur += sizeof(Hd_42C6A0);
    Ref_42C6A0 *ref = (Ref_42C6A0 *)cur;
    cur += sizeof(Ref_42C6A0);
    Mip_42C6A0 *mip = (Mip_42C6A0 *)cur;
    cur += sizeof(Mip_42C6A0);
    cur += h * 4;
    memset(hd, 0, sizeof(Hd_42C6A0));
    if (img->bpp == 1) {
        char *s = img->data;
        for (int i = 0; i < h; i++) {
            memcpy(cur, s, w);
            cur += w;
            s += img->w;
        }
    } else {
        char *d = cur;
        short *s = (short *)img->data;
        for (int i = 0; i < h; i++) {
            memcpy(d, s, w * 2);
            d += w * 2;
            s += img->w;
        }
    }
    ref->off = 0x18;
    ref->size = size + h * 4 + 0x14;
    mip->w = w;
    mip->h = h;
    mip->d = 0;
    mip->e = 0;
    mip->flags = 0x60000000;
    if (img->bpp == 2)
        mip->flags = 0x67c1f500;
    hd->w = w;
    hd->h = h;
    hd->n = 1;
    hd->flags = ((lg & 0xf) << 16) | 0x8000;
    return blob;
}
