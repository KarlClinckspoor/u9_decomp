#include "usecode/Usecode_5EB4F0.h"
#include "usecode/Usecode_621F40.h"
#include "usecode/Usecode_622350.h"
#include "usecode/Usecode_623040.h"
#include "usecode/Usecode_748998.h"
#include "usecode/Usecode_628500.h"
#include "usecode/ShrineCleansing_62FF00.h"
#include "usecode/Usecode_632270.h"
#include "usecode/Usecode_633410.h"
#include "usecode/Usecode_634520.h"
#include "usecode/Usecode_6351F0.h"
#include "usecode/Usecode_637890.h"

// 005EB4F0: opens the page that belongs to an item type
// 5EB4F0 Usecode_ReadMap: Use handler of the 17 maps: opens the map window with the picture that belongs to the type.
void Slot_5EB4F0h::Usecode_ReadMap() {
    switch (obj()->type) {
    case 0x15df: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 1, g_av_5EB4F0h->m_cc); break;
    case 0x15e0: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 2, g_av_5EB4F0h->m_cc); break;
    case 0x15e1: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 3, g_av_5EB4F0h->m_cc); break;
    case 0x14fd: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 4, g_av_5EB4F0h->m_cc); break;
    case 0x14fe: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 5, g_av_5EB4F0h->m_cc); break;
    case 0x14ff: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 6, g_av_5EB4F0h->m_cc); break;
    case 0x1500: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 7, g_av_5EB4F0h->m_cc); break;
    case 0x164a: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 8, g_av_5EB4F0h->m_cc); break;
    case 0x1649: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 9, g_av_5EB4F0h->m_cc); break;
    case 0x164b: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 10, g_av_5EB4F0h->m_cc); break;
    case 0x164c: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 11, g_av_5EB4F0h->m_cc); break;
    case 0x164d: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 12, g_av_5EB4F0h->m_cc); break;
    case 0x164e: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 13, g_av_5EB4F0h->m_cc); break;
    case 0x164f: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 14, g_av_5EB4F0h->m_cc); break;
    case 0x1650: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 15, g_av_5EB4F0h->m_cc); break;
    case 0x1651: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 16, g_av_5EB4F0h->m_cc); break;
    case 0x1583: new Page_5EB4F0h(g_mgr_5EB4F0h->GetRoot(), 17, g_av_5EB4F0h->m_cc); break;
    }
}

// 621F40 Usecode_ShipAppear: Handler for the appearing or leaving of a ship in the world: makes or removes its Ship object.
void Use_D4a::Usecode_ShipAppear()
{
    if (d == 0) {
        MovingSupport_DeleteByCarrier(Slot_D4a(a, 0));
        return;
    }
    new Carry_D4a(Slot_D4a(a, 0));
    a.obj()->SetProperty(0x4c, 1);
    a.obj()->LinkToAllCells();
}
// 622020 Usecode_TouchShip: Contact handler of a ship: an NPC that steps on is added to the riders, one that steps off is removed.
void Use_D4a::Usecode_TouchShip()
{
    if (b.live() && b.obj()->t < 0x200) {
        if (e == 1) {
            MovingSupport_AddRider(Slot_D4a(a), Slot_D4a(b, 0));
        } else if (e == 0) {
            if (a.obj()->t != 9 || g_1333e80_D4a == 0) MovingSupport_RemoveRider(Slot_D4a(a), Slot_D4a(b, 0));
        }
    }
}
// 622140 Usecode_UseShip: Use handler of a ship: the user takes or leaves the helm; docking only for the Avatar.
void Use_D4a::Usecode_UseShip()
{
    Carry_D4a *c = MovingSupport_FindByCarrier(Slot_D4a(a, 0));
    if (c) {
        int f = 0;
        if (b.obj()->t == 0) f = 1;
        c->ToggleSailing(Slot_D4a(b), f);
    }
}

// 622B10 Ship_ApplySailingView: Sets the wider view (1.5 times the clip ranges, other camera distance) used at the helm.
void __stdcall Ship_ApplySailingView() {
    g_mgr_622b10->c->f450(g_f1333e7c);
    g_mgr_622b10->c->f4b0(g_f1333e78);
    g_mgr_622b10->c->f90(g_i1333e74);
}
// 622B60 Ship_RestoreNormalView: Sets clip ranges and camera distance back to the values stored when the helm was taken.
void __stdcall Ship_RestoreNormalView() {
    g_mgr_622b10->c->f450(g_f1333e68);
    g_mgr_622b10->c->f4b0(g_f1333e70);
    g_mgr_622b10->c->f90(g_i1333e6c);
}
// 622350 ShipCannonball_OnImpact: Callback 4 at the end of the flight of a ship's cannonball: last hit test, then deletes the ball.
void C_622350::ShipCannonball_OnImpact(int, int) {
    if (s.v != 0 && g_Recs_622350[s.v].p != 0) {
        s.AssertValid();
        if ((g_Recs_622350[s.v].p->fl & 0x10) && ShipCannonball_HitNpc(this, w16c, 32.0f, 4))
            return;
        s.Destroy();
    }
}
// 624580 UsecodeEvent::Call: Fills an event with two objects and two numbers and calls a handler method.
void C_624580::Call_624580(void (C_624580::*fn)(), int x, int y, int z, int w) {
    a.set(x);
    b.set(y);
    c = z;
    d = w;
    (this->*fn)();
}
// 6245D0 Usecode_IgnoreEvent: Empty handler of event 0.
void __stdcall Usecode_IgnoreEvent() {}
// 624600 Subtitle_ShowAbove: Shows a text above an object for a number of seconds; returns the window; unused.
Sub_624600 *__fastcall Subtitle_ShowAbove(int a, int b, const char *c, int d, int e) {
    return new Sub_624600(a, b, c, d, e, 1);
}
// 624CE0 Usecode_DamageLight: Damage handler of lights: fire or lightning lights them, cold puts them out.
void C_624580::Usecode_DamageLight() {
    Fx_624ce0 *fx = Process_FindFirstByObject(g_Recs_622350[a.v].p, -1);
    if (d & 0x440) {
        c = 2;
        Usecode_TriggerLight();
        if (fx) fx->fl |= 0x10;
    } else if (d & 0x80) {
        c = 1;
        Usecode_TriggerLight();
        if (fx) fx->fl |= 0x10;
    }
}
// 623CB0 Usecode_AddHandlers: Enters a list of (type, event, handler) in the big handler table and notes the smallest and largest event of each type.
void __fastcall Usecode_AddHandlers(int *tab, char *mn, char *mx, Ent_623cb0 *e) {
    while (e->val != 0) {
        if (e->idx <= g_n_623cb0) {
            tab[e->idx * 16 + e->b] = e->val;
            g_rows_623cb0[e->idx].mask |= (unsigned short)(1 << e->b);
            if ((signed char)mn[e->idx] > e->b) mn[e->idx] = e->b;
            if ((signed char)mx[e->idx] < e->b) mx[e->idx] = e->b;
        }
        e++;
    }
}
// 6253E0 Light_SetFuel: Stores the rest of the burning time of a light in property 7.
void __fastcall Light_SetFuel(int self, ElemSlot_622350 s) {
    s.snd(7, self);
}

