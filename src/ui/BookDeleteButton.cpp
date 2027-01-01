#include "ui/BookDeleteButton.h"

/* fun_00420350 (promote_one) */
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
// 420350 BookDeleteButton::Draw: Draws the button with the word Delete.
void BookDeleteButton::vf010()
{
    int t = g_ActiveBitmapFlx_0084F7F4->LoadFrame(0x2a3, 0);
    g_objG->DrawSprite(t, rc.l, rc.t);
    operator delete((void *)t);
    S_00742D50 s(0xb);
    Obj615c00 *o = MiscText_Get(0xfe, g_strDelete);
    strcpy(g_txt_839050, o->GetText());
    delete o;
#ifdef U9_JP
    s.SetPosition(0x80 - Font_GetTextWidth(g_txt_839050) / 2, rc.t + 0xd);
#else
    Font_00742D50 *fp = s.a < g_nfonts_00742E60 ? g_fonts_00742E60 + s.a : g_fonts_00742E60;
    int w = fp->GetTextWidth(g_txt_839050);
    s.b = 0x80 - w / 2;
    s.c = rc.t + 0xd;
#endif
    s.DrawText_5C5C00(g_txt_839050, -1);
}

/* fun_00420480 (promote_one) */
void zpad_420480(){}
#include "ui/BookDeleteButton.h"
// 420480 BookDeleteButton::OnMouse: A click asks whether the game shall be deleted.
int BookDeleteButton::vf004(Ev_00742BC8 *e, int x, int y)
{
    if (e->type == 2 && g_PtInRect(&rc, Pt_00742D50(x, y)) && f0c->f134 == 0) {
        if (f0c->f1b0 == 0) {
            g_83d390 = f24;
            Obj615c00 *t = MiscText_Get(0xed, g_strAreYouSure);
            char *s = t->GetText();
            f0c->f1b0 = new Dlg_00742D50(g_Mgr_ADP_00742D50->GetRoot(), s, 0x21, 1, 1);
            delete t;
            f0c->f1b0->f4c = 1;
        }
        return 1;
    }
    return 0;
}

// 427640 BookDeleteButton::GetType: Returns 14.
int BookDeleteButton::GetType() { return 0xe; }
