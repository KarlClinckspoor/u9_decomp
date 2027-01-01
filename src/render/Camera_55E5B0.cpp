#include "render/Camera_55DCF0.h"
typedef int zp0;
typedef int zp1;
typedef int zp2;
typedef int zp3;
typedef int zp4;
typedef int zp5;
#if U9_VER >= 119   // symbol-number padding
typedef int zp6;
typedef int zp7;
typedef int zp8;
typedef int zp9;
#endif
#if U9_VER < 118    // padding: symbol numbers decide the operand order of 1.07
typedef int zp0_io, zp1_io, zp2_io, zp3_io, zp4_io, zp5_io;
#endif
#if U9_VER < 107    // padding: 4 more for 1.05
typedef int zq0, zq1, zq2, zq3;
#endif
#if U9_VER < 105    // padding: 4 more for 1.03
typedef int zr0, zr1, zr2, zr3;
#endif
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11;
#endif
char C_55DCF0::IsModelOutside(Pl_55DCF0 *p) {
    if (!(g_sf_55DCF0 & 1)) {
        g_sf_55DCF0 |= 1;
        atexit(tcf_560280);
    }
    if (f220 == 0) UpdateFrustumCorners();
    if (p->f170_16) {
        g_v_55DCF0 = *p->GetWorldCenter();
    } else {
        m44.TransformPointTo((float *)p->GetWorldCenter(), &g_v_55DCF0);
    }
    if ((float)(f184 * g_v_55DCF0.y) + (float)(f180 * g_v_55DCF0.x) + p->fdc < g_K_55DCF0) return 1;
    if ((float)(f194 * g_v_55DCF0.y) + (float)(f190 * g_v_55DCF0.x) + p->fdc < g_K_55DCF0) return 1;
    if ((float)(f1a4 * g_v_55DCF0.y) + (float)(f1a8 * g_v_55DCF0.z) + p->fdc < g_K_55DCF0) return 1;
    if ((float)(f1b4 * g_v_55DCF0.y) + (float)(f1b8 * g_v_55DCF0.z) + p->fdc < g_K_55DCF0) return 1;
    float y = g_v_55DCF0.y;
    if (y + p->fdc < f168) return 1;
    if (f10 == 0x20) {
        if ((float)(g_v_55DCF0.y - p->fdc) > f16c) return 1;
    } else {
        if ((float)(g_v_55DCF0.y - p->fdc) > f170) return 1;
    }
    return 0;
}
/* Area_55DCF0: fun_00560570 (A17d_sonnet) */
#include "render/Camera_55DCF0.h"
// 560570 Camera::TurnBillboard: Turns a model that always faces the camera, in one of three ways chosen by flags of its mesh.
void C_55DCF0::TurnBillboard(Pl_55DCF0 *p) {
    Pl_55DCF0 *e = p->m174;
    if (!e) return;
    if (!e->ma8) return;
    if (!e->ma8->m30.data()) return;
    Blk_55DCF0 *b = &e->ma8->m30;
    if (b->fl()->b7) { p->f5a9d50(*(int *)&f140); return; }
    b = &e->ma8->m30;
    if (b->fl()->b5) { p->f5a9d60(&c4); return; }
    b = &e->ma8->m30;
    if (b->fl()->b6) p->f5a9d70(&b8, &c4);
}
#include "render/Camera_55DCF0.h"
// 55E5B0 Camera::~Camera: Deletes the renderer, empties the model lists and frees the menu background.
C_55DCF0::~C_55DCF0() {
    N_55DCF0 *n;
    if (m4) {
        delete m4;
        m4 = 0;
    }
    while ((n = L118.f4) != 0) {
        if (n && (n->fl & 0x4000)) {
            L118.Unlink(n);
            n->fl &= ~0x4000;
        }
    }
    while ((n = L124.f4) != 0) {
        if (n) {
            L124.Unlink(n);
            n->fl &= ~0x4000;
        }
    }
    while ((n = L130.f4) != 0)
        if (n) L130.Unlink(n);
    if (p100) {
        delete[] p100;
        p100 = 0;
    }
#if U9_VER >= 118    // 1.07 has neither the menu background nor the object at +0xf8 to free
    if (_13c0) {
        g_Mgr_55DCF0->Release();
        delete g_Mgr_55DCF0;
        g_Mgr_55DCF0 = (Mgr_55DCF0 *)&g_Cat_55DCF0;
    }
    if (f8p) {
        g_Inst_55DCF0->Free(f8p);
        delete f8p;
        f8p = 0;
    }
#endif
}
#include "render/Camera_55DCF0.h"
struct V3_5624E0 {
    float x, y, z;
    V3_5624E0() {}
    V3_5624E0(float, float, float);            // 0x5B35B0
    V3_5624E0(const V3_5624E0 &);              // 0x5B3560
    V3_5624E0 &operator=(const V3_5624E0 &);   // 0x438FF0
};
struct Hm_5624E0 { float m[12]; void TransformPointTo(const V3_5624E0 *, V3_5624E0 *); };   // 0x4E1F60
struct Vert_5624E0 { V3_5624E0 a, b; };
struct Pl_5624E0 { float GetSignedDistance(V3_5624E0 *); };    // 0x4A6820
struct Mat_5624E0 {
    char _0[0x14]; float u0, v0; char _1c[0x14]; float u1, v1; char _38[0x14]; float u2, v2;
    unsigned fl; char _58[4]; Pl_5624E0 plane;
};
struct Corner_5624E0 { int idx; unsigned char r, g, b, a, sr, sg, sb, on; char _c[0x10]; };
struct Tri_5624E0 { Corner_5624E0 c[3]; char _54[8]; Mat_5624E0 *mat; };
struct Grp_5624E0 { unsigned short w0, w2; unsigned f4_0 : 10, f4_10 : 1, f4_r : 21; unsigned short w8, wa; unsigned char bc, bd; char _e[10]; };
struct Mesh_5624E0 { char _0[0x18]; int n; Grp_5624E0 *GetMaterialStates(); Tri_5624E0 *GetFaces(); Vert_5624E0 *GetPoints(); };
struct TV_5624E0 { V3_5624E0 pos; float r, g, b, a, sr, sg, sb; int on; float u, v; };
struct Dev_5624E0 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(Grp_5624E0 *);
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44();
#if U9_VER >= 118    // 1.18 added the slot at 0x48 (DrawMesh)
    virtual void v48();
