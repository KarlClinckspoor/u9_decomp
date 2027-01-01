#include "ui/WorldGump_498780.h"
#include "ui/WorldGump_496E60.h"
#include "ui/WorldGump_498350.h"
#include "actor/AvatarDeathProcess.h"
#include "ui/WorldGump_498420.h"
#include "ui/WorldGump_498630.h"

/* Pk_O4i: vf008_00498780 (O4i_sonnet) */
#define AV g_av_498780
#define NPC g_npc_498780
#define NPCM g_npcm_498780
#define GL g_glob_498780
#define R g_recs_498780
#define ME4 (*(Sl_498780 *)&me4)
inline int paused_498780() { Npc_498780 *n = NPC; return (n->f48 & 0x10000000) || AV->fc0->f1c; }
#define ISCAM1 (AV->fc8->GetMode() == 1)
inline char cam1_498780() { return AV->fc8->GetMode() == 1; }
inline void toggle_498780(WorldGump *w) {
    if (cam1_498780())
        ((Wn_498780 *)w)->LeaveHandMode();
    else {
        w->f11a = 0;
        AV->fc8->SetMode(1);
        AV->fd4->f00 = 1;
        if (GL) GL->f1c = 1;
        if (AV->fd0) {
            L20_498780 l(1, 0, 0, 0, 0, 0, 0);
            l.b = g_d3b8_498780;
            l.c = g_d3bc_498780;
            l.a = 1;
            l.f14 |= 0x20;
            g_f8dc_498780 = 0;
            w->OnMouse((Msg_00745B18 *)&l);
        }
#if U9_VER >= 107
        w->m12c.b = -1;
        w->m12c.c = -1;
#endif
    }
}
inline void warp_498780(const Pt_498780 &p) {
    Pt_498780 t;
    t.x = (int)(p.x * AV->fbc->f10c + 0.5f);
    t.y = (int)(p.y * AV->fbc->f110 + 0.5f);
    if (ClientToScreen(AV->f04, &t)) SetCursorPos(t.x, t.y);
}
inline char nx_498780(Nd_498780 *n, Nd_498780 *&c) { if (c == 0) c = n->child; else c = c->next; return c != 0; }
inline char busy_498780(Nd_498780 *me, Nd_498780 *n) {
    Nd_498780 *c = 0;
    if (n) {
        if (n->flag) return 1;
        while (nx_498780(n, c)) if (me->HasActiveChild(c)) return 1;
    }
    return 0;
}
#ifdef U9_JP
// The Japanese version clears the name label under the mouse while a window is busy or an item is dragged.
struct HudV_JP { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); };
inline void clearlabel_498780(WorldGump *w) {
    Sl_498780 *p = (Sl_498780 *)&w->m104;
    p->Release(p->v);
    p->v = 0;
    w->f10c = 0;
    w->f110 = 0;
    if (w->f114) { ((HudV_JP *)w->f114)->v4C(); w->f114 = 0; }
    w->f118 = 0;
}
inline void labelsoff_498780(WorldGump *w) { w->f119 = 0; clearlabel_498780(w); }
struct Kids_JP { int m0; Nd_498780 *head; char Next(Nd_498780 *&c) { if (c == 0) c = head; else c = c->next; return c != 0; } };
inline char childbusy_498780(Nd_498780 *me, Nd_498780 *n) {
    Nd_498780 *c = 0;
    if (!n) return 0;
    if (n->flag) return 1;
    while (((Kids_JP *)((char *)n + 0x18))->Next(c)) if (me->HasActiveChild(c)) return 1;
    return 0;
}
inline char isbusy_498780(WorldGump *w, Sl_498780 &item) {
    if (item.live()) return 1;
    return childbusy_498780((Nd_498780 *)w, (Nd_498780 *)w);
}
#endif
// 498770 not named: Returns 0.
int WorldGump::vf00C(int) { return 0; }
// 498700 WorldGump::Draw: Draws the window through the next slot.
void WorldGump::Draw(int a, int b, int c) { vf034(a, b, c); }
// 498720 WorldGump::OnIdle: Each frame while the mouse rests: updates the name label and goes on turning the view while the right button is held.
int WorldGump::OnIdle(Msg_00745B18 *m) {
    if (f119) UpdateNameLabel(m);
    if ((m->fb & 2) && (g_Av->mbc->m_f0 == 2 || g_Av->mbc->m_f0 == 1))
        return WorldGump::OnMouse(m);
    return 0;
}
// 497EC0 WorldGump::DispatchMessage: Sends a mouse or key message to the drag, the panels or the world.
int WorldGump::vf03C(Msg_00745B18 *m, int a) {
    Msg_00745B18 copy = *m;
    int r;
    if ((m->code & 0x1fffe) && g_Av->mc8->GetMode() != 1)
        r = B_00745B18::vf03C(m, 0);
    else
        r = B_00745B18::vf03C(m, a);
    if (f68 && (m->code == 0x10000 || (m->code == 2 && f11b)))
        r |= OnMouse(&copy);
    return r;
}
#define LV (((Sl_498780 *)&m70.f10)->live())
int WorldGump::OnMouse(Msg_00745B18 *m) {
    if (paused_498780() || GL->f50) GL->f1e = 0;
    D0_498780 *d0 = AV->fd0;
    if (!d0 || !d0->fe8) return 0;
    switch (m->code) {
    case 1:
    case 0x10000: {
        if (g_f8e0_498780) {
            g_f8e0_498780 = 0;
            fdc = m->f04;
            fe0 = m->f08;
        }
        if (!(m70.f10 && R[m70.f10].id) && f119) UpdateNameLabel(m);
#ifdef U9_JP
        if (isbusy_498780(this, *(Sl_498780 *)&m70.f10)) clearlabel_498780(this);
#endif
        if (ISCAM1) {
            Pt_498780 p;
            if (g_f8dc_498780) {
                g_d3b8_498780 = m->f04;
                g_d3bc_498780 = m->f08;
            } else {
                m->f04 = g_d3b8_498780;
                p.x = g_d3b8_498780;
                m->f08 = g_d3bc_498780;
                p.y = g_d3bc_498780;
                warp_498780(p);
            }
            g_f8dc_498780 = 1;
            if (g_5a58_498780) {
                AV->fd4->OnMouseMove(AV->fb4, AV->f04, m->f04, m->f08);
                return 0;
            }
            p.x = m->f04;
            p.y = m->f08;
            if (paused_498780()) {
                AV->fd4->OnMouseMove(AV->fb4, AV->f04, m->f04, m->f08);
                ((Wn_498780 *)this)->f49a0b0(m);
                return 1;
            }
            char moved = 0;
            if (m->f04 == 0) {
                AV->fbc->AddYaw(g_730c_498780 * 50.0f);
                if (AV->fbc->f140 > 6.28318548f) AV->fbc->AddYaw(-6.28318548f);
                g_d3b8_498780 = 1;
                m->f04 = 1;
                p.x = g_d3b8_498780;
                moved = 1;
            }
#if U9_VER >= 105
            else if (p.x >= 0x27e)
#else
            else if (p.x == 0x27e)
#endif
            {
                AV->fbc->AddYaw(g_730c_498780 * -50.0f);
                if (AV->fbc->f140 < 0.0f) AV->fbc->AddYaw(6.28318548f);
                g_d3b8_498780 = 0x27d;
#ifdef U9_JP
                m->f04 = 0x27d;
                p.x = g_d3b8_498780;
                moved = 1;
#else
                moved = 1;
                m->f04 = 0x27d;
                p.x = g_d3b8_498780;
#endif
            }
            if (m->f08 == 0) {
                AV->fbc->AddPitch(g_730c_498780 * 50.0f);
                if (AV->fbc->f144 > 1.5707963705062866) AV->fbc->SetPitch(1.56079638f);
                g_d3bc_498780 = 1;
                m->f08 = 1;
                p.y = g_d3bc_498780;
                moved = 1;
            }
#if U9_VER >= 105
            else if (m->f08 >= 0x1de)
#else
            else if (m->f08 == 0x1de)
#endif
            {
                AV->fbc->AddPitch(g_730c_498780 * -50.0f);
                if (AV->fbc->f144 <= -1.5707963705062866) AV->fbc->SetPitch(-1.56079638f);
                g_d3bc_498780 = 0x1dd;
                moved = 1;
                m->f08 = 0x1dd;
                p.y = g_d3bc_498780;
            }
            if (moved) warp_498780(p);
        } else if (paused_498780()) return 1;
        if (!LV) {
            float yaw = AV->fc0->f44;
            float pitch = AV->fc0->f4c;
            if (ISCAM1) {
                int dx = AV->fd4->f4a0 - m->f04; int dy = AV->fd4->f4a4 - m->f08;
                yaw = (float)atan2((double)dx, (double)dy) + AV->fbc->f140;
            } else {
                if (g_f8dc_498780) {
                    yaw = AV->fbc->f140;
                    GL->SetYaw(yaw, 0);
                    pitch = AV->fbc->f144;
                    GL->SetPitch(pitch);
                    m->f04 = g_f8a8_498780;
                    m->f08 = g_f8ac_498780;
                    Pt_498780 p;
                    p.x = (int)(g_f8a8_498780 * AV->fbc->f10c + 0.5f);
                    p.y = (int)(g_f8ac_498780 * AV->fbc->f110 + 0.5f);
                    if (ClientToScreen(AV->f04, &p)) SetCursorPos(p.x, p.y);
                    g_f8dc_498780 = 0;
                }
                g_f8a8_498780 = m->f04;
                g_f8ac_498780 = m->f08;
            }
            if (AV->fbc->f0f0 == 2 || AV->fbc->f0f0 == 1) {
                if (AV->fc8->GetMode() == 0) {
                    if (NPCM->GetLockedTarget()) return 1;
                    g_d3b8_498780 = 0x140;
                    g_d3bc_498780 = 0xf0;
                    if (m->f04 != fdc && g_7314_498780) {
                        yaw = AV->fc0->f44 - (m->f04 - fdc) * g_730c_498780;
                        GL->SetYaw(yaw, 0);
                        if (m->f08 == fe0) {
                            Pt_498780 p;
                            p.x = m->f04;
                            if (p.x > 0x154) p.x = ((p.x - 0x140) >> 1) + 0x140;
                            else if (p.x < 0x12c) p.x = 0x140 - ((0x140 - p.x) >> 1);
                            fdc += m->f04 - p.x;
                            m->f04 = p.x;
                            p.y = m->f08;
                            warp_498780(p);
                        }
                    }
                    if (m->f08 != fe0 && g_7314_498780) {
                        if (!f100 || (g_f8d0_498780 && !GL->f1e)) {
                            if (g_7318_498780) pitch = (fe0 - m->f08) * g_730c_498780 + AV->fc0->f4c;
                            else pitch = AV->fc0->f4c - (fe0 - m->f08) * g_730c_498780;
                            if (pitch > 1.5690510412057244) pitch = 1.569051027f;
                            if (pitch < -1.5690510412057244) pitch = -1.569051027f;
                            GL->SetPitch(pitch);
                        }
                        Pt_498780 p;
                        p.x = m->f04;
                        if (m->f04 != fdc) {
                            if (p.x > 0x154) p.x = ((p.x - 0x140) >> 1) + 0x140;
                            else if (p.x < 0x12c) p.x = 0x140 - ((0x140 - p.x) >> 1);
                        }
                        m->f04 = p.x;
                        p.y = m->f08;
                        if (p.y > 0x104) p.y = ((p.y - 0xf0) >> 1) + 0xf0;
                        else if (p.y < 0xdc) p.y = 0xf0 - ((0xf0 - p.y) >> 1);
                        m->f08 = p.y;
                        warp_498780(p);
                    }
                    fdc = m->f04;
                    if (fdc > 0x1e0) fdc = 0x1e0;
                    if (fdc < 0xa0) fdc = 0xa0;
                    fe0 = m->f08;
                    if (fe0 > 0x168) fe0 = 0x168;
                    if (fe0 < 0x78) fe0 = 0x78;
                    if (AV->fc0->f04 && !(AV->fc0->f00 & 0x40000000)) return 1;
                }
#if U9_VER >= 107
                if (m->code == 0x10000 && ((m->fb & 1) || *(char *)&m124.b))
#else
                if (m->code == 0x10000 && (m->fb & 1))
#endif
                {
                    if (AV->fc0->f04 && (AV->fc0->f00 & 0x40000000)) {
                        ((Wn_498780 *)this)->PickSpellTarget(m);
                        return 1;
                    }
                    if (!busy_498780((Nd_498780 *)this, (Nd_498780 *)this)) {
                        if (f11c != -1 && f120 != -1) {
                            char far1 = 0;
                            if (ISCAM1) {
                                int ax = abs(m->f04 - f11c);
                                int ay = abs(m->f08 - f120);
                                if (ax >= 5 || ay >= 5) far1 = 1;
                            } else {
                                int ay = abs(-f120 - (int)(-pitch * 57.2957763671875f));
                                int ax = abs(-f11c - (int)(-yaw * 57.2957763671875f));
                                if (ax >= 3 || ay >= 3) far1 = 1;
                            }
                            if (far1) {
                                Sl_498780 s2;
                                if (AV->fc8->GetMode() == 0 && f11a && !f11b && Item_CanDrag(ME4)) {
                                    f11b = 1;
                                    toggle_498780(this);
                                }
                                if (ISCAM1 && ME4.live() && AV->fc0->f2c == 0) {
#ifdef U9_JP
                                    if (((M70_498780 *)&m70)->Start_44E3A0(ME4, m)) {
                                        labelsoff_498780(this);
                                        if (AV->ffc.live())
                                            g_scr_498780->Trigger_RunScript(R[AV->ffc.v].id, 0, 0);
                                    }
#else
                                    if (((M70_498780 *)&m70)->Start_44E3A0(ME4, m) && AV->ffc.live())
                                        g_scr_498780->Trigger_RunScript(R[AV->ffc.v].id, 0, 0);
#endif
                                } else
                                    f11a = 0;
                            }
                        } else {
                            if (ISCAM1) {
                                f11c = m->f04;
                                f120 = m->f08;
                            } else {
                                f11c = (int)(yaw * 57.2957763671875f);
                                f120 = (int)(pitch * 57.2957763671875f);
                            }
                        }
                    }
                }
                if (AV->fc8->GetMode() == 0 && !GL->LeaveSeatOrBed(0) && !GL->f1c) {
                    d0->fe8->v90(yaw, -1, 0);
                    d0->fe8->v88(pitch);
                }
            }
        } else if (LV) {
#ifdef U9_JP
            if (((M70_498780 *)&m70)->Move_44EB80(m)) {
                ME4.clear();
                labelsoff_498780(this);
            }
#else
            if (((M70_498780 *)&m70)->Move_44EB80(m)) ME4.clear();
#endif
        }
        AV->fd4->OnMouseMove(AV->fb4, AV->f04, m->f04, m->f08);
        ((Wn_498780 *)this)->f49a0b0(m);
        return 1;
    }
    case 2: {
        f11c = -1;
        f120 = -1;
        if (paused_498780()) return 1;
        if (GL->LeaveSeatOrBed(1)) return 1;
        if (AV->fc8->GetMode() == 0 && GL->ReleaseAttack(m)) return 1;
#if U9_VER >= 105
        if (g_obj6_498780->Get_6159D0(0x2fe)) return 1;
#endif
        if (f11b) toggle_498780(this);
        f11a = 0;
        f11b = 0;
        if (LV) {
            ((M70_498780 *)&m70)->Drop(m);
            ME4.clear();
            if (AV->ffc.live()) g_scr_498780->Trigger_RunScript(R[AV->ffc.v].id, 1, 0);
            return 1;
        }
        if (!GL->f20) {
            if (!NPCM->f4f9000()) break;
            if (NPCM->IsAvatarWeaponDrawn() && AV->fc8->GetMode() != 1) return 1;
        } else {
            ME4.set(AV->fc8->GetTargetObject());
        }
        if (AV->fc0->f78) {
            if (AV->fc0->f00 & 0x40000000) {
            if (AV->fc0->f04) AV->fc0->f04->v2c();
            AV->fc0->AvatarView_EndTargeting();
            } else
                ((Wn_498780 *)this)->PickSpellTarget(m);
            return 1;
        }
        Sl_498780 s;
        s.set(AV->fc8->GetTargetObject());
        if (AV->fc0->f2c > 0 || (NPCM->IsAvatarWeaponDrawn() && AV->fc8->GetMode() != 1)) s.clear();
        else if (AV->fc8->IsDisabled() == 0) ME4.asg(s);
        if (s.live() && R[s.v].id == R[ME4.v].id && f6c == 0 && !AV->v28(R[s.v].id)
            && (!NPCM->IsAvatarWeaponDrawn() || ISCAM1)
#if U9_VER >= 118
            && !fec
#endif
            ) {
            ME4.clear();
            s.AssertValid();
            Ob_498780 *o = R[s.v].id;
            o->Use(NPC->GetObject_4F1D90());
        }
        break;
    }
    case 4: {
        if (paused_498780()) { ME4.clear(); return 1; }
        if (GL->LeaveSeatOrBed(1)) { ME4.clear(); return 1; }
        if (AV->fc8->GetMode() == 0 && GL->StartAttack(m)) { ME4.clear(); return 1; }
#if U9_VER >= 105
        if (g_obj6_498780->Get_6159D0(0x2fe)) { ME4.clear(); return 1; }
#endif
        Tgt_00745B18 *t = FindGumpAtExcept(*m, (int)this, 0);
        if (AV->fc8->IsDisabled() != 1 && !t && (!NPCM->IsAvatarWeaponDrawn() || AV->fc8->GetMode() == 1)) {
        ME4.set(AV->fc8->GetTargetObject());
        if (!ME4.live()) {
            ME4.clear();
            f11a = 0;
            return 1;
        }
        f11a = 1;
        return 1;
        }
        ME4.clear();
        return 1;
    }
    case 0x800:
        if (paused_498780()) return 1;
        if (GL->LeaveSeatOrBed(1)) return 1;
        if (g_path_498780) {
            g_path_498780->f1b0 = 0;
            g_path_498780->v2c();
            g_path_498780 = 0;
        }
        if (!NPCM->IsAvatarWeaponDrawn() && (AV->fbc->f0f0 == 2 || AV->fbc->f0f0 == 1)) {
            g_7310_498780 = 1;
            AV->fc8->SetDisabled(0);
        }
        if (AV->fc0->f04) return 1;
        GL->EndMouseMove(m);
        return 1;
    case 0x1000:
        if (paused_498780()) return 1;
        if (GL->LeaveSeatOrBed(1)) return 1;
        if (g_path_498780) {
            g_path_498780->f1b0 = 0;
            g_path_498780->v2c();
            g_path_498780 = 0;
        }
        if (!NPCM->IsAvatarWeaponDrawn()) {
            g_7310_498780 = 0;
            AV->fc8->SetDisabled(1);
        }
        if (AV->fc0->f04) return 1;
        GL->StartMouseMove(m);
        return 1;
    default: return 0;
    }
    return 1;
}