// 623040 Usecode_UseOilFlask: Empty use handler of the oil flask; the item does nothing.
void Usecode_UseOilFlask() {}
// 6232B0 Physics_PushArea: Throws the movable objects within a radius away from a point with random strength; those within 1 unit get another push.
void __fastcall Physics_PushArea(int rad, char fl, V3_D4a pos, float power)
{
    Obj_D4a **buf = (Obj_D4a **)operator new(0x4000);
    int n = 0;
    if (fl) {
        ItA_D4a it;
        Obj_D4a *o = it.First(&pos, (float)rad, 3);
        while (o) {
            if (o->fl & 2) {
                buf[n] = o;
                n++;
            }
            if (n >= 0x1000) break;
            o = it.Next();
        }
    } else {
        P3_D4a p(pos);
        ItB_D4a it;
        Obj_D4a *o = it.FirstNear(&p, rad, 3, -1);
        while (o) {
            if (o->fl & 2) {
                buf[n] = o;
                n++;
            }
            if (n >= 0x1000) break;
            o = it.NextNear();
        }
    }
    for (int i = 0; i < n; i++) {
        Body_D4a *b = buf[i]->GetAppearance();
        V3_D4a c, d, e, mn, mx;
        mn = b->mn;
        mx = b->mx;
        c = b->GetWorldCenter();
        d = c - pos;
        if (d.GetLength() < 1.0f) {
            buf[i]->WakePhysics();
            continue;
        }
        d.Normalize();
        float f = Random_FloatRange_4E1B80(0, power);
        d.Scale(power - f);
        e = d.cross(V3_D4a(0, 0, 1.0f));
        e.Normalize();
        if (c.z <= pos.z) e.Scale(f);
        else e.Scale(-f);
        e.Scale(buf[i]->GetWeight());
        buf[i]->ApplyImpulse(d, e);
    }
#if U9_VER >= 118    // 1.07 does not free the list (16384 bytes at each call)
    operator delete(buf);
}

#else
    }

#endif
    // 623A90 Usecode_QueryRoundShield: Handler for a question about the round shield: answers property 1 with 1.
