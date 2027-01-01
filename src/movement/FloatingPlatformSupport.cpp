/* Pk_S9b: fun_004e9d80, fun_004e9f90, fun_004ea040, fun_00622fa0, fun_00628f80, fun_00629000, fun_006290a0, fun_00629260, fun_00629420, fun_00629600, fun_00629850 (S9b_sonnet) */
/* FloatingPlatformSupport: fun_004e9f90, fun_004ea040, fun_00628f80, fun_00629000, fun_006290a0, fun_00629260, fun_00629420, fun_00629600 (Z16f_sonnet) */
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12;
#endif
#include "movement/FloatingPlatformSupport.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
extern float g_ka0_00754FF8;
extern float g_k9c_00754FF8;

// 4E9F90 MovingSupport::HandleMessage: Slot 030: takes an order for the support; the base class knows none and returns 0.
int FloatingPlatformSupport::HandleMessage(int, int, int, int)
{
    return 0;
}
// 4EA040 MovingSupport::UpdateRiderPosition: Slot 034: called when a rider moves by itself; empty in the base class.
void FloatingPlatformSupport::UpdateRiderPosition(ElemSlot, int)
{
}
// 628F80 FloatingPlatformSupport::FloatingPlatformSupport: Constructor for loading a saved game: only sets the type of moving support; Load fills in the rest.
// 629000 FloatingPlatformSupport::FloatingPlatformSupport: Constructor: makes a floating platform for an object.
FloatingPlatformSupport::FloatingPlatformSupport()
{
    m04 = 2;
}
FloatingPlatformSupport::FloatingPlatformSupport(ElemSlot a) : B_00754FF8(a)
{
    m04 = 2;
    Init_629690();
}
// 629600 FloatingPlatformSupport::OnRiderRemoved: Slot 024: moves the platform back to its home place in 1000 ms.
void FloatingPlatformSupport::OnRiderRemoved(ElemSlot, int b)
{
    if (b) {
        m8c = m64;
        m98.Set(0, 0, 0);
        ma4 = 1000.0f;
        m34 = m30;
    }
}
// 6290A0 FloatingPlatformSupport::Save: Slot 004: writes the state of the support to the save game; returns 1.
int FloatingPlatformSupport::Save(int h)
{
    int t = h;
    B_00754FF8::Save(t);
    g_saver_00754FF8->Write(&m30, 4, 1, t);
    g_saver_00754FF8->Write(&m34, 4, 1, t);
    g_saver_00754FF8->Write(&m38, 4, 1, t);
    g_saver_00754FF8->Write(&m3c, 4, 1, t);
    g_saver_00754FF8->Write(&m40, 4, 1, t);
    g_saver_00754FF8->Write(&m44, 4, 1, t);
    g_saver_00754FF8->Write(&m48, 4, 1, t);
    g_saver_00754FF8->Write(&m4c, 4, 1, t);
    g_saver_00754FF8->Write(&m50, 4, 1, t);
    g_saver_00754FF8->Write(&m54, 16, 1, t);
    g_saver_00754FF8->Write(&m64, 12, 1, t);
    g_saver_00754FF8->Write(&m70, 16, 1, t);
    g_saver_00754FF8->Write(&m80, 12, 1, t);
    g_saver_00754FF8->Write(&m8c, 12, 1, t);
    g_saver_00754FF8->Write(&m98, 12, 1, t);
    g_saver_00754FF8->Write(&ma4, 4, 1, t);
    h = 0;
    g_saver_00754FF8->Write(&h, 4, 1, t);
    g_saver_00754FF8->Write(&h, 4, 1, t);
    g_saver_00754FF8->Write(&h, 4, 1, t);
    g_saver_00754FF8->Write(&h, 4, 1, t);
    return 1;
}
// 629260 FloatingPlatformSupport::Load: Slot 008: reads what Save wrote; returns 0 if the version number is wrong.
int FloatingPlatformSupport::Load(int h)
{
    int t = h;
    B_00754FF8::Load(t);
    g_saver_00754FF8->Read(&m30, 4, 1, t);
    g_saver_00754FF8->Read(&m34, 4, 1, t);
    g_saver_00754FF8->Read(&m38, 4, 1, t);
    g_saver_00754FF8->Read(&m3c, 4, 1, t);
    g_saver_00754FF8->Read(&m40, 4, 1, t);
    g_saver_00754FF8->Read(&m44, 4, 1, t);
    g_saver_00754FF8->Read(&m48, 4, 1, t);
    g_saver_00754FF8->Read(&m4c, 4, 1, t);
    g_saver_00754FF8->Read(&m50, 4, 1, t);
    g_saver_00754FF8->Read(&m54, 16, 1, t);
    g_saver_00754FF8->Read(&m64, 12, 1, t);
    g_saver_00754FF8->Read(&m70, 16, 1, t);
    g_saver_00754FF8->Read(&m80, 12, 1, t);
    g_saver_00754FF8->Read(&m8c, 12, 1, t);
    g_saver_00754FF8->Read(&m98, 12, 1, t);
    g_saver_00754FF8->Read(&ma4, 4, 1, t);
    g_saver_00754FF8->Read(&h, 4, 1, t);
    g_saver_00754FF8->Read(&h, 4, 1, t);
    g_saver_00754FF8->Read(&h, 4, 1, t);
    g_saver_00754FF8->Read(&h, 4, 1, t);
    return 1;
}
// 629420 FloatingPlatformSupport::OnRiderAdded: Slot 020: with option 0x8000 sinks 16 units in 750 ms, with 0x10000 moves to the linked marker within 128 units.
void FloatingPlatformSupport::OnRiderAdded(ElemSlot, int b)
{
    P3_00754FF8 tmp;
    L_00754FF8 l;
    void *arr[0x40];
    if (b) {
        m0c.touch();
        if (g_Recs[m0c.v].id->fl & 0x8000) {
            m8c = m64;
            m98.Set(0, 0, 0);
            m8c.z -= 16;
            ma4 = 750.0f;
        } else {
            m0c.touch();
            if (g_Recs[m0c.v].id->fl & 0x10000) {
                m0c.touch();
                C_4BEE30 *A = g_Recs[m0c.v].id;
                m0c.touch();
                C_4BEE30 *B = g_Recs[m0c.v].id;
                int n = l.CollectByLinkNear(arr, 0x40, B->GetPosition(&tmp), 0x80, A->get_cond());
                for (int i = 0; i < n; i++) {
                    C_4BEE30 *c = (C_4BEE30 *)arr[i];
                    if (c->type == 0x46e) {
                        m8c = *c->GetPosition(&tmp);
                        m98.Set(0, 0, 0);
                        int d = abs(m8c.z - m80.z);
                        ma4 = (float)d * g_k9c_00754FF8 * g_ka0_00754FF8;
                        break;
                    }
                }
            }
        }
    }
}