// 498210 WorldGump::CancelDrags: Ends a drag in progress in the world and in the open windows.
void W_498170::CancelDrags() {
    p_d8->SetEffectsEnabled(0);
    p_d8->SetSoundsEnabled(0);
    Tree_498170 *t = FindDragGump(this);
    if (t) t->v60();
    if (m80 && g_Recs_498170[m80].id)
        sub70.PutBack();
    sub70.Reset_44E320();
    Slot_498170 *q = &se4;
    q->Release(q->v);
    q->v = 0;
    b11a = 0;
    b11b = 0;
    p_d8->SetEffectsEnabled(1);
    p_d8->SetSoundsEnabled(1);
}

// 498350 WorldGump::RefreshContainerGumps: Draws all open container windows again.
void Rr_498350::RefreshContainerGumps() {
    Ent_498350 *e = 0;
    while (m18.FindNextOfKind(0xe, &e)) {
        e->v6c();
        if (e->v8c() == 1 && !md8->IsElementEnabled(6)) {
            e->v4c();
            e = 0;
        }
    }
}

struct Ent_ADP { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual int v8C(); };
struct L_ADP { int FindNextOfKind(int, Ent_ADP **); };
struct Rr2_ADP : Rr_ADP { void UpdateHandMode(); };
// 4983C0 WorldGump::CloseContainerGumps: Closes all open container windows.
void Rr_ADP::CloseContainerGumps()
{
    Ent_ADP *e = 0;
    L_ADP *l = (L_ADP *)((int *)this + 6);
    while (l->FindNextOfKind(14, &e)) {
        if (e->v8C() <= 1) { e->v4C(); e = 0; }
    }
    ((Rr2_ADP *)this)->UpdateHandMode();
}