int __fastcall Usecode_QueryRoundShield(int, int k, int *p, int, int)
{
    switch (k) { case 1: *p = 1; return 1; }
    return 0;
}
// 623AB0 Usecode_FlamingSwordAppear: Empty handler for the appearing of the Flaming Sword.
void Usecode_FlamingSwordAppear() {}
// 623AC0 Usecode_FrostSwordAppear: Handler for the appearing of the Sword of Frost: gives it its frost effect.
void Do_D4a::Usecode_FrostSwordAppear()
{
    if (d && (a.obj()->fl & 0x10))
        Effect_SpawnOnObject(0x2b, 0, Slot_D4a(a), 4.0f, 15.0f, 10.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
}
// 623B40 Usecode_DefaultUse: Use handler of all types without their own: runs the trigger script of the object.
void Do_D4a::Usecode_DefaultUse() { g_Scr_D4a->Trigger_RunScript(g_Recs_D4a[a.v].p, 0, 0); }
// 6242E0 not named: Empty function, called by unused code only.
void f6242e0_D4a() {}
// 6242F0 not named: Creates a new object of an empty helper class and returns it; ignores its five arguments; unused.
Zz_D4a *__stdcall f6242f0_D4a(int, int, int, int, int) { return new Zz_D4a; }
// 624320 not named: Empty function that takes an object reference and a number; unused.
void __stdcall f624320_D4a(Slot_D4a, int) {}
// 624340 not named: Empty function that takes an object reference and two numbers; unused.
void __stdcall f624340_D4a(Slot_D4a, int, int) {}
// 624360 not named: Empty function, unused.
void f624360_D4a() {}
// 6244D0 UsecodeEvent::CallWithObjects: Fills an event with two object references and two numbers and calls a handler method; unused.
void Do_D4a::CallWithObjects(Fn_D4a fn, Slot_D4a s, Slot_D4a t, int x, int y)
{
    a = s;
    b = t;
    d = x;
    e = y;
    (this->*fn)();
}
// 6245E0 Usecode_StartFight: Makes one NPC attack another one; unused.
void __stdcall Usecode_StartFight(int x, int y) { g_NpcM_D4a->StartFight(x, y); }
// 624750 Usecode_UseLight: Use handler of torches and lamps: switches the light on or off, or runs the trigger if this type cannot be switched.
void Do_D4a::Usecode_UseLight()
{
    Light_D4a ts;
    int on = 0;
    Light_GetTypeInfo(g_Recs_D4a[a.v].p, &ts);
    if (a.obj()->fl & 0x4000) on = 1;
    if ((!on && !ts.m24) || (on && !ts.m28)) g_Scr_D4a->Trigger_RunScript(g_Recs_D4a[a.v].p, 0, 0);
    else Usecode_TriggerLight();
}
// 624A80 Usecode_LightAppear: Handler for the appearing or leaving of a light in the world: starts its Torch process and flames, or removes process, light and flames.
void Do_D4a::Usecode_LightAppear()
{
    if (a.obj()->fl & 0x40) return;
    if (g_torch_D4a == 0xffff) {
        Item38_D4a it;
        g_Rd38_D4a->FindByName(s_torch_D4a, &it);
        g_torch_D4a = it.m0;
        Item28_D4a r;
        g_Rd28_D4a->FindByName(s_res0_D4a, &r);
        g_off_D4a = r.m0;
        g_Rd28_D4a->FindByName(s_res1_D4a, &r);
        g_on_D4a = r.m0;
    }
    Light_D4a ts;
    Light_GetTypeInfo(g_Recs_D4a[a.v].p, &ts);
    if (d) {
        Body_D4a *b = a.obj()->GetAppearance();
        if (b) b->UpdatePose(0, 0);
        new Torch_D4a(Slot_D4a(a, 0));
        if (a.obj()->fl & 0x18000) {
            int t = ts.m0;
            Light_SetFuel(t, Slot_D4a(a));
            a.obj()->clrf(0xfffeffff);
        }
        if (a.obj()->fl & 0x4000) Light_TurnOn(Slot_D4a(a, 0));
        else Light_TurnOff(Slot_D4a(a, 0));
    } else {
        Process_StopByObject(g_Recs_D4a[a.v].p, 0x46);
        Light_RemoveFromItem(0, Slot_D4a(a));
        Light_RemoveFlames(Slot_D4a(a, 0));
    }
}

/* Pk_O6f: vf000 4D13A0 added to fun_00624370 */
/* Pk_S5e: fun_00624370 (S5e_sonnet) */
Hub_CD *g_Hub_CD;
Npc_CD *g_npc_CD;
Ent_CD *g_enttbl_CD;
Reg_CD *g_Reg_CD;
Hub_CD *g_aad8_CD[512];
R16_CDE *g_R16_CDE;
int g_Flag_CDE;
int g_Tbl_CDE[64];
typedef void (__fastcall *Hnd_CDE)(Ev_CDE *);
// 624370 Usecode_SendEvent: Sends an event (0 to 15) to an object: takes the handler of its type, of a base type or the default and calls it with object, partner, amount and damage type.
void ObjectStore::Usecode_SendEvent(int n, int a, int b, int c, int d)
{
    unsigned mask = 1 << n;
    if (g_Flag_CDE) {
        Hnd_CDE h;
        if (mask & wE) {
            h = (Hnd_CDE)(*(int **)this)[n];
        } else {
            unsigned short x = w4;
            int found = 0;
            do {
                R16_CDE *e = &g_R16_CDE[x];
                if (mask & e->wE) {
                    h = (Hnd_CDE)e->tbl[n];
                    found = 1;
                } else {
                    if (x == e->w4) break;
                    x = e->w4;
                }
            } while (!found);
            if (!found) h = (Hnd_CDE)g_Tbl_CDE[n];
        }
        if (h) {
            Ev_CDE *e = new Ev_CDE();
            e->a.set(a);
            e->b.set(b);
            e->m0c = c;
            e->m10 = d;
            h(e);
            if (e) delete e;
        }
    }
}
// the registers of 4D13A0 need 183 or more declarations before it (rule 176)
typedef int pz0;
typedef int pz1;
typedef int pz2;
typedef int pz3;
typedef int pz4;
typedef int pz5;
typedef int pz6;
typedef int pz7;
typedef int pz8;
typedef int pz9;
typedef int pz10;
typedef int pz11;
typedef int pz12;
typedef int pz13;
typedef int pz14;
typedef int pz15;
typedef int pz16;
typedef int pz17;
typedef int pz18;
typedef int pz19;
typedef int pz20;
typedef int pz21;
typedef int pz22;
typedef int pz23;
typedef int pz24;
typedef int pz25;
typedef int pz26;
typedef int pz27;
typedef int pz28;
typedef int pz29;
typedef int pz30;
typedef int pz31;
typedef int pz32;
typedef int pz33;
typedef int pz34;
typedef int pz35;
typedef int pz36;
typedef int pz37;
typedef int pz38;
typedef int pz39;
typedef int pz40;
typedef int pz41;
typedef int pz42;
typedef int pz43;
typedef int pz44;
typedef int pz45;
typedef int pz46;
typedef int pz47;
typedef int pz48;
typedef int pz49;
typedef int pz50;
typedef int pz51;
typedef int pz52;
typedef int pz53;
typedef int pz54;
typedef int pz55;
typedef int pz56;
typedef int pz57;
typedef int pz58;
typedef int pz59;
typedef int pz60;
typedef int pz61;
typedef int pz62;
typedef int pz63;
typedef int pz64;
typedef int pz65;
typedef int pz66;
typedef int pz67;
typedef int pz68;
typedef int pz69;
typedef int pz70;
typedef int pz71;
typedef int pz72;
typedef int pz73;
typedef int pz74;
typedef int pz75;
typedef int pz76;
typedef int pz77;
typedef int pz78;
typedef int pz79;
typedef int pz80;
typedef int pz81;
typedef int pz82;
typedef int pz83;
typedef int pz84;
typedef int pz85;
typedef int pz86;
typedef int pz87;
typedef int pz88;
typedef int pz89;
typedef int pz90;
typedef int pz91;
typedef int pz92;
typedef int pz93;
typedef int pz94;
typedef int pz95;
typedef int pz96;
typedef int pz97;
typedef int pz98;
typedef int pz99;
typedef int pz100;
typedef int pz101;
typedef int pz102;
typedef int pz103;
typedef int pz104;
typedef int pz105;
typedef int pz106;
typedef int pz107;
typedef int pz108;
typedef int pz109;
typedef int pz110;
typedef int pz111;
typedef int pz112;
typedef int pz113;
typedef int pz114;
typedef int pz115;
typedef int pz116;
typedef int pz117;
typedef int pz118;
typedef int pz119;
typedef int pz120;
typedef int pz121;
typedef int pz122;
typedef int pz123;
typedef int pz124;
typedef int pz125;
typedef int pz126;
typedef int pz127;
typedef int pz128;
typedef int pz129;
typedef int pz130;
typedef int pz131;
typedef int pz132;
typedef int pz133;
typedef int pz134;
typedef int pz135;
typedef int pz136;
typedef int pz137;
typedef int pz138;
typedef int pz139;
typedef int pz140;
typedef int pz141;
typedef int pz142;
typedef int pz143;
typedef int pz144;
typedef int pz145;
typedef int pz146;
typedef int pz147;
typedef int pz148;
typedef int pz149;
typedef int pz150;
typedef int pz151;
typedef int pz152;
typedef int pz153;
typedef int pz154;
typedef int pz155;
typedef int pz156;
typedef int pz157;
typedef int pz158;
typedef int pz159;
typedef int pz160;
typedef int pz161;
typedef int pz162;
typedef int pz163;
typedef int pz164;
typedef int pz165;
typedef int pz166;
typedef int pz167;
typedef int pz168;
typedef int pz169;
typedef int pz170;
typedef int pz171;
typedef int pz172;
typedef int pz173;
typedef int pz174;
typedef int pz175;
typedef int pz176;
typedef int pz177;
typedef int pz178;
typedef int pz179;
typedef int pz180;
typedef int pz181;
typedef int pz182;
typedef int pz183;
typedef int pz184;
typedef int pz185;
typedef int pz186;
typedef int pz187;
typedef int pz188;
typedef int pz189;
typedef int pz190;
typedef int pz191;
typedef int pz192;
typedef int pz193;
typedef int pz194;
typedef int pz195;
typedef int pz196;
typedef int pz197;
typedef int pz198;
typedef int pz199;
typedef int pz200;
typedef int pz201;
typedef int pz202;
typedef int pz203;
typedef int pz204;
typedef int pz205;
typedef int pz206;
typedef int pz207;
typedef int pz208;
typedef int pz209;
typedef int pz210;
typedef int pz211;
typedef int pz212;
typedef int pz213;
typedef int pz214;
typedef int pz215;
typedef int pz216;
typedef int pz217;
typedef int pz218;
typedef int pz219;
typedef int pz220;
typedef int pz221;
typedef int pz222;
typedef int pz223;
typedef int pz224;
typedef int pz225;
typedef int pz226;
typedef int pz227;
typedef int pz228;
typedef int pz229;
typedef int pz230;
typedef int pz231;
typedef int pz232;
typedef int pz233;
typedef int pz234;
typedef int pz235;
typedef int pz236;
typedef int pz237;
typedef int pz238;
typedef int pz239;
typedef int pz240;
typedef int pz241;
typedef int pz242;
typedef int pz243;
typedef int pz244;
typedef int pz245;
typedef int pz246;
typedef int pz247;
typedef int pz248;
typedef int pz249;

int ObjectStore::AllocPages(int a, int b, Seg_CD *s)
{
    Blk_CD *blk;
    if (s->f1c == 0) {
        if (s->f0 != 0 && s->f4 <= s->f8 - 0x4000) {
            Blk_CD *cur;
            int v;
            blk = (Blk_CD *)VirtualAlloc(s->f0 + s->f4, 0x4000, 0x1000, 4);
            s->f1c = s->f4 + 1;
            cur = blk;
            s->f4 += 0x4000;
            v = s->f1c;
            v += 0x1000;
            for (int i = 0; i < 4; i++) {
                if (i == 3)
                    cur->f0 = 0;
                else
                    cur->f0 = v;
                v += 0x1000;
                cur->Init_4D1490(a, b, s->f14, s->f0);
                cur = cur->f0 ? (Blk_CD *)(s->f0 + cur->f0 - 1) : 0;
            }
        }
    } else {
        blk = (Blk_CD *)(s->f0 + s->f1c - 1);
        blk->Init_4D1490(a, b, s->f14, s->f0);
    }
    int r = s->f1c;
    if (r) {
        s->f1c = blk->f0;
        blk->f0 = 0;
        return r;
    }
    return 0;
}

#define REC g_Recs_622350[a.v].p
#define FL (((OwnD_6247d0 *)REC)->fl)
// 6247D0 Usecode_TriggerLight: Trigger handler of lights: 0 switch over, 1 off, 2 on, 4 flicker for 750 ms, 8 burnt out, 16 new fuel.
void C_624580::Usecode_TriggerLight() {
    TS_6247d0 ts;
    Light_GetTypeInfo_624D60(REC, &ts);
    FxB_6247d0 *fx = (FxB_6247d0 *)Process_FindFirstByObject(REC, -1);
    char bl;
    switch (c) {
    case 0:
        a.AssertValid();
        if (FL & 0x4000) {
            Light_TurnOff(ElemSlot_622350(a, 0));
            bl = g_b1334290;
            Light_PlaySound(bl, ElemSlot_622350(a));
            if (fx) fx->fl |= 0x10;
        } else {
            Light_TurnOn(ElemSlot_622350(a, 0));
            bl = g_b1334294;
            Light_PlaySound(bl, ElemSlot_622350(a));
            if (fx) fx->fl |= 0x10;
        }
        break;
    case 1:
        a.AssertValid();
        if (FL & 0x4000) {
            Light_TurnOff(ElemSlot_622350(a, 0));
            bl = g_b1334290;
            Light_PlaySound(bl, ElemSlot_622350(a));
            if (fx) fx->fl |= 0x10;
        }
        break;
    case 2:
        a.AssertValid();
        if (!(FL & 0x4000)) {
            Light_TurnOn(ElemSlot_622350(a, 0));
            bl = g_b1334294;
            Light_PlaySound(bl, ElemSlot_622350(a));
            if (fx) fx->fl |= 0x10;
        }
        break;
    case 4:
        a.AssertValid();
        if ((FL & 0x4000) && ts.i1c && fx) {
            fx->fl |= 4; 
            fx->tick = g_GetTickCount();
            fx->w = 0x2ee;
            Light_RemoveFromItem(0, ElemSlot_622350(fx->s));
            Light_CreateForItem(0, ElemSlot_622350(fx->s), 2.0f);
            fx->SetFlameHeight(2.0f);
        }
        break;
    case 8:
        Light_SetFuel(0, ElemSlot_622350(a));
        Light_TurnOff(ElemSlot_622350(a, 0));
        bl = g_b1334290;
        Light_PlaySound(bl, ElemSlot_622350(a));
        break;
    case 16: {
        int t0 = ts.i0;
        Light_SetFuel(t0, ElemSlot_622350(a)); }
        break;
    }
}

/* D4b: unused functions 628500-62B770 */
// 628500 Light_SwitchOnInRadius: Switches on all lights within a radius of a place, at most 511; unused.
void __fastcall Light_SwitchOnInRadius(const V3_D4b &pos, int r)
{
    Obj_D4b *buf[512];
    Iter_D4b it;
    int n = it.CollectOfTypeNear(buf, 0x1ff, IV_D4b(pos), r, 0x240, 3);
    for (int i = 0; i < n; i++)
        g_R16_D4b[buf[i]->w0a].Usecode_SendEvent(2, buf[i], 0, 2, 0);
}
// 628570 Light_FlickerInRadius: Makes all lights within a radius of a place flicker, at most 511.
void __fastcall Light_FlickerInRadius(const V3_D4b &pos, int r)
{
    Obj_D4b *buf[512];
    Iter_D4b it;
    int n = it.CollectOfTypeNear(buf, 0x1ff, IV_D4b(pos), r, 0x240, 3);
    for (int i = 0; i < n; i++)
        g_R16_D4b[buf[i]->w0a].Usecode_SendEvent(2, buf[i], 0, 4, 0);
}
// 628A80 Torch::MarkLit: Sets the flag "lit" of the torch; unused.
void Torch_D4b::MarkLit() { mf0 |= 1; }
// 628A90 Torch::MarkUnlit: Clears the flag "lit" of the torch; unused.
void Torch_D4b::MarkUnlit() { mf0 &= ~1; }
// 628AA0 Torch::StartFlicker: Starts a flicker of 750 ms with double brightness.
void Torch_D4b::StartFlicker()
{
    mf0 |= 4;
    me8 = GetTickCount();
    mec = 750;
    Light_RemoveFromItem(0, md8);
    Light_CreateForItem(0, md8, 2.0f);
    SetFlameHeight(2.0f);
}
// 629C80 Usecode_TouchFloatingPlatform: Contact handler of the floating platform: a new rider gets on and script 0 runs; at the end of the contact script 1 runs.
void Item_D4b::Usecode_TouchFloatingPlatform()
{
    if (m4.live()) {
        if (m10 == 1) {
            if (MovingSupport_AddRider(*this, m4))
                g_Trig_D4b->Trigger_RunScript(o(), 0, 0);
        } else if (m10 == 0) {
            if (MovingSupport_RemoveRider(*this, m4))
                g_Trig_D4b->Trigger_RunScript(o(), 1, 0);
        }
    }
}
// 629D70 Usecode_FloatingPlatformAppear: Appear handler of the floating platform: makes its moving support, or deletes it when the platform leaves.
void Item_D4b::Usecode_FloatingPlatformAppear()
{
    if (mc == 0)
        MovingSupport_DeleteByCarrier(*this);
    else
        new Mover_754FF8_D4b(*this);
}
// 62A940 Usecode_FloatingLanternAppear: Appear handler of the floating lanterns: gives them a colored light of radius 400 and their mover.
void Item_D4b::Usecode_FloatingLanternAppear()
{
    if (mc == 0) {
        g_Lights_D4b.RemoveLightOfObject(*this, 0);
        return;
    }
    new Lanthorn_D4b(*this);
    unsigned char r, g, b;
    switch (obj()->w0a) {
    case 0x3f8: r = 0xff; g = 0x20; b = 0x20; break;
    case 0x3f7: case 0xe30: r = 0xff; g = 0xff; b = 0x20; break;
    case 0xe33: g = 0x20; b = 0x20; r = 0xff; break;
    case 0x3fa: case 0xe32: r = 0xff; g = 0x20; b = 0xff; break;
    case 0x3f9: case 0xe31: r = 0x20; g = 0xff; b = 0x40; break;
    }
    V3_D4b pos(obj()->GetPosition());
    Light_D4b *l = new Light_D4b(r, g, b, pos, 0.0f, 400.0f, 0);
    g_Lights_D4b.AttachLight(l, *this, 0);
}
// 62B5B0 Usecode_LiftAppear: Appear handler of the lift: makes its moving support, or deletes it when the lift leaves.
void Item_D4b::Usecode_LiftAppear()
{
    if (mc == 0)
        MovingSupport_DeleteByCarrier(*this);
    else
        new Mover_755088_D4b(*this);
}
// 62B650 Usecode_TouchLift: Contact handler of the lift: adds the rider and runs the script for stepping on or off.
void Item_D4b::Usecode_TouchLift()
{
    if (m4.live()) {
        if (m10 == 1) {
            if (MovingSupport_AddRider(*this, m4))
                g_Trig_D4b->Trigger_RunScript(o(), 0, 0);
        } else if (m10 == 0) {
            if (MovingSupport_RemoveRider(*this, m4))
                g_Trig_D4b->Trigger_RunScript(o(), 1, 0);
        }
    }
}
// 62B770 Usecode_LeaveLevitationDisc: Contact handler of the levitation disc: at the end of a contact runs script 1.
void Item_D4b::Usecode_LeaveLevitationDisc()
{
    if (m4.live()) {
        if (m10 == 0) {
            MovingSupport_RemoveRider(*this, m4);
            g_Trig_D4b->Trigger_RunScript(o(), 1, 0);
        }
    }
}

/* Family of 0x62D180 (124 B): 10 members byte-matched from one template
 * (famgen.py; template 62D180.cpp). Shared declarations first. */
void *operator new(unsigned int);
#define FAMIMM(off, v, s, w) (v)
struct ElemSlot {
    int v;
    ElemSlot(const ElemSlot &);
    void Release(int);
    ~ElemSlot() { Release(v); v = 0; }
};

class C62D180 {
public:
    char body[0xf0];
    C62D180(ElemSlot a, ElemSlot b, int x);
};
C62D180::C62D180(ElemSlot, ElemSlot, int) {}
struct Maker62D180 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D180 Usecode_DrinkBlackPotion: Use handler of the black potion: drinks it, which makes the user invisible.
void Maker62D180::FUN_0062d180()
{
    new C62D180(a, b, 0x0);
}

class C62D200 {
public:
    char body[0xf0];
    C62D200(ElemSlot a, ElemSlot b, int x);
};
C62D200::C62D200(ElemSlot, ElemSlot, int) {}
struct Maker62D200 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D200 Usecode_DrinkBluePotion: Use handler of the blue potion: drinks it, which gives Mana Breath.
void Maker62D200::FUN_0062d180()
{
    new C62D200(a, b, 0x1);
}

class C62D280 {
public:
    char body[0xf0];
    C62D280(ElemSlot a, ElemSlot b, int x);
};
C62D280::C62D280(ElemSlot, ElemSlot, int) {}
struct Maker62D280 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D280 Usecode_DrinkGreenPotion: Use handler of the green potion: drinks it, which poisons the user.
void Maker62D280::FUN_0062d180()
{
    new C62D280(a, b, 0x2);
}

class C62D300 {
public:
    char body[0xf0];
    C62D300(ElemSlot a, ElemSlot b, int x);
};
C62D300::C62D300(ElemSlot, ElemSlot, int) {}
struct Maker62D300 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D300 Usecode_DrinkOrangePotion: Use handler of the orange potion: drinks it, which fills the mana.
void Maker62D300::FUN_0062d180()
{
    new C62D300(a, b, 0x3);
}

class C62D380 {
public:
    char body[0xf0];
    C62D380(ElemSlot a, ElemSlot b, int x);
};
C62D380::C62D380(ElemSlot, ElemSlot, int) {}
struct Maker62D380 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D380 Usecode_DrinkPurplePotion: Use handler of the purple potion: drinks it, which makes the user invulnerable for a short time.
void Maker62D380::FUN_0062d180()
{
    new C62D380(a, b, 0x4);
}

class C62D400 {
public:
    char body[0xf0];
    C62D400(ElemSlot a, ElemSlot b, int x);
};
C62D400::C62D400(ElemSlot, ElemSlot, int) {}
struct Maker62D400 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D400 Usecode_DrinkRedPotion: Use handler of the red potion: drinks it, which cures.
void Maker62D400::FUN_0062d180()
{
    new C62D400(a, b, 0x5);
}

class C62D480 {
public:
    char body[0xf0];
    C62D480(ElemSlot a, ElemSlot b, int x);
};
C62D480::C62D480(ElemSlot, ElemSlot, int) {}
struct Maker62D480 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D480 Usecode_DrinkYellowPotion: Use handler of the yellow potion: drinks it, which heals a little.
void Maker62D480::FUN_0062d180()
{
    new C62D480(a, b, 0x6);
}

class C62D500 {
public:
    char body[0xf0];
    C62D500(ElemSlot a, ElemSlot b, int x);
};
C62D500::C62D500(ElemSlot, ElemSlot, int) {}
struct Maker62D500 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D500 Usecode_DrinkWhitePotion: Use handler of the white potion: drinks it, which gives Infernal Armor.
void Maker62D500::FUN_0062d180()
{
    new C62D500(a, b, 0x7);
}

class C62D580 {
public:
    char body[0xf0];
    C62D580(ElemSlot a, ElemSlot b, int x);
};
C62D580::C62D580(ElemSlot, ElemSlot, int) {}
struct Maker62D580 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D580 Usecode_DrinkSerpentwyne: Use handler of the Serpentwyne: drinks it, which restores everything.
void Maker62D580::FUN_0062d180()
{
    new C62D580(a, b, 0x8);
}

class C62D600 {
public:
    char body[0xf0];
    C62D600(ElemSlot a, ElemSlot b, int x);
};
C62D600::C62D600(ElemSlot, ElemSlot, int) {}
struct Maker62D600 {
    ElemSlot a;
    ElemSlot b;
    void FUN_0062d180();
};
// 62D600 Usecode_DrinkSerpentVenom: Use handler of the serpent venom: drinks it, which starts the venom effect.
void Maker62D600::FUN_0062d180()
{
    new C62D600(a, b, 0x9);
}

/* D4b: unused functions 631090-633400 */
// 631090 Usecode_IgnoreUse: Use handler that does nothing, so that the default use of the type is switched off.
void __stdcall Usecode_IgnoreUse() {}
// 6313E0 Usecode_PortcullisAppear: Appear handler of the portcullis: puts it at its stored height and clears the mark of a running movement.
void Item_D4b::Usecode_PortcullisAppear()
{
    if (mc) {
        obj()->MaskFlags(0xffff7fff);
        int z = getprop(0x3d);
        if (!z) {
            z = obj()->GetPosition().z;
            snd(0x3d, z);
        }
        P3_D4b p = obj()->GetPosition();
        if (obj()->flags & 0x4000)
            z += 124;
        p.z = z;
        new Teleport_D4b(*this, p, 0);
    }
}
// 631F60 Usecode_SlidingPortcullisAppear: Appear handler of the sliding portcullis: stores its home place in properties, or puts it there.
void Item_D4b::Usecode_SlidingPortcullisAppear()
{
    if (mc) {
        if (getprop(0x3d) == 0) {
            // the home position is kept in three int properties, as the bits of the floats
            V3_D4b h(obj()->GetPosition());
            snd(0x3d, *(int *)&h.x);
            snd(0x41, *(int *)&h.y);
            snd(0x40, *(int *)&h.z);
        }
        int a = getprop(0x3d);
        int b = getprop(0x41);
        int c = getprop(0x40);
        V3_D4b home(*(float *)&a, *(float *)&b, *(float *)&c);
        float dist = 180.0f;
        V3_D4b dir;
        switch (obj()->flags & 0x18000) {
        case 0: dir = V3_D4b(0, 0, 1); break;
        case 0x8000: dir = V3_D4b(0, 0, -1); dist = 240.0f; break;
        case 0x18000: dir = V3_D4b(-1, 0, 0); break;
        case 0x10000: dir = V3_D4b(1, 0, 0); break;
        }
        dir.Scale(dist);
        V3_D4b to;
        dir.RotatedBy(&to, obj()->GetRotation());
        to.Add(home);
        if (!(obj()->flags & 0x4000))
            to = home;
        new Teleport_D4b(*this, IV_D4b(to), 0);
    }
}
// 632550 Usecode_LeverAppear: Appear handler of the lever: turns its handle by 60 degrees if the lever is on.
void Item_D4b::Usecode_LeverAppear()
{
    if (mc) {
        if (obj()->flags & 0x4000) {
            int s = g_Sect_D4b->FindId(s_Sect_1_D4b);
            if (s) {
                Hold_D4b *h = obj()->GetAppearance();
                Joint_D4b *j = h->FindElement(s, 0, 0);
                if (j) {
                    V3_D4b ax(1, 0, 0);
                    Q16_D4b q;
                    q.SetAxisAngle(ax, 1.04719758f);
                    j->SetRotation(&q);
                }
            }
        }
    }
}
// 632600 Usecode_UseLever: Use handler of the lever: throws it to the other side.
void Item_D4b::Usecode_UseLever() { mc = 6; Usecode_TriggerLever(); }
// 632C40 Usecode_TouchTriggerArea: Contact handler of the trigger area: runs its script, and for shrine areas checks glyph and relic.
void Item_D4b::Usecode_TouchTriggerArea()
{
    if (g_Av_D4b->mf8 && (obj()->flags & 0x10000))
        return;
    if (m10 != 0 && m10 != 1)
        return;
    int on = 0;
    if (m10 == 0)
        on = 1;
    if (!on && (obj()->flags & 0x4000))
        return;
    if (on == 1 && (obj()->flags & 0x8000))
        return;
    unsigned c = obj()->GetLinkNumber();
    if (c > 65000) {
        for (int i = 0; g_Shrines_D4b[i]; i += 4) {
            if (g_Shrines_D4b[i] == c) {
                unsigned t = m4.obj()->w0a;
                unsigned mask = 0;
                if (t == g_Shrines_D4b[i + 2]) mask = 0x10000;
                if (t == g_Shrines_D4b[i + 3]) mask = 0x20000;
                if (!mask)
                    return;
                Obj_D4b *s = Map_FindByClassAndLinkNear(g_Av_D4b->mcc, c, g_Shrines_D4b[i + 1], obj()->GetPosition(), 0x500);
                if (!s)
                    return;
                if (!on) {
                    s->AddFlags(mask);
                    g_Win_D4b->GetRoot()->mb8 = 0;
                    if ((s->flags & 0x30000) == 0x30000)
                        g_Trig_D4b->Trigger_RunScript(o(), 2, 0);
                    else
                        g_Trig_D4b->Trigger_RunScript(o(), 3, 0);
                } else
                    s->MaskFlags(~mask);
                return;
            }
        }
    } else {
        unsigned p = getprop(0x40);
        if (!p || !m4.o())
            return;
        switch (p & 3) {
        case 3:
            if (m4.obj()->GetLinkNumber() != c)
                return;
            break;
        case 1: case 2:
            if (m4.obj()->w0a != 0)
                return;
            break;
        }
        g_Trig_D4b->Trigger_RunScript(o(), on, 0);
    }
}
// 632EF0 Usecode_TouchDetectorArea: Contact handler of the detector area: sets story flags for wizard eye, Avatar and teleport marker, or runs the script for the Avatar.
void Item_D4b::Usecode_TouchDetectorArea()
{
    if (g_Av_D4b->mf8 && (obj()->flags & 0x10000))
        return;
    if (m10 != 0 && m10 != 1)
        return;
    int on = 0;
    if (m10 == 0)
        on = 1;
    if (!on && (obj()->flags & 0x4000))
        return;
    if (on == 1 && (obj()->flags & 0x8000))
        return;
    obj()->GetLinkNumber();
    int p = getprop(0x40);
    if (!p || !m4.o())
        return;
    switch (p & 3) {
    case 0:
        if (m4.obj()->w0a != 0)
            return;
        break;
    case 1:
        if (m4.obj()->w0a == 0xea) {
            if (!on)
                g_Flags_D4b->Set_6159F0(0x2ef, 1);
            else
                g_Flags_D4b->Set_6159F0(0x2ef, 0);
            return;
        }
        if (m4.obj()->w0a == 0) {
            if (!on)
                g_Flags_D4b->Set_6159F0(0x2f0, 1);
            else
                g_Flags_D4b->Set_6159F0(0x2f0, 0);
            return;
        }
        if (m4.obj()->w0a == 0x168f) {
            if (!on)
                g_Flags_D4b->Set_6159F0(0x2f1, 1);
            else
                g_Flags_D4b->Set_6159F0(0x2f1, 0);
        }
        return;
    case 2:
    case 3:
        return;
    }
    g_Trig_D4b->Trigger_RunScript(o(), on, 0);
}
// 6331F0 Usecode_DamageFireMissile: Damage handler of the fire missile: removes it for some values of the damage event.
void Item_D4b::Usecode_DamageFireMissile() { if (mc & 0x82) Destroy(); }
// 633400 Usecode_TouchArcheryTarget: Empty contact handler of an archery target.
void __stdcall Usecode_TouchArcheryTarget() {}

// 632180 Usecode_TriggerSlidingPortcullis: Trigger handler of the sliding portcullis: 0 opens, 1 closes, 2 changes.
void Use_62FF00::Usecode_TriggerSlidingPortcullis()
{
    AssertValid();
    if (g_Recs_62FF00[v].id->flags & 0x20000)
        return;
    char b = 0;
    AssertValid();
    if (g_Recs_62FF00[v].id->flags & 0x4000)
        b = 1;
    switch (mc & 3) {
    case 0:
        if (!b)
            SlidingPortcullis_Open();
        return;
    case 1:
        if (b)
            SlidingPortcullis_Close();
        return;
    case 2:
        if (b)
            SlidingPortcullis_Close();
        else
            SlidingPortcullis_Open();
        return;
    }
}

// 6331C0 Usecode_TriggerFloorSwitch: Trigger handler of the floor switch: gives it the pressed type 0x6A3 without running a script.
void Use_632270::Usecode_TriggerFloorSwitch()
{
    AssertValid();
    g_Recs[v].id->w0a = 0x6a3;
    SetType(0x6a3);
}
// 633200 Usecode_TouchFireMissile: Contact handler of the fire missile: does fire damage of property 0x10 to what it touches.
void Use_632270::Usecode_TouchFireMissile()
{
    if (g_Recs[m4.v].id != 0) {
        m4.AssertValid();
        if (!(g_Recs[m4.v].id->flags & 2))
            return;
    }
    if (m4.live()) {
        int r = getprop(0x10);
        if (r != 0) {
            Obj_632270 *a = g_Recs[v].id;
            m4.AssertValid();
            Obj_632270 *b = g_Recs[m4.v].id;
            int c = (char)r;
            if (c > 0xff)
                c = 0xff;
            g_Recs16[b->w0a].Usecode_SendEvent(6, b, a, c, 0x40);
        }
    }
}
// 6335E0 Usecode_TouchDisc: Contact handler of the disc: runs its script when somebody steps on or off.
void Use_632270::Usecode_TouchDisc()
{
    if (m4.live()) {
        if (g_mgr->mf8 != 0) {
            AssertValid();
            if (g_Recs[v].id->flags & 0x20000)
                return;
        }
        m4.AssertValid();
        if (g_Recs[m4.v].id->w0a != 0) {
            AssertValid();
            if (!(g_Recs[v].id->flags & 0x10000))
                return;
        }
        if (m10 == 1) {
            g_trig->Trigger_RunScript(g_Recs[v].id, 0, 0);
        } else if (m10 == 0) {
            g_trig->Trigger_RunScript(g_Recs[v].id, 1, 0);
        }
    }
}
// 6330F0 Usecode_TouchFloorSwitch: Contact handler of the floor switch: at the start of a contact gives it the pressed type 0x6A3 and runs script 0; options limit it to the Avatar or to creatures.
void Use_632270::Usecode_TouchFloorSwitch()
{
    if (m10 == 1) {
        AssertValid();
        unsigned f = g_Recs[v].id->flags;
        switch ((f >> 15) & 3) {
        case 2:
            m4.AssertValid();
            if (g_Recs[m4.v].id->w0a != 0)
                return;
            break;
        case 1:
            m4.AssertValid();
            if (g_Recs[m4.v].id->w0a > 0x1ff)
                return;
            break;
        }
        if (!(f & 0x4000)) {
            AssertValid();
            g_Recs[v].id->w0a = 0x6a3;
            SetType(0x6a3);
        }
        g_trig->Trigger_RunScript(g_Recs[v].id, 0, 0);
    }
}
// 6332B0 Usecode_HitTarget: Contact handler of targets: runs script 0 when an arrow or a fire missile hits, script 1 for type 0x853.
void Use_632270::Usecode_HitTarget()
{
    if (m4.live()) {
        if (m10 == 1 || m10 == 2) {
            AssertValid();
            if (g_Recs[v].id->flags & 0x4000) {
                AssertValid();
#ifdef U9_JP
                Obj_632270 *c;
#endif
                Obj_632270 *b = g_Recs[v].id;
                m4.AssertValid();
#ifdef U9_JP
                c = g_Recs[m4.v].id;
                if (b->GetLinkNumber() == c->GetLinkNumber())
#else
                if (b->GetLinkNumber() == g_Recs[m4.v].id->GetLinkNumber())
#endif
                    return;
            }
            m4.AssertValid();
            g_Recs[m4.v].id->AddFlags(2);
            m4.AssertValid();
            switch (g_Recs[m4.v].id->w0a) {
            case 0x853:
                g_trig->Trigger_RunScript(g_Recs[v].id, 1, 0);
                m4.Destroy();
                return;
            case 0x512:
            case 0x515:
            case 0x85b:
            case 0x865:
            case 0x109c:
                g_trig->Trigger_RunScript(g_Recs[v].id, 0, 0);
            }
        }
    }
}
// 6339C0 Usecode_CircleOfStonesAppear: Appear handler of the circle of stones: clears its gate number the first time, and removes its open moongate when it leaves.
void Use_632270::Usecode_CircleOfStonesAppear()
{
    if (mc != 0) {
        AssertValid();
        if (!(g_Recs[v].id->flags & 0x4000)) {
            snd(0x41, -1);
            AssertValid();
            g_Recs[v].id->AddFlags(0x4000);
        }
    } else {
        int r = getprop(0x41);
        if (r != -1) {
            Effect_StopByKey(r, 0);
            snd(0x41, -1);
        }
    }
}
// 6340C0 Usecode_TriggerStoneBlock: Trigger handler of the stone block: starts the movement with the given order.
void Use_632270::Usecode_TriggerStoneBlock()
{
    new StoneBlock_6340C0((int *)this);
}
// 632B70 Usecode_TriggerLever: Trigger handler of the lever: starts the turn if the lever is not yet in the ordered position.
void Use_632270::Usecode_TriggerLever()
{
    int t = mc & 3;
    if (t == 0) {
        AssertValid();
        if (g_Recs[v].id->flags & 0x4000)
            return;
    } else if (t == 1) {
        AssertValid();
        if (!(g_Recs[v].id->flags & 0x4000))
            return;
    }
    new Lever_632B70((int *)this);
}

// 633410 Usecode_TriggerCameraMarker: Trigger handler of a camera marker: flies the camera to the marker and its view direction; the order gives time and options.
void Use_633410::Usecode_TriggerCameraMarker()
{
    P3_633410 pos;
    Q_633410 q;
    int a, b, c;
    obj()->GetPosition(&pos);
    obj()->GetRotation(&q);
    q.GetEulerDegrees(&a, &b, &c);
    a += 180;
    while (a > 359) a -= 360;
    float h = a * 0.0174532925f;
    float p = -(b * 0.0174532925f);
    unsigned int prop = getprop(0x3d);
    float r = (float)(prop & 0xffff);
    float s = (float)(prop >> 16);
    pos.z -= 64;
    int ticks = (m0c & 0x7ff) * 500;
    int flags = 0;
    if (m0c & 0x8000) flags |= 1;
    if (m0c & 0x4000) flags |= 2;
    if (m0c & 0x2000) flags |= 4;
    if (m0c & 0x1000) flags |= 8;
    if (m0c & 0x800) flags |= 0x40;
    Obj_633410 *o = g_Recs_633410[v].id;
    new Flight_633410(g_Mgr_633410->mbc, pos.x, pos.y, pos.z, h, p, r, s, ticks, flags, o);
}

/* D4b: 6336A0, older version of the moongate step (65C5B0 + 65C7A0) */
void pad_6336a0_D4b() {}        /* the original is not first in its file */
// 6336A0 Usecode_TouchMoongate: Contact handler of the moongate: sends the traveler to the chosen gate or runs the linked marker script.
void Item_D4b::Usecode_TouchMoongate()
{
    if (m4.obj()->w0a == 0) {
        int gate = getprop(0x3d);
        int fx = getprop(0x41);
        if (gate) {
            QE_D4b q1, q2;
            // STAND-IN, not the original text (user yes 2026-12-23): the original had code here that the compiler threw away.
            // Proof: its unwind table has two states without a cleanup action, the only such table without try blocks in the exe.
            if (0) { Slot_D4b e; Slot_D4b f; e.AssertValid(); }
            Slot_D4b s1;
            Slot_D4b s2;
            gate--;
            if ((unsigned)gate >= 8)
                return;
            Gates_D4b tab;
            V3_D4b here;
            here.AssignFromPoint(obj()->GetPosition());
            V3_D4b at;
            at = tab.e[gate].m10;
            if ((at - here).GetLength() < 256.0f) {
                g_Flags_D4b->Set_6159F0(0x15d, 0);
                Effect_StopByKey_50BEE0_4(fx, 0);
                return;
            } else {
                QT_D4b t;
                int map = Map_GetManager_4DF250_9(tab.e[gate].mc);
                q1 = m4.obj()->GetRotation();
                q2 = *t.SetAxisAngle(V3_D4b(0, 0, 1), 3.1415927f);
                q1 = *Quaternion_Multiply(&t, &q1, &q2);
                int n = tab.e[gate].m4;
                snd(0x3d, 0);
                g_Av_D4b->ChangeMap(map, 0, 0, &at, (Q_D4b *)&q1, 0);
                g_Flags_D4b->Set_6159F0(0x15d, n);
            }
        } else {
            Obj_D4b *g = Object_FindNearestOfType(0x46e, 0x180, obj()->GetPosition(), 0x180, 2, 0, -1);
            if (g) {
                if (m10 == 1)
                    g_Trig_D4b->Trigger_RunScript(g, 0, 0);
                else if (m10 == 0)
                    g_Trig_D4b->Trigger_RunScript(g, 1, 0);
            }
        }
    }
}

// 635D50 UseButtonProcess::Run: Waits 2000 ms, shows the button as released and ends.
void UBP_635CC0::Run_635D50()
{
    m170 += g_tick_634520;
    if (m170 >= 2000) {
        m_d8.AssertValid();
        if (g_Recs_634520[m_d8.v].id->fl14 & 0x10) {
            m_d8.AssertValid();
            Inner_634520 *g = g_Recs_634520[m_d8.v].id->GetAppearance();
            g->SetMaterialFrame(-1, 0);
        }
        vf02C();
    }
}
// 635CC0 UseButtonProcess::Init: Slot 054: runs script 0, shows the button as pressed and starts its time.
void UBP_635CC0::Init_635CC0()
{
    g_wtc_634520->Trigger_RunScript(g_Recs_634520[m_d8.v].id, 0, 0);
    m_d8.AssertValid();
    if (g_Recs_634520[m_d8.v].id->fl14 & 0x10) {
        m_d8.AssertValid();
        Inner_634520 *g = g_Recs_634520[m_d8.v].id->GetAppearance();
        g->SetMaterialFrame(-1, 1);
    }
    m170 = 0;
    vf004();
}
// 635110 FireBallProcess::Init: Slot 054: sets the start place and the flight direction of the fireball.
void FBX_635110::Init_635110()
{
    char tmp[0x10];
    if (p0e0) {
        m_d8.AssertValid();
        if (g_Recs_634520[m_d8.v].id->fl14 & 0x4000) {
            m170 = 0;
            m_d8.AssertValid();
            e0 = *g_Recs_634520[m_d8.v].id->GetRotation(tmp);
            m_d8.AssertValid();
            v184 = *g_Recs_634520[m_d8.v].id->GetPosition(tmp);
            m168 = 0;
            vf004();
        } else {
            vf02C();
        }
    }
}
// 635850 Usecode_TriggerForceField: Trigger handler of the force field: sets one of three states with its opacity.
void X_635850::Usecode_TriggerForceField()
{
    switch (mc) {
    case 2:
        s0.SetProperty(0x20, 0xff);
        s0.AssertValid();
        g_Recs_634520[s0.v].id->MaskFlags(0xffffbfff);
        s0.AssertValid();
        g_Recs_634520[s0.v].id->AddFlags(0x8000);
        return;
    case 1:
        s0.SetProperty(0x20, 0x80);
        s0.AssertValid();
        g_Recs_634520[s0.v].id->MaskFlags(0xffff7fff);
        s0.AssertValid();
        g_Recs_634520[s0.v].id->AddFlags(0x4000);
        return;
    case 0:
        s0.SetProperty(0x20, 0xe6);
        s0.AssertValid();
        g_Recs_634520[s0.v].id->MaskFlags(0xffff3fff);
        return;
    }
}
// 635940 Usecode_ForceFieldAppear: Appear handler of the force field: sets the opacity that fits its state.
void X_635850::Usecode_ForceFieldAppear()
{
    if (mc) {
        s0.AssertValid();
        if (g_Recs_634520[s0.v].id->fl14 & 0x10000) {
            s0.SetProperty(0x20, 0xff);
        } else {
            s0.AssertValid();
            if (g_Recs_634520[s0.v].id->fl14 & 0x4000)
                s0.SetProperty(0x20, 0x80);
            else
                s0.SetProperty(0x20, 0xe6);
        }
        s0.AssertValid();
        g_Recs_634520[s0.v].id->AddFlags(0x1000);
        s0.AssertValid();
        if (g_Recs_634520[s0.v].id->fl14 & 0x10) {
            s0.AssertValid();
            Inner_634520 *g = g_Recs_634520[s0.v].id->GetAppearance();
            g->SetMaterialFrame(-1, 0);
        }
    }
}
// 635ED0 Usecode_TouchTeleporter: Contact handler of the teleporter: runs script 0 at the start and script 1 at the end of a contact.
void X_635850::Usecode_TouchTeleporter()
{
    if (s4.v && g_Recs_634520[s4.v].id) {
        if (g_mgr_634520->mf8) {
            s0.AssertValid();
            if (g_Recs_634520[s0.v].id->fl14 & 0x20000)
                return;
        }
        s4.AssertValid();
        if (g_Recs_634520[s4.v].id->w0a) {
            s0.AssertValid();
            if (!(g_Recs_634520[s0.v].id->fl14 & 0x10000))
                return;
        }
        if (m10 == 1)
            g_wtc_634520->Trigger_RunScript(g_Recs_634520[s0.v].id, 0, 0);
        else if (m10 == 0)
            g_wtc_634520->Trigger_RunScript(g_Recs_634520[s0.v].id, 1, 0);
    }
}

/* Pk_D4c: 006351F0 00635450 00635460 006354A0 00635F90 */
// 6351F0 FireBallProcess::Run: Flies the fireball up to 2000 units, turns it by 135 degrees after a hit and does damage; never created.
void Fbx_D4c::Run_6351F0()
{
    switch (m168) {
    case 0: {
        m184 = m_d8.obj()->pos();
        Hm_D4c m;
        m174.ToMatrixTransposed_Copy2(&m);
        V3_D4c a(0, 2000, 0), b;
        m.xf(&a, &b);
        P3_D4c old = m184;
        m184.x += (int)b.x;
        m184.y += (int)b.y;
        old = m_d8.GetPointAlongLine(&old, &m184, 8);
        m_d8.PlaceAlongLine(&old, &m184, 0x80);
        vf024(ItemMover_StartMove(m_d8, &m184, 2, 0.25f));
        m168 = 1;
        return;
    }
    case 1: {
        m184 -= m_d8.obj()->pos();
        if (m184.len2() > 12) {
            Q_D4c q;
            q.SetYaw(2.35619449f);
            m174 = Quaternion_Multiply(m174, q);
            m_d8.obj()->MaskFlags(-3);
            m_d8.RotateTo(&m174, 1);
            m_d8.obj()->AddFlags(2);
        }
        m168 = 0;
        return;
    }
    }
}
// 635450 Usecode_FireMissileAppear: Empty appear handler of the fire missile.
void Usecode_FireMissileAppear() {}
// 635460 Usecode_TouchSimpleTrigger: Contact handler of a simple trigger object: runs script 0 at the start and script 1 at the end of a contact.
void Use_D4c::Usecode_TouchSimpleTrigger()
{
    if (m10 == 1)
        g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 0, 0);
    else if (m10 == 0)
        g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 1, 0);
}
// 6354A0 Usecode_TouchForceField: Contact handler of the force field: changes the opacity of it and its linked fields and runs their scripts.
void Use_D4c::Usecode_TouchForceField()
{
    int k = m0.obj()->cond();
    if (m10 == 1) {
        if (m0.obj()->f14 & 0x10000) {
            g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 0, 0);
        } else {
            m0.snd(0x20, 0x50);
            g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 0, 0);
            if (k) {
                int w = m0.obj()->w0a;
                Obj_D4c *list[0x100];
                Fill_D4c f;
                P3_D4c p;
                int n = f.CollectByLinkNear(list, 0x100, m0.obj()->GetPosition(&p), 0x500, k);
                for (int i = 0; i < n; i++) {
                    Slot_D4c s;
                    s.set(list[i]);
                    if (s.obj()->w0a == w) {
                        s.snd(0x20, 0x50);
                        g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[s.v].id, 0, 0);
                    }
                }
            }
        }
    } else if (m10 == 0) {
        if (m0.obj()->f14 & 0x10000) {
            g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 1, 0);
        } else {
            int lv;
            if (m0.obj()->f14 & 0x8000)
                lv = 0xff;
            else
                lv = m0.obj()->f14 & 0x4000 ? 0x80 : 0xe6;
            m0.snd(0x20, lv);
            g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[m0.v].id, 1, 0);
            if (k) {
                int w = m0.obj()->w0a;
                Obj_D4c *list[0x100];
                Fill_D4c f;
                P3_D4c p;
                int n = f.CollectByLinkNear(list, 0x100, m0.obj()->GetPosition(&p), 0x500, k);
                for (int i = 0; i < n; i++) {
                    Slot_D4c s;
                    s.set(list[i]);
                    if (s.obj()->w0a == w) {
                        s.snd(0x20, lv);
                        g_Trig_D4c->Trigger_RunScript(g_Recs_D4c[s.v].id, 0, 0);
                    }
                }
            }
        }
    }
}
// 635F90 not named: Empty use handler of type 0x3CF; what the type is for is not known.
void f635f90_D4c() {}

