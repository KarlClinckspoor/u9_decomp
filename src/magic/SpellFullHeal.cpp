#ifdef U9_JP   // symbol-number padding
typedef int zjp0;
#endif
#include "magic/SpellFullHeal.h"
#if U9_VER < 118   // symbol-number padding
typedef int zv107_0;
#endif
// 64BEB0 SpellFullHeal::Run: Slot 004: circles the camera, waits 2250 ms, plays the animation and at the end of the effect fills the health of the caster.
void SpellFullHeal::Run()
{
    m_ec += g_tick_SFH;
    switch (m_e4) {
    case 1:
        if (!m_f8.live()) {
            m_f0.touch();
#if U9_VER >= 107
            unsigned short lo = g_Recs[m_f0.v].id->GetNpcRecord()->w34;
#else
            unsigned short hi, lo = g_Recs[m_f0.v].id->GetNpcRecord()->w34;
#endif
            m_f0.touch();
#if U9_VER >= 107
            unsigned short hi = g_Recs[m_f0.v].id->GetNpcRecord()->w36;
#else
            hi = g_Recs[m_f0.v].id->GetNpcRecord()->w36;
#endif
            m_f0.touch();
            g_Recs[m_f0.v].id->GetNpcRecord()->AddHP(hi - lo);
            NotifyCaster_5F2710();
            Finish();
            return;
        }
        break;
    case 0:
        switch (m_e8) {
        case 3:
            if ((float)m_ec > m_110) {
                PlayCastAnimation_5F3250();
                m_e4 = 1;
                return;
            }
            break;
        case 2: {
            Obj_SFH *p = Spell_5f59d0(m_dc, 2, m_f0, m_f4, -1, -1, -1, -1);
            if (p == 0) {
                Finish();
                return;
            }
            ElemSlot *q = &m_f8;
            q->Release(q->v);
            int n = p->m6c;
            q->v = n;
            q->AddReference(n);
            StartCameraOrbit(m_f0);
            m_e8 = 3;
            m_ec = 0;
            return;
        }
        }
        break;
    }
}
// 64BBF0 SpellFullHeal::SpellFullHeal: Constructor: starts spell 24 for caster and target; the target is always the caster.
SpellFullHeal::SpellFullHeal(ElemSlot a, ElemSlot b, int x, int y, int z)
    : Spell(0x18, a, b, x, y, z)
{
    m_f4 = m_f0;
    m_110 = 2250.0f;
    *(int *)((char *)this + 0x18) = 0x82;
    SetName(str_SFH);
}