// 498420 WorldGump::UpdateHandMode: Hand mode while a container is open, else look mode.
void Rr::UpdateHandMode()
{
    Slot498 s;
#if U9_VER >= 118
    if (g_cur_498420) return;
#endif
    int n = g_850228_498420->Avatar_GetObject();
    s.Release(s.v);
    s.v = s.acquire(n);
    s.AssertValid();
    if (g_Recs[s.v].id->GetNpcRecord()->get_bit28()) return;
#if U9_VER >= 105
    if (HasActiveChild(this)) return;
    if (rec && g_Recs[rec].id) return;
#else
    int busy = HasActiveChild(this);
    if (busy) return;
#endif
    if (HasOpenContainer()) goto found;
    LeaveHandMode();
done:
    return;
found:
    m11a = 0;
    g_850228_498420->c8->SetMode(1);
    *g_850228_498420->d4 = 1;
    if (g_131f668_498420) g_131f668_498420->m1c = 1;
    if (g_850228_498420->d0) {
        L20r l(1, 0, 0, 0, 0, 0, 0);
        l.a = g_83d3b8_498420;
        l.b = g_83d3bc_498420;
        l.m14 |= 0x20;
        g_84f8dc_498420 = 0;
        l.k = 1;
        v2(&l);
    }
#if U9_VER >= 107
    m130 = -1;
    m134 = -1;
#endif
}

