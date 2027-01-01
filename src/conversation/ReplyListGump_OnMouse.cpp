#include "conversation/ReplyListGump_7423C8.h"
// 41B6B0 ReplyListGump::OnMouse: Movement selects the reply under the mouse; a click sends its number to the parent as a child event.
int ReplyListGump::OnMouse(Msg_007423C8 *m) {
#if U9_VER >= 107
    int i;
#endif
    switch (m->code) {
    case 0x10000: {
        int d = m->f8 - f30;
        if (d < 0)
            return 0;
#ifndef U9_JP
        d -= 8;
#endif
        sel = -1;
#if U9_VER < 107      // 1.05: one variable for each loop
        int i;
#endif
        for (i = 0; i < count; i++) {
#ifdef U9_JP
            d += items[i].b - items[i].d;
#else
            d += 4 + (items[i].b - items[i].d);
#endif
            if (d < 0) {
                sel = i;
                return 1;
            }
        }
        return 0;
    }
    case 2: {
        int d = m->f8 - f30;
        if (d >= 0) {
#ifndef U9_JP
            d -= 8;
#endif
#if U9_VER < 107
            int i;
#endif
            for (i = 0; i < count; i++) {
#ifdef U9_JP
                d += items[i].b - items[i].d;
#else
                d += 4 + (items[i].b - items[i].d);
#endif
                if (d < 0) {
                    Ev_00753EE0 ev;
                    PostEvent(ev.Init(0x100000, 0, 0, i, this, f24, 0));
                    break;
                }
            }
        }
        return 1;
    }
    }
    return 0;
}