/* Pk_D4c: 00637890 */
// 637890 Usecode_PedestalAppear: Appear handler of the pedestal: starts its process if it is active and has no globe yet.
void Use_D4c::Usecode_PedestalAppear()
{
    if (mc) {
        if (!(m0.obj()->f14 & 0x4000)) return;
        if (m0.obj()->f14 & 0x8000) return;
        new Globe_D4c(this);
    }
}

typedef int pad1;
typedef int pad2;
typedef int pad3;
typedef int pad4;
typedef int pad5;
typedef int pad6;
typedef int pad7;
typedef int pad8;
typedef int pad9;
typedef int pad10;
typedef int pad11;
typedef int pad12;
typedef int pad13;
typedef int pad14;
#include "usecode/Usecode_637A30.h"
// use of a globe pedestal: 0 = start the process, 1 = clear bit 14, 2 = take the nearest globe away, 3 = put a new globe on it
#if U9_VER < 119   // symbol-number padding
typedef int zv118_0;
typedef int zv118_1;
typedef int zv118_2;
typedef int zv118_3;
typedef int zv118_4;
typedef int zv118_5;
typedef int zv118_6;
typedef int zv118_7;
typedef int zv118_8;
typedef int zv118_9;
typedef int zv118_10;
typedef int zv118_11;
typedef int zv118_12;
#endif
#if U9_VER < 105   // and twelve more for 1.03
typedef int zv103_0, zv103_1, zv103_2, zv103_3, zv103_4, zv103_5, zv103_6, zv103_7, zv103_8, zv103_9, zv103_10, zv103_11;
#endif
// 637A30 Usecode_TriggerPedestal: Trigger handler of the pedestal: 0 activates, 1 stops, 2 removes the globe, 3 puts the globe type 0x12DA on it instead.
void Use_637A30::Usecode_TriggerPedestal() {
    unsigned mode = m0c & 3;
    switch (mode) {
    case 0:
        if (id.obj()->f14 & 0x4000) return;
        if (id.obj()->f14 & 0x8000) return;
        new Globe_637A30(this);
        break;
    case 1:
        id.obj()->MaskFlags(~0x4000);
        break;
    case 2:
    case 3: {
        IV_637A30 p;
        id.obj()->GetPosition(&p);
        Fill_637A30 it;
        Obj_637A30 *list[0x300];
        int n = it.CollectByLinkNearInMap(list, 0x300, g_Av_637A30->mcc, &p, 0x80, id.obj()->cond());
        n = ObjectArray_RemoveConcealed(list, n);
        Obj_637A30 *near_ = 0;
        int best = 0x7fffffff;
        for (int i = 0; i < n; i++) {
            int k = list[i]->w0a;
            if (k >= 0x12d2 && k <= 0x12da && !(list[i]->f14 & 0x4000)) {
                IV_637A30 q;
                list[i]->GetPosition(&q);
                int dx = p.x - q.x;
                int dy = p.y - q.y;
                int dz = p.z - q.z;
                int d = dx * dx + dy * dy;
                if (d < best && dz > -500 && dz < 500) {
                    best = d;
                    near_ = list[i];
                }
            }
        }
        if (near_) {
            Slot_637A30 s;
            s.set(near_);
            s.Destroy();
        }
        if (mode == 3) {
            id.obj()->setf(0x8000);
            id.obj()->GetAppearance()->UpdatePose(0, 0);
            L_637A30 l;
            MarkerPolygon_FindFirstInObject(&l, g_Recs_637A30[id.v].obj, 0x11, 0);
            if (l.a >= 0) {
                p.Set(l.GetCornerPosition());
            }
            Slot_637A30 s = Object_CreateAt(0x12da, &p, 0);
            Obj_637A30 *a = id.obj();
            Obj_637A30 *b = s.obj();
            b->setCond(a->cond());
            s.obj()->GetAppearance()->UpdatePose(0, 0);
            L_637A30 l2;
            l = *MarkerPolygon_FindFirstInObject(&l2, g_Recs_637A30[s.v].obj, 0x11, 0);
            if (l.a >= 0) {
                IV_637A30 q(l.GetCornerPosition());
                IV_637A30 t;
                q -= *s.obj()->GetPosition(&t);
                p -= q;
                s.MoveTo(&p, 1);
            }
        } else {
            id.obj()->MaskFlags(~0x8000);
        }
        break;
    }
    }
}