// ---- 498630
// 498630 WorldGump::HasOpenContainer: Returns 1 if a container window is open.
char Box_498630::HasOpenContainer() {
    Ent_498630 *e = 0;
    while (sub.FindNextOfKind(0xe, &e)) {
        if (e->v8c() <= 1) return 1;
    }
    return 0;
}
// ---- 499CF0
// 499CF0 WorldGump::HasActiveChild: Returns 1 if a child window has the mouse.
char Node_499CF0::HasActiveChild(Node_499CF0 *n) {
    Node_499CF0 *c = 0;
    if (n) {
        if (n->flag) return 1;
        while (1) {
            if (c == 0) c = n->child; else c = c->next;
            bool t = c != 0; if (!t) break;
            if (HasActiveChild(c)) return 1;
        }
    }
    return 0;
}
// ---- 49A640
// 49A640 WorldGump::FindDragGump: Returns the window of the dragged picture or null.
Tree_49A640 *Tree_49A640::FindDragGump(Tree_49A640 *n) {
    if ((n->id & 0xffff0000) == 0xd0000) {
        if (n->v48()) return n;
    }
    Tree_49A640 *c = 0;
    while (1) {
        if (c == 0) c = n->child; else c = c->next;
        bool t = c != 0; if (!t) break;
        Tree_49A640 *r = FindDragGump(c);
        if (r) return r;
    }
    return 0;
}
// ---- 49A0B0
// 49A0B0 not named: Empty function, called by the mouse handler.
void __stdcall f49a0b0(int) {}
// ---- 49A0C0
// 49A0C0 WorldGump::HideNameLabel: Hides the name label.
void W_49A0C0::HideNameLabel() {
    Slot_49A0C0 *p = &s;
    p->Release(p->v);
    p->v = 0;
    m10c = 0;
    m110 = 0;
    if (o != 0) { o->v4c(); o = 0; }
    b118 = 0;
}
// ---- 49AF40
// 49AF40 Game_SetHandMode: Turns the hand mode on or off without other effects.
void __fastcall Game_SetHandMode(int a) {
    g_83d3c8_49AF40 = a;
    g_Mgr_49AF40->c8->SetMode(a != 0);
    *g_Mgr_49AF40->d4 = g_83d3c8_49AF40;
}
// ---- 49AF80
// 49AF80 Game_IsHandMode: Returns 1 in hand mode.
int __stdcall Game_IsHandMode() {
    return g_Mgr_49AF40->c8->GetMode() == 1;
}
// ---- 49C270
// 49C270 not named: Empty function called by the weather.
void __stdcall f49c270() {}
// ---- 49C2A0
// 49C2A0 not named: Empty function, called by the weather when the hand mode is on.
void __stdcall f49c2a0() {}
// ---- 49AC20
// 49AC20 WorldGump::IsMovementCommand: Returns 1 if a key belongs to a movement command.
char __stdcall IsMovementCommand(S32_49AC20 *p) {
    Item_49AC20 *it = g_84f80c_49AC20->FindByKey(g_84f80c_49AC20->GetKeyCode(*p));
    if (it && (!f711c10_49AC20(it->name, s_sidestep_left) ||
        !f711c10_49AC20(it->name, s_sidestep_right) ||
        !f711c10_49AC20(it->name, s_forward) ||
        !f711c10_49AC20(it->name, s_backward)
#if U9_VER >= 107
        || !f711c10_49AC20(it->name, s_mouse_left) ||
        !f711c10_49AC20(it->name, s_mouse_right) ||
        !f711c10_49AC20(it->name, s_mouse_up) ||
        !f711c10_49AC20(it->name, s_mouse_down) ||
        !f711c10_49AC20(it->name, s_mouse_button1) ||
        !f711c10_49AC20(it->name, s_mouse_button2)
#endif
        )) return 1;
    return 0;
}
// ---- 49AAF0
// 49AAF0 WorldGump::MovePointerByKeys: Moves the pointer while such a key is down.
void K_49AAF0::MovePointerByKeys() {
    char bl = 0;
    if (!b124 && !b125 && !b126 && !b127) { m14c = 0; return; }
    m14c += g_tick_49AAF0;
    if (g_Mgr_49AF40->c8->GetMode() == 0) bl = 1;
    unsigned step;
    if (bl) {
        m130 = 0x140; m134 = 0xf0;
        step = g_99091c_49AAF0;
    } else {
        if (m130 == -1) m130 = 0x140;
        if (m134 == -1) m134 = 0xf0;
        unsigned s = m14c / 100;
        unsigned a = s < 10 ? s : 10;
        step = a < 1 ? 1 : (s < 10 ? s : 10);
    }
    if (b124) m130 -= step;
    if (b125) m130 += step;
    if (b126) m134 -= step;
    if (b127) m134 += step;
    v08(m12c);
}
// ---- 499E80
// 499E80 WorldGump::LeaveHandMode: Changes from hand mode back to looking around.
void P_499E80::LeaveHandMode() {
    b11b = 0;
    b11a = 0;
    g_Mgr_49AF40->c8->SetMode(0);
    *g_Mgr_49AF40->d4 = 0;
    Slot_499E80 s;
    int n = g_Mgr_49AF40->Avatar_GetObject();
    s.Release(s.v);
    s.v = s.acquire(n);
    s.AssertValid();
    Npc_499E80 *np = g_Recs_499E80[s.v].obj->GetNpcRecord();
    if (g_Glob_499E80 && !(np->f48 & 0x20)) g_Glob_499E80->b1c = 0;
    if (g_Mgr_49AF40->d0) {
        L20_499E80 l(1, 0, 0, 0, 0, 0, 0);
        l.m4 = g_83d3b8_499E80;
        l.m8 = g_83d3bc_499E80;
        g_84f8dc_499E80 = 0;
        l.m0 = 1;
        l.m14 |= 0x20;
        v08(&l);
    }
}

