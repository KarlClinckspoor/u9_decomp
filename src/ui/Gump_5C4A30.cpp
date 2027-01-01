// vc5flags: /Oa
#include "ui/Gump_5C4A30.h"

/* Pk_O11b: fun_005c4a30 (O11b_sonnet) */
// 5C4A30 Gump::HandleEvent: Offers an event to the children from top to bottom, then to the handler for its kind; returns 1 if it was used.
int Gump::HandleEvent(Msg_007532C8 *m, int a) {
    m_68 = 0;
    int h = a && m_44;
    int c38 = (m->code & 0x3a0000) || v40(m);
    int c34;
    if (m_24) c34 = m_24->m_44 != this;
    if (m->code & g_Msk_01325A44) g_Cnt_01325A48++;
    if (h && (m_3c & 2)) {
        m->x -= m_2c;
        m->y -= m_30;
        Gump *p = 0;
        if (m_44 != (Gump *)-1) {
            if (m_44->v3C(m, 1)) RaiseChild(m_44);
            if (m_44 != this) m_68 = 1;
            m->x += m_2c;
            m->y += m_30;
            return 1;
        }
        if (!c38 && c34) {
            m->x += m_2c;
            m->y += m_30;
            return 0;
        }
        while (Ok5C4(p = p == 0 ? m_18.b : p->m_08)) {
#ifdef U9_JP          // the number of the line in the source
            p->CheckValid(g_Src_007A1674, 0x376);
#else
            p->CheckValid(g_Src_007A1674, 0x375);
#endif
            if (!p->v3C(m, 1)) continue;
                RaiseChild(p);
                m->x += m_2c;
                m->y += m_30;
                m_68 = 1;
                return 1;
        }
        m->x += m_2c;
        m->y += m_30;
    }
    if ((m_3c & 1) && (m->code & m_28)) {
        if (!m->src) m->src = this;
        if (m->code & 0x1fffe) {
            if (this == m->src) {
                if (g_Cur_01325A4C && this != g_Cur_01325A4C && (g_Cur_01325A4C->m_28 & 0x80000)) {
                    Msg_007532C8 t = *m;
                    t.src = this;
                    t.prev = g_Cur_01325A4C;
                    g_Cur_01325A4C->v0C(&t);
                }
                g_Cur_01325A4C = this;
            }
            return v08(m) != 0;
        }
        switch (m->code) {
        case 1: return v04(m);
        case 0x20000: if (WantsKey(m) && v14(m)) return 1; return 0;
        case 0x100000: return v10(m);
        case 0x200000: v1C(m); return 1;
        case 0x800000: return v18(m);
        default: g_Ring_007532C8->OnUnhandledEvent(this, m); return 0;
        }
    }
    return 0;
}

/* Pk_O11b: fun_005c4e10 (O11b_sonnet) */
// 5C4E10 Gump::DrawChildren: Draws all shown children with their offset, or renews their own picture.
void Gump::DrawChildren(int a, int b, int c) {
    Gump *p = 0;
    for (;;) {
        if (p == 0) p = m_18.a; else p = p->m_04;
        if (!Ok5C4(p)) break;
        if (!(p->m_3c & 1)) continue;
        if (m_50.state == 0) {
            if (p->m_50.state == 1) {
                if (p->TakeRedrawFlag()) p->m_50.Render(p);
            } else ((VT_007532C8 *)p)->vf030(a, p->m_2c + b, p->m_30 + c);
        } else ((VT_007532C8 *)p)->vf030(a, p->m_2c + b, p->m_30 + c);
    }
}
