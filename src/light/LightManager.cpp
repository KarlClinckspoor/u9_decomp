#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2;
#endif
#include "light/LightManager_748E08.h"
#include "light/LightManager_4D6A00.h"

// 4D6720 LightManager::LightManager: Constructor: empty lists and default settings.
LightManager::LightManager() {}

typedef int zp0;
typedef int zp1;
typedef int zp2;
typedef int zp3;
typedef int zp4;
typedef int zp5;
typedef int zp6;
typedef int zp7;
typedef int zp8;
typedef int zp9;
typedef int zp10;
typedef int zp11;
typedef int zp12;
typedef int zp13;
typedef int zp14;
typedef int zp15;
typedef int zp16;
typedef int zp17;
typedef int zp18;
typedef int zp19;
typedef int zp20;
typedef int zp21;
typedef int zp22;
typedef int zp23;
typedef int zp24;
typedef int zp25;
typedef int zp26;
typedef int zp27;
typedef int zp28;
typedef int zp29;
typedef int zp30;
typedef int zp31;
typedef int zp32;
typedef int zp33;
typedef int zp34;
typedef int zp35;
typedef int zp36;
typedef int zp37;
typedef int zp38;
typedef int zp39;
typedef int zp40;
typedef int zp41;
typedef int zp42;
typedef int zp43;
typedef int zp44;
typedef int zp45;
typedef int zp46;
void Snd_4D6A00::RemoveLightOfObjectByColor(Slot_4D6A00 s, int t1, int t2, int t3, int a)
{
    if (!s.live())
        return;
    Nd_4D6A00 *n;
    unsigned char x, y, z;
    for (n = b.First(); n; n = b.Next()) {
        n->pl->GetBaseColor(&x, &y, &z);
        if (n->pl->s4.get() == s.get() && x == t1 && y == t2 && z == t3) {
            b.remove(n);
            MarkLitModelsDirty(n->pl, a, 0);
            delete n->pl;
            delete n;
            return;
        }
    }
    for (n = First(); n; n = Next()) {
        if (n->pl->s4.get() == s.get() && x == t1 && y == t2 && z == t3) {
            remove(n);
            delete n->pl;
            delete n;
            MarkAllDirty(a, 0);
            return;
        }
    }
}
// 4D6A00 LightManager::AttachLight: Makes a light that follows an object.
void Snd_4D6A00::AttachLight(Col_4D6A00 *c, Slot_4D6A00 s, int a)
{
    Vec3_4D6A00 v; Pl_4D6A00 *p = 0; if (!s.live())
        return;
    if (g_ad127c_4D6A00)
        p = g_ad127c_4D6A00->pl;
    Nd_4D6A00 *n = new Nd_4D6A00;
    n->pl = c;
    if (p) { v = c->getv0c() - p->pos;
        n->f10 = v.GetLength();
    } else
        n->f10 = 0.0f;
    n->pl->s4 = s;
    n->pl->m0 |= 0x40;
    if (n->pl->getv0c().EqualsRounded(Vec3_4D6A00(0, 0, 0))) {
        n->pl->setv0c(Vec3_4D6A00(s.obj()->GetPosition()) + n->pl->getv18());
    }
    InsertLight(n, a);
}
// 4DB9B0 LightManager::InsertLight: Puts a point light in the list, sorted by its distance from the camera; lights past the maximum count are not applied.
void Snd_4D6A00::InsertLight(Nd_4D6A00 *nd, int a)
{
    if (nd->pl->IsDirectional()) {
        add(nd);
        MarkLitModelsDirty(nd->pl, a, 0);
        return;
    }
    Nd_4D6A00 *nx;
    int placed = 0;
    int count = 0;
    Nd_4D6A00 *e = b.First();
    if (e) {
        nx = (Nd_4D6A00 *)e->nextNode();
        if (nd->f10 <= e->f10) {
            b.insBefore(nd, e);
            placed = 1;
        }
    } else nx = 0;
    while (nx) {
        if (placed)
            break;
        count++;
        if (nd->f10 > e->f10 && nd->f10 <= nx->f10) {
            b.insAfter(nd, e);
            placed = 1;
            break;
        }
        e = b.Next();
        nx = (Nd_4D6A00 *)e->nextNode();
    }
    if (!placed)
        b.append(nd);
    if (count < m30)
        MarkLitModelsDirty(nd->pl, a, 0);
}