struct Slot_ADP { int v; void Release(int); };
struct Del2_ADP { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); };
struct Rb_ADP { char _p[0x104 - WORLDGUMP_LESS]; Slot_ADP s104; int m108; int m10c; int m110; Del2_ADP *m114; char m118; char m119; char SetNameLabels(char); };
// 498690 WorldGump::SetNameLabels: Turns the name labels on or off and returns the old setting.
char Rb_ADP::SetNameLabels(char c)
{
    char old = m119;
    m119 = c;
    if (c == 0) {
        Slot_ADP *p = &s104; p->Release(p->v);
        p->v = 0;
        m10c = 0;
        m110 = 0;
        if (m114) { m114->v4C(); m114 = 0; }
        m118 = 0;
    }
    return old;
}

// 499D50 WorldGump::IsBusy: Returns 1 if a child window has the mouse or an item is dragged.
char Node_499CF0::IsBusy() {
    if (rec != 0 && g_Recs_498630[rec].id != 0) return 1;
    Node_499CF0 *c = 0;
    Node_499CF0 *n = this;
    if (n) {
        if (n->flag) return 1;
        while (1) { if (c == 0) c = n->child; else c = c->next; if (!(bool)(c != 0)) break; if (HasActiveChild(c)) return 1; }
    }
    return 0;
}
