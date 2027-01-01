#include "input/KeyCommand_42DD00_3.h"
#include "input/KeyCommand_42EE80.h"
#include "input/KeyCommand_431F80.h"

// 42DE80 KeyCommand_OpenJournalSection: Key commands journal_load, journal_save, journal_options and others: opens the journal at the section of the command name.
void __fastcall KeyCommand_OpenJournalSection(const char *name, int edx, Msg_42DE80 m) {
    if ((m.flags & 0x20) && !(m.flags & 0x10000)) {
        int x = 0, y = 0;
        for (int i = 0; g_names_42DE80[i]; i++) {
            if (!f711c10_42DE80(name, g_names_42DE80[i])) {
                y = g_a_42DE80[i];
                x = g_b_42DE80[i];
                break;
            }
        }
        Sub_42DE80 *s = g_ObjMgr_42DE80->GetRoot()->md8;
        if (!g_Win_42DE80 && s->IsElementEnabled(8)) {
            g_Win_42DE80 = new Win_42DE80(g_ObjMgr_42DE80->GetRoot(), 0, 0);
            g_Win_42DE80->GoToPage(y, x);
        }
    }
}

// 42DF90 KeyCommand_OpenSpellbookSection: Key commands spellbook_circle_0 to 8, rituals, glossary and reagents: opens the spellbook at that section.
void __fastcall KeyCommand_OpenSpellbookSection(const char *name, int edx, Msg_42DE80 m) {
    if ((m.flags & 0x20) && !(m.flags & 0x10000)) {
        int x = 0, y = 0;
        for (int i = 0; g_names_42DF90[i]; i++) {
            if (!f711c10_42DE80(name, g_names_42DF90[i])) {
                y = g_a_42DF90[i];
                x = g_b_42DF90[i];
                break;
            }
        }
        Sub_42DE80 *s = g_ObjMgr_42DE80->GetRoot()->md8;
        if (!g_Win_42DE80 && s->IsElementEnabled(7)) {
            g_Win_42DE80 = new Win_42DE80(g_ObjMgr_42DE80->GetRoot(), 1, 0);
            g_Win_42DE80->GoToPage(y, x);
        }
    }
}

// 42E520 Books_Close: Closes the file with the book texts.
void Books_Close() {
    if (g_Strm_42E520) {
        delete g_Strm_42E520;
        g_Strm_42E520 = 0;
    }
}

// 42E560 Books_GetText: Returns a new copy of book text n (from 1): Unicode is converted, control words `p and `f are translated; a standard text if it is missing.
#ifdef U9_JP          // letters of two bytes (Shift-JIS) are copied as they are
int __fastcall Font_IsTwoBytes(unsigned);
#endif
char *__fastcall Books_GetText(int idx) {
    char *text = 0;
    Strm_42E520 *st = g_Strm_42E520;
#if U9_VER < 118
    if (!st) {
        st = new Strm_42E520;
        if (!st->vf004(Path_Build_107_42E520(g_res_107_42E520, g_static_107_42E520, g_books_107_42E520, 0), 0x80000000, -1, 1)) {
            delete st;
            st = 0;
        }
        g_Strm_42E520 = st;
    }
#endif
    if (st) {
        int off = 0, len = 0;
        if (st->vf010(idx - 1, &off, 4, 0) > 0 && st->vf010(idx - 1, &len, 4, off + 4) > 0) {
            text = (char *)operator new(len + 1);
            st->vf010(idx - 1, text, len, off + 8);
            text[len] = 0;
            if ((unsigned char)text[0] == 0xff && (unsigned char)text[1] == 0xfe) {
                unsigned short *w = (unsigned short *)operator new(len / 2 * 2);
                memcpy(w, text + 2, len - 2);
                w[len / 2 - 1] = 0;
#ifdef U9_JP          // CP_OEMCP
                WideCharToMultiByte(1, 0, w, -1, text, len, 0, 0);
#else
                WideCharToMultiByte(0, 0, w, -1, text, len, 0, 0);
#endif
                operator delete(w);
            }
        }
    }
    if (!text) {
        text = (char *)operator new(strlen(g_s781848_42E560) + 1);
        strcpy(text, g_s781848_42E560);
    }
    char *s = text, *d = text;
    while (*s) {
#ifdef U9_JP
        if (Font_IsTwoBytes((unsigned char)*s) && s[1]) {
            *d++ = *s++;
            *d++ = *s++;
            continue;
        }
#endif
        if (*s == '\r') {
            if (s[1] == '\n')
                s++;
            else
                *s = '\n';
        } else if (*s == '`') {
            if (s[1]) {
                s++;
                if (*s == 'p' || *s == 'P') {
                    *s = 0xb;
                } else if (*s == 'f' || *s == 'F' && s[1]) {
                    {
                        *s = 0xc;
                        switch (s[1] - '1') {
                        case 0: s[1] = 0xb; break;
                        case 1: s[1] = 0xa; break;
                        case 2: s[1] = 0xc; break;
                        case 3: s[1] = 0xf; break;
                        case 4: s[1] = 0x10; break;
                        default: s[1] = 0xb; break;
                        }
                    }
                }
            }
        }
        *d++ = *s++;
    }
    *d = 0;
    return text;
}