// 4D7050 LightManager::RemoveLight: Deletes one given light.
void Snd_4D6A00::RemoveLight(Col_4D6A00 *c, int x)
{
    if (c) {
        Nd_4D6A00 *n;
        for (n = b.First(); n; n = b.Next()) {
            if (n->pl == c) {
                MarkLitModelsDirty(c, x, 0);
                b.remove(n);
                delete n->pl;
                delete n;
                return;
            }
        }
        for (n = First(); n; n = Next()) {
            if (n->pl == c) {
                MarkLitModelsDirty(c, x, 0);
                remove(n);
                delete n->pl;
                delete n;
                return;
            }
        }
    }
}
// 4D6CB0 LightManager::RemoveLightOfObject: Deletes the first light that belongs to an object.
void Snd_4D6A00::RemoveLightOfObject(Slot_4D6A00 s, int a)
{
    if (!s.live())
        return;
    Nd_4D6A00 *n;
    for (n = b.First(); n; n = b.Next()) {
        if (n->pl->s4.get() == s.get()) {
            b.remove(n);
            MarkLitModelsDirty(n->pl, a, 0);
            delete n->pl;
            delete n;
            return;
        }
    }
    for (n = First(); n; n = Next()) {
        if (n->pl->s4.get() == s.get()) {
            remove(n);
            delete n->pl;
            delete n;
            MarkAllDirty(a, 0);
            return;
        }
    }
}
// 4D7D50 LightManager::MarkAllDirty: Marks every model and the ground to be lit again.
void Snd_4D6A00::MarkAllDirty(int a, int m)
{
    Pl_4D6A00 *p = 0;
    if (g_ad127c_4D6A00)
        p = g_ad127c_4D6A00->pl;
    if (p) {
        Iter_4D6A00 *it = new Iter_4D6A00(p, 0);
        it->Restart();
        for (Emit_4D6A00 *e = it->First(); e; e = it->Next()) {
            if (a)
                {
                int f = m | 1;
                mark_4D6A00(e, f);
            }
            else
                mark_4D6A00(e, m);
        }
        ComputeGroundLight();
        if (g_ad127c_4D6A00)
            g_ad127c_4D6A00->RefreshChunkLight();
        delete it;
    }
}
static inline float scaled_4D6A00(Snd_4D6A00 *s, Col_4D6A00 *c, float r)
{
    if (!c->IsDirectional() && (c->m0 & 0x10)) {
        if ((char)(c->m0 >> 1) & 1)
            return s->f94 * r;
        return s->f90 * r;
    }
    return r;
}
// 4D7EC0 LightManager::MarkLitModelsDirty: Marks the models within reach of a light to be lit again.
void Snd_4D6A00::MarkLitModelsDirty(Col_4D6A00 *c, int x, int m)
{
    Pl_4D6A00 *p = 0;
    if (g_ad127c_4D6A00)
        p = g_ad127c_4D6A00->pl;
    if (p) {
        if (c->IsDirectional()) {
            MarkAllDirty(x, 0);
        } else {
        Iter_4D6A00 *it = new Iter_4D6A00(p, 0);
        it->Restart();
        for (Emit_4D6A00 *e = it->First(); e; e = it->Next()) {
            Vec3_4D6A00 dv = c->getv0c() - *e->GetWorldCenter();
            double len = dv.GetLength();
            float d = len - e->fdc;
            float r = c->get_f28();
            if (d < scaled_4D6A00(this, c, r)) {
                int f = m;
                if (x) f |= 1;
                if ((char)(c->m0 >> 3) & 1) f |= 2;
                mark_4D6A00(e, f);
            }
        }
        delete it;
        }
    }
}
