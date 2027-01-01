#ifdef U9_JP   // symbol-number padding
typedef int zjp0;
#endif
#include "magic/ManaRecoverRitual.h"
#include "magic/SummonPyrosRitual_65D730.h"

// 65D580 ManaRecoverRitual::Run: Slot 004: plays the effect and fills the health and mana of the Avatar and ends poison.
void ManaRecoverRitual::Run()
{
    switch (m_e0) {
    case 1:
        if (m_168.live()) return;
        {
            ElemSlot_Z28t *s = &m_d8;
            s->AssertValid();
            unsigned short a = g_Recs_Z28t[s->v].id->GetNpcRecord()->w3e;
            s->AssertValid();
                        unsigned short *p = &g_Recs_Z28t[s->v].id->GetNpcRecord()->w3a; *p = p[1] < a ? p[1] : a;
            s->AssertValid();
#if U9_VER >= 107
            unsigned short b = g_Recs_Z28t[s->v].id->GetNpcRecord()->w34;
#else
            unsigned short c, b = g_Recs_Z28t[s->v].id->GetNpcRecord()->w34;
#endif
            s->AssertValid();
#if U9_VER >= 107
            unsigned short c = g_Recs_Z28t[s->v].id->GetNpcRecord()->w36;
#else
            c = g_Recs_Z28t[s->v].id->GetNpcRecord()->w36;
#endif
            s->AssertValid();
            g_Recs_Z28t[s->v].id->GetNpcRecord()->AddHP((int)c - (int)b);
            s->AssertValid();
            g_Npcm_Z28t->CurePoison(g_Npcm_Z28t->GetAI(g_Recs_Z28t[s->v].id->w0a));
            vf02C();
        }
        return;
    case 0:
        if (Effect_SpawnSpellOnObject(0x8b, 2, m_d8, -1, -1, -1, -1) == 0) {
            vf02C();
            return;
        }
        m_e0 = 1;
        return;
    }
}

// 65D730 ManaRecoverRitual::~ManaRecoverRitual: Destructor: releases the object references and other members, then runs the base destructor.
Cls_65D710::~Cls_65D710() {}
// 65EB20 BindRitual::~BindRitual: Destructor: releases the object references and other members, then runs the base destructor.
Cls_65EB00::~Cls_65EB00() {}
// 65EF90 ResurrectShaminoRitual::~ResurrectShaminoRitual: Destructor: releases the object references and other members, then runs the base destructor.
Cls_65EF70::~Cls_65EF70() {}
// 65F6E0 SummonPyrosRitual::~SummonPyrosRitual: Destructor: releases the object references and other members, then runs the base destructor.
Cls_65F6C0::~Cls_65F6C0() {}