#endif
    virtual void v4C(); virtual void v50();
    virtual int v54(TV_5624E0 *, TV_5624E0 *, TV_5624E0 *, int);
    virtual void v58();
    virtual void v5C(TV_5624E0 *, TV_5624E0 *, TV_5624E0 *, int);
};
extern int g_98c770, g_98c774;
// 5624E0 Camera::DrawPart: Draws a part triangle by triangle: back face test, colors, texture coordinates and clipping.
void C_55DCF0::DrawPart(Pl_55DCF0 *p)
{
    V3_5624E0 loc;
    TV_5624E0 v[3];
    if (p->c4_2)
        ((Hm_5624E0 *)((char *)p + 0x3c))->TransformPointTo(&V3_5624E0(0.0f, 0.0f, 0.0f), &loc);
    else
        ((Hm_5624E0 *)((char *)p + 0x3c))->TransformPointTo((V3_5624E0 *)&c4, &loc);
    Mesh_5624E0 *mesh = (Mesh_5624E0 *)p->ma8;
    Grp_5624E0 *grp = mesh->GetMaterialStates();
    Tri_5624E0 *tris = mesh->GetFaces();
    Vert_5624E0 *verts = mesh->GetPoints();
    int n = mesh->n;
    while (n--) {
        ((Dev_5624E0 *)m4)->v2C(grp);
        int flags;
        if (grp->f4_10) {
            flags = 2;
        } else {
            flags = 0;
            v[0].a = v[1].a = v[2].a = (float)grp->bd;
        }
        if (grp->w0 != 0xffff)
            flags |= 0x20;
        Tri_5624E0 *t = tris + grp->w8;
        int k = grp->wa;
        g_98c774 += k;
        while (k--) {
 Corner_5624E0 *c1 = &t->c[1];
            if (!(t->mat->fl & 8)) {
                if ((t->mat->fl & 0x400) || t->mat->plane.GetSignedDistance(&loc) > 0.0f) {
                    Vert_5624E0 *a = &verts[t->c[0].idx];
                    Vert_5624E0 *b = &verts[c1->idx];
                    Vert_5624E0 *c = &verts[t->c[2].idx];
                    v[0].pos = a->b;
                    v[1].pos = b->b;
                    v[2].pos = c->b;
                    v[0].r = t->c[0].r;
                    v[0].g = t->c[0].g;
                    v[0].b = t->c[0].b;
                    v[1].r = c1->r;
                    v[1].g = c1->g;
                    v[1].b = c1->b;
                    v[2].r = t->c[2].r;
                    v[2].g = t->c[2].g;
                    v[2].b = t->c[2].b;
                    if (flags & 2) {
                        v[0].a = t->c[0].a;
                        v[1].a = c1->a;
                        v[2].a = t->c[2].a;
                    }
                    if (flags & 0x20) {
                        v[0].u = t->mat->u0;
                        v[0].v = t->mat->v0;
                        v[1].u = t->mat->u1;
                        v[1].v = t->mat->v1;
                        v[2].u = t->mat->u2;
                        v[2].v = t->mat->v2;
                    }
                    if (t->c[0].on) {
                        v[0].on = 1;
                        v[0].sr = t->c[0].sr;
                        v[0].sg = t->c[0].sg;
                        v[0].sb = t->c[0].sb;
                        v[1].sr = c1->sr;
                        v[1].sg = c1->sg;
                        v[1].sb = c1->sb;
                        v[2].sr = t->c[2].sr;
                        v[2].sg = t->c[2].sg;
                        v[2].sb = t->c[2].sb;
                    } else {
                        v[0].on = 0;
                    }
                    int r = ((Dev_5624E0 *)m4)->v54(&v[0], &v[1], &v[2], f10);
                    if (r) {
                        if (p->c4_2) {
                            v[0].pos = V3_5624E0(a->a);
                            v[1].pos = V3_5624E0(b->a);
                            v[2].pos = V3_5624E0(c->a);
                        } else {
                            Hm_5624E0 *m = (Hm_5624E0 *)&m44;
                            m->TransformPointTo(&a->a, &v[0].pos);
                            m->TransformPointTo(&b->a, &v[1].pos);
                            m->TransformPointTo(&c->a, &v[2].pos);
                        }
                        ((Dev_5624E0 *)m4)->v5C(&v[0], &v[1], &v[2], r);
                    }
                } else {
                    g_98c770++;
                }
            }
            t++;
        }
        grp++;
    }
}