// 42EA10 Shop_CanSellAnything: Returns 1 if the Avatar carries at least one thing of a trader's price list.
int __fastcall Shop_CanSellAnything(int a) {
    int n = 0;
    char *buf = Books_GetText(a);
    if (buf) {
        char *s = buf;
        while (*s) {
            if (*s == '#' && n < 100) {
                int ids[100];
                int cnt[100];
                char c = *++s;
                ids[n] = 0;
                while (c >= '0' && c <= '9') {
                    s++;
                    ids[n] = ids[n] * 10 + c - '0';
                    c = *s;
                }
                cnt[n] = 0;
                ElemSlot slot;
                ElemSlot other;
                slot.set((int)g_Holder_42EA10->Find());
                int count;
                int *list;
                Inventory_ListItemTypes(&list, &count);
                for (int i = 0; i < count; i++)
                    if (list[i] == ids[n])
                        cnt[n]++;
                if (list)
                    operator delete(list);
                if (cnt[n] > 0)
                    n++;
            }
            while (*s && *s != '\n' && *s != '\r')
                s++;
            while (*s == '\n' || *s == '\r')
                s++;
        }
    }
#if U9_VER >= 118
    operator delete(buf);              // 1.07 never frees the list text
#endif
    return n > 0;
}

// 42EBC0 BookGump_OpenSellMenu: Opens the window for selling with price list n, if no book is open.
void __fastcall BookGump_OpenSellMenu(int a) {
    if (!g_Win_42DE80)
        g_Win_42DE80 = new Win_42DE80(g_ObjMgr_42DE80->GetRoot(), a + 1, 3);
}

// 42EC40 BookGump_OpenBuyMenu: Opens the window for buying with price list n, if no book is open.
void __fastcall BookGump_OpenBuyMenu(int a) {
    if (!g_Win_42DE80)
        g_Win_42DE80 = new Win_42DE80(g_ObjMgr_42DE80->GetRoot(), a + 1, 2);
}

// 42EE80 KeyCommand_ExitGame: Key command: pauses the game and asks "Are you sure you want to quit?".
void __fastcall KeyCommand_ExitGame(Ev_42DD00 ev) {
    if ((ev.m14 & 0x20) && !(ev.m14 & 0x10000)) {
        g_83d280_42DD00 = g_mgr2_42DD00->c8->GetMode();
        g_83d284_42DD00 = g_787310_42DD00 == 0;
        g_83d288_42DD00 = *g_mgr2_42DD00->d4;
        g_mgr2_42DD00->c8->SetMode(1);
        *g_mgr2_42DD00->d4 = 1;
        g_787310_42DD00 = 0;
        g_mgr2_42DD00->c8->SetDisabled(1);
        Txt_42DD00 *t = MiscText_Get(0x103, s_quit_42DD00);
        char *s = t->Get();
        new Dlg_42DD00(g_mgr_42DD00->GetRoot(), s, 0x22, 1, 1);
        if (t) { t->dtor(); delete t; }
    }
}

// 432DA0 KeyCommand_ClippingPlaneIn: Key command: far limit of the view 250 units nearer.
void __stdcall KeyCommand_ClippingPlaneIn(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Hero_431F80 *h = g_mgr_431F80->hero;
        if (h->f16c > 250.0f) {
            h->SetFarClip(h->f16c - 250.0f);
            g_Root_431F80->Update_572D60(g_mgr_431F80->hero, g_mgr_431F80->fcc, 1, 1);
        }
    }
}

// 432E00 KeyCommand_ClippingPlaneOut: Key command: far limit 250 units farther.
void __stdcall KeyCommand_ClippingPlaneOut(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Hero_431F80 *h = g_mgr_431F80->hero;
        h->SetFarClip(h->f16c - -250.0f);
        g_Root_431F80->Update_572D60(g_mgr_431F80->hero, g_mgr_431F80->fcc, 1, 1);
    }
}

// 432E90 KeyCommand_ClippingPlaneReset: Key command: far limit back to 3500.
void __stdcall KeyCommand_ClippingPlaneReset(Ev_431F80 e)
{
    if ((e.fl & 0x20) && !(e.fl & 0x10000)) {
        g_mgr_431F80->hero->SetFarClip(3500.0f);
        g_Root_431F80->Update_572D60(g_mgr_431F80->hero, g_mgr_431F80->fcc, 1, 1);
    }
}

// 432EE0 KeyCommand_MiddlePlaneIn: Key command: limit for objects 250 units nearer.
void __stdcall KeyCommand_MiddlePlaneIn(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Hero_431F80 *h = g_mgr_431F80->hero;
        if (h->f170 > 250.0f)
            h->SetMiddleClip(h->f170 - 250.0f);
    }
}

// 432F20 KeyCommand_MiddlePlaneOut: Key command: limit for objects 250 units farther.
void __stdcall KeyCommand_MiddlePlaneOut(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Hero_431F80 *h = g_mgr_431F80->hero;
        h->SetMiddleClip(h->f170 - -250.0f);
    }
}