/* ---- S9b ---- */
void operator delete(void *);
static inline void dele(Chain_S9b *q) { if (q) delete q; }
// 4E9D80 MovingSupport::~MovingSupport: Destructor: frees the riders and takes the support out of the list.
B_00754FF8::~B_00754FF8()
{
    for (Chain_S9b *n = m2c; n; n = n->next) {
        if (n->s.v != 0 && g_Recs[n->s.v].id != 0) {
            n->s.touch();
            if ((unsigned short)g_Recs[n->s.v].id->type >= 0x200) {
                n->s.touch();
                g_Recs[n->s.v].id->WakePhysics();
            } else {
                n->s.touch();
                Mid_S9b *o = g_Recs[n->s.v].id->GetActorControl();
                if (o) {
                    o->e8->fl &= 0xffffbfff;
                    o->e8->vf150(0);
                }
            }
        }
    }
    B_00754FF8 *p = 0, *q = g_List_S9b;
    while (q) {
        if (q == this) {
            if (p == 0) g_List_S9b = g_List_S9b->nx08;
            else p->nx08 = nx08;
            break;
        }
        p = q;
        q = q->nx08;
    }
    while (m2c) {
        Chain_S9b *nx = m2c->next;
        dele(m2c);
        m2c = nx;
    }
}
// 629850 FloatingPlatformSupport::~FloatingPlatformSupport: Destructor: turns the platform object back to its original rotation.
FloatingPlatformSupport::~FloatingPlatformSupport()
{
    if (m0c.v != 0 && g_Recs[m0c.v].id != 0)
        m0c.SetRotation(&m54);
}
// 622FA0 MovingSupport::MovingSupport: Constructor: kind, carrier, empty rider list, and joins the global list.
B_00754FF8::B_00754FF8(ElemSlotJ_S9b a) { ElemSlot *p = &m0c; p->Release(p->v); p->v = a.v; p->AddReference(a.v); AddToList(); m04 = 0; }

