/* 428970: options page of the book window (O8f) */
#if U9_VER < 107             // padding: five unused names give the order of 1.05
typedef int zq0; typedef int zq1; typedef int zq2; typedef int zq3; typedef int zq4;
#endif
#include "ui/BookGump_428970.h"
#ifdef U9_JP          // one fixed font
#define WIDTH_O8f(x) Font_GetTextWidth(x)
#define CTR_O8f(x) 0x80 - Font_GetTextWidth(x) / 2
#else
#define WIDTH_O8f(x) st.width(x)
#define CTR_O8f(x) st.ctr(x)
#endif
// 428970 BookGump::BuildOptionsPages: Three pages of settings: view distances, conversation and performance, volumes.
void Win_O5c::BuildOptionsPages() {
    f13c = 3;
    f7c = 0;
    l168.PushFront(new DF0_O8f(this, 0, 0x93, (float *)((char *)this + 0x148), 0));
    l168.PushFront(new DF0_O8f(this, 0, 0xcf, (float *)((char *)this + 0x14c), 0));
    S_O5c st(0xc, 0, 0);
    Txt_O5c *o; char *x;
    o = MiscText_Get(0x45, s_a38_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, CTR_O8f(x), 0x6e, x, 0xc));
    kill_O5c(o);
    o = MiscText_Get(0x46, s_a4c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0x1e, 0x87, x, 0xc));
    delete o;
    o = MiscText_Get(0x47, s_a64_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0x1e, 0x96, x, 0xc));
    delete o;
    o = MiscText_Get(0x48, s_a6c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, CTR_O8f(x), 0x96, x, 0xc));
#ifdef U9_JP
    kill_O5c(o);
#elif U9_VER >= 118
    if (o) { o->~Txt_O5c(); operator delete(o); }
#else
    delete o;
#endif
    o = MiscText_Get(0x49, s_a74_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0xe1 - WIDTH_O8f(x), 0x96, x, 0xc));
    delete o;
    o = MiscText_Get(0x4a, s_a78_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0x1e, 0xc3, x, 0xc));
    if (o) delete o;
    o = MiscText_Get(0x4b, s_a94_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0x1e, 0xd2, x, 0xc));
#ifdef U9_JP
    kill_O5c(o);
#else
    if (o) { o->~Txt_O5c(); operator delete(o); }
#endif
    o = MiscText_Get(0x4c, s_a9c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, CTR_O8f(x), 0xd2, x, 0xc));
    delete o;
    o = MiscText_Get(0x4d, s_aa4_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 0, 0xe1 - WIDTH_O8f(x), 0xd2, x, 0xc));
    delete o;
    o = MiscText_Get(0x55, s_aac_O8f);
    x = o->GetText();
    char *b = new char[strlen(x) + 3];
    sprintf(b, s_abc_O8f, x);
    l168.PushFront(new D18_O5c(this, 1, CTR_O8f(b), 0x41, b, 0xc));
    operator delete(b);
    delete o;
    l168.PushFront(new DD0_O8f(this, 1, 0x28, 0x44, (int *)((char *)this + 0x150), 1));
    o = MiscText_Get(0x56, s_ac4_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0x46, 0x5a, x, 0xc));
    delete o;
    l168.PushFront(new DD0_O8f(this, 1, 0x28, 0x5c, (int *)((char *)this + 0x150), 2));
    o = MiscText_Get(0x57, s_ad0_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0x46, 0x72, x, 0xc));
    delete o;
    l168.PushFront(new DD0_O8f(this, 1, 0x28, 0x74, (int *)((char *)this + 0x150), 3));
    o = MiscText_Get(0x58, s_adc_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0x46, 0x8a, x, 0xc));
    delete o;
    l168.PushFront(new DB0_O8f(this, 1, 0x28, 0x90, (int *)((char *)this + 0x154)));
    o = MiscText_Get(0x59, s_aec_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0x46, 0xa6, x, 0xc));
    delete o;
    o = MiscText_Get(0x4e, s_afc_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, CTR_O8f(x), 0xc3, x, 0xc));
#ifdef U9_JP
    delete o;
#else
    kill_O5c(o);
#endif
    o = MiscText_Get(0x4f, s_b14_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0x1e, 0xd2, x, 0xc));
    kill_O5c(o);
    o = MiscText_Get(0x50, s_b1c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 1, 0xe1 - WIDTH_O8f(x), 0xd2, x, 0xc));
    delete o;
    l168.PushFront(new DD0_O8f(this, 1, 0x28, 0xd2, (int *)((char *)this + 0x158), 1));
    l168.PushFront(new DD0_O8f(this, 1, 0x5a, 0xd2, (int *)((char *)this + 0x158), 2));
    l168.PushFront(new DD0_O8f(this, 1, 0x8c, 0xd2, (int *)((char *)this + 0x158), 3));
    l168.PushFront(new DD0_O8f(this, 1, 0xbe, 0xd2, (int *)((char *)this + 0x158), 4));
    o = MiscText_Get(0x51, s_b2c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 2, CTR_O8f(x), 0x6e, x, 0xc));
    kill_O5c(o);
    o = MiscText_Get(0x52, s_b3c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 2, 0x1e, 0x80, x, 0xc));
    kill_O5c(o);
    l168.PushFront(new DF0_O8f(this, 2, 0x80, (float *)((char *)this + 0x15c), 1));
    o = MiscText_Get(0x53, s_b4c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 2, 0x1e, 0xa8, x, 0xc));
    delete o;
    l168.PushFront(new DF0_O8f(this, 2, 0xa8, (float *)((char *)this + 0x160), 2));
    o = MiscText_Get(0x54, s_b5c_O8f);
    x = o->GetText();
    l168.PushFront(new D18_O5c(this, 2, 0x1e, 0xd0, x, 0xc));
    if (o) { o->~Txt_O5c(); operator delete(o); }
    l168.PushFront(new DF0_O8f(this, 2, 0xd0, (float *)((char *)this + 0x164), 3));
}
