#include "conversation/ReplyListGump_7423C8.h"
// 41B640 ReplyListGump::OnIdle: Selects the reply under the mouse; returns 1 if there is one.
int ReplyListGump::OnIdle(Msg_007423C8 *m) {
    int d = m->f8 - f30;
    if (d >= 0) {
#ifndef U9_JP
        d -= 8;
#endif
        sel = -1;
        for (int i = 0; i < count; i++) {
#ifdef U9_JP          // the lines no longer overlap by 4
            d += items[i].b - items[i].d;
#elif U9_VER >= 107
            d += 4 + (items[i].b - items[i].d);
#else
            d += items[i].b - items[i].d;
            d += 4;
#endif
            if (d < 0) { sel = i; return 1; }
        }
    }
    return 0;
}