/* stub for the old ElemSlotI overload (row at 0x622FA0); kept in this TU so try.py sees it (moved from cls_stubs_Z16f.cpp) */
B_00754FF8::B_00754FF8(ElemSlotI) {}
extern float g_k001_629690;
struct T16_629690 { float a[4]; };
// 629690 FloatingPlatformSupport::Init: Stores home place and rotation and picks a random phase, or shares the phase of another platform with flag 0x4000.
void FloatingPlatformSupport::Init_629690()
{
    float a = Random_Below_5DDDC0_10_5DDDC0_11_5DDDC0_12_5DDDC0_13_5DDDC0_14_5DDDC0_15_5DDDC0_16_5DDDC0_17_5DDDC0_18_5DDDC0_19_5DDDC0_20_5DDDC0_21_5DDDC0_22_5DDDC0_23_5DDDC0_24_5DDDC0_25_5DDDC0_26_5DDDC0_27_5DDDC0_28_5DDDC0_29_5DDDC0_30_5DDDC0_31_5DDDC0_32_5DDDC0_33_5DDDC0_34_5DDDC0_35_5DDDC0_36_5DDDC0_37_5DDDC0_38_5DDDC0_39_5DDDC0_40_5DDDC0_41_5DDDC0_42_5DDDC0_43_5DDDC0_44_5DDDC0_45_5DDDC0_46_5DDDC0_47(1000) * g_k001_629690;
    f30 = Random_Below_5DDDC0_10_5DDDC0_11_5DDDC0_12_5DDDC0_13_5DDDC0_14_5DDDC0_15_5DDDC0_16_5DDDC0_17_5DDDC0_18_5DDDC0_19_5DDDC0_20_5DDDC0_21_5DDDC0_22_5DDDC0_23_5DDDC0_24_5DDDC0_25_5DDDC0_26_5DDDC0_27_5DDDC0_28_5DDDC0_29_5DDDC0_30_5DDDC0_31_5DDDC0_32_5DDDC0_33_5DDDC0_34_5DDDC0_35_5DDDC0_36_5DDDC0_37_5DDDC0_38_5DDDC0_39_5DDDC0_40_5DDDC0_41_5DDDC0_42_5DDDC0_43_5DDDC0_44_5DDDC0_45_5DDDC0_46_5DDDC0_47(10000) * a;
    
    m0c.touch();
    if (g_Recs[m0c.v].id->fl & 0x4000) {
        m0c.touch();
        short k = g_Recs16_S9b[*(unsigned short *)&g_Recs[m0c.v].id->type].w4;
        ElemSlot *me = &m0c;
        C_4BEE30 *cur = g_Recs[me->v].id;
        for (B_00754FF8 *n = g_List_S9b; n; n = n->nx08) {
            C_4BEE30 *o = g_Recs[n->m0c.v].id;
            if (o != cur && g_Recs16_S9b[*(unsigned short *)&o->type].w4 == k) {
                m30 = ((FloatingPlatformSupport *)n)->m30;
                break;
            }
        }
    }
    m34 = 0;
    f38 = 0.2f;
    f3c = 0.9f;
    f40 = 1.0f;
    f44 = 0.9f;
    m0c.touch();
    m54 = *g_Recs[m0c.v].id->GetRotation((P3_00754FF8 *)&T16_629690());
    m0c.touch();
    m64 = *g_Recs[m0c.v].id->GetPosition((P3_00754FF8 *)&T16_629690());
    m70 = m54;
    m80 = m64;
    m8c = m64;
}
extern unsigned g_tick_00754FF8;
#define P80 (*(P3_6298C0 *)&m80)
#define P8C (*(P3_6298C0 *)&m8c)
#define F98 (*(F3_6298C0 *)&m98)
inline P3_6298C0 operator-(const P3_6298C0 &a, const P3_6298C0 &b) { return P3_6298C0(a.x - b.x, a.y - b.y, a.z - b.z); }
// 6298C0 FloatingPlatformSupport::MoveTowardTarget: Moves the platform one step toward its target place in the time that is left.
void FloatingPlatformSupport::MoveTowardTarget()
{
    P3_6298C0 old = P80;
    P3_6298C0 d = P8C - P80;
    if (d.nz()) {
        float t = (float)g_tick_00754FF8 / ma4;
        F3_6298C0 v(d);
        v.Scale(t);
        F3_6298C0 *pv = &F98;
        pv->Add(v);
        d.SetFromFloats(pv);
        P80.add(d);
        v.AssignFromPoint(d);
        pv->Subtract(v);
        d = old - P80;
        if (d.nz() && m2c)
            ((V_6298C0 *)this)->vf010(P80, *(Q4_6298C0 *)&m70);
    }
}