// 432F50 KeyCommand_MiddlePlaneReset: Key command: limit for objects back to 1750.
void __stdcall KeyCommand_MiddlePlaneReset(Ev_431F80 e)
{
    if ((e.fl & 0x20) && !(e.fl & 0x10000))
        g_mgr_431F80->hero->SetMiddleClip(1750.0f);
}

// 433690 KeyCommand_ZoomIn: Key command: field of view 5 degrees smaller, no lower limit.
void __stdcall KeyCommand_ZoomIn(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Hero_431F80 *h = g_mgr_431F80->hero;
        h->SetFieldOfView(h->f15c - 5.0);
    }
}

// 433580 KeyCommand_PitchDown: Key command: turns the camera by one degree, to 0 at most.
void __stdcall KeyCommand_PitchDown(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Mgr_431F80 *m = g_mgr_431F80;
        float q = -m->hero->f144;
        if (q * 57.2957763671875f > 0.0f) {
            e.pos.Vector3(&g_mgr_431F80->hero->pos);
            g_mgr_431F80->hero->AddPitch(0.017453292f);
            g_mgr_431F80->hero->v8(e.pos.x, e.pos.y, e.pos.z);
        }
    }
}

// 433600 KeyCommand_PitchUp: Key command: turns the camera by one degree the other way, to 89 at most.
void __stdcall KeyCommand_PitchUp(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Mgr_431F80 *m = g_mgr_431F80;
        float q = -m->hero->f144;
        if (q * 57.2957763671875f < 89.0f) {
            e.pos.Vector3(&g_mgr_431F80->hero->pos);
            g_mgr_431F80->hero->AddPitch(-0.017453292f);
            g_mgr_431F80->hero->v8(e.pos.x, e.pos.y, e.pos.z);
        }
    }
}

// 432FA0 KeyCommand_CameraIn: Key command: camera 25 (third person) or 50 units nearer, not below 100.
void __stdcall KeyCommand_CameraIn(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Mgr_431F80 *m = g_mgr_431F80;
        Hero_431F80 *h = m->hero;
        if (h->ff0 == 2) {
            if (h->fec > 100) {
                V3_431F80 t(g_mgr_431F80->hero->pos);
                g_mgr_431F80->hero->fec -= 25;
                g_mgr_431F80->sub->f58 -= 25.0f;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
                g_mgr_431F80->hero->SetFarClip(g_mgr_431F80->hero->f16c - 25.0f);
            }
        } else {
            if (h->fec > 100) {
                V3_431F80 t(g_mgr_431F80->hero->pos);
                g_mgr_431F80->hero->fec -= 50;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
            }
        }
    }
}

// 4330C0 KeyCommand_CameraOut: Key command: camera 25 or 50 units farther, up to 1000.
void __stdcall KeyCommand_CameraOut(Ev_431F80 e)
{
    if (e.fl & 0x20) {
        Mgr_431F80 *m = g_mgr_431F80;
        if (m->hero->ff0 == 2) {
            Hero_431F80 *h = g_mgr_431F80->hero;
            V3_431F80 t(h->pos);
            if ((double)(g_mgr_431F80->hero->fec + 25) <= 1000.0) {
                g_mgr_431F80->hero->fec += 25;
                g_mgr_431F80->sub->f58 -= -25.0f;
                g_mgr_431F80->sub->f54 = g_mgr_431F80->sub->f58;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
                g_mgr_431F80->hero->SetFarClip(g_mgr_431F80->hero->f16c - -25.0f);
            }
        } else {
            V3_431F80 t; t.Vector3(&g_mgr_431F80->hero->pos);
            if ((double)(g_mgr_431F80->hero->fec + 50) <= 1000.0) {
                g_mgr_431F80->hero->fec += 50;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
            }
        }
    }
}

// 433420 KeyCommand_CameraWayOut: Key command: camera 200 units farther, up to 1000.
void __stdcall KeyCommand_CameraWayOut(Ev_431F80 e)
{
    if ((e.fl & 0x20) && !(e.fl & 0x10000)) {
        Mgr_431F80 *m = g_mgr_431F80;
        if (m->hero->ff0 == 2) {
            Hero_431F80 *h = g_mgr_431F80->hero;
            V3_431F80 t(h->pos);
            if ((double)(g_mgr_431F80->hero->fec + 200) <= 1000.0) {
                g_mgr_431F80->hero->fec += 200;
                g_mgr_431F80->sub->f58 -= -200.0f;
                g_mgr_431F80->sub->f54 = g_mgr_431F80->sub->f58;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
                g_mgr_431F80->hero->SetFarClip(g_mgr_431F80->hero->f16c - -200.0f);
            }
        } else {
            V3_431F80 t; t.Vector3(&g_mgr_431F80->hero->pos);
            if ((double)(g_mgr_431F80->hero->fec + 200) <= 1000.0) {
                g_mgr_431F80->hero->fec += 200;
                g_mgr_431F80->hero->v8(t.x, t.y, t.z);
            }
        }
    }
}
