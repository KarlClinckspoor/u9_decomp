#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1;
#endif
#include "render/Camera_55EDA0.h"
// 56 unused typedefs: operand order of 55F5B0 (from 39) and 560290 (55-57, period 8)
#define T8(a) typedef int a##0; typedef int a##1; typedef int a##2; typedef int a##3; typedef int a##4; typedef int a##5; typedef int a##6; typedef int a##7;
T8(tqa_D3a) T8(tqb_D3a) T8(tqc_D3a) T8(tqd_D3a) T8(tqe_D3a) T8(tqf_D3a) T8(tqg_D3a)
// 55EDA0 Camera::SetHorizontalFieldOfView: Sets only the horizontal field of view.
void Cam_55EDA0_D3a::SetHorizontalFieldOfView(float x)
{
    if (x < 20.0f) f15c = 20.0f;
    else if (x > 160.0f) f15c = 160.0f;
    else f15c = x;
    float h = f15c * 0.5f;
    f8 = fa4 / tan(h * 0.01745329238474369f);
    UpdateFrustumPlanes();
}
// 55EE20 Camera::SetVerticalFieldOfView: Sets only the vertical field of view.
void Cam_55EDA0_D3a::SetVerticalFieldOfView(float y)
{
    if (y < 20.0f) f160 = 20.0f;
    else if (y > 160.0f) f160 = 160.0f;
    else f160 = y;
    float h = f160 * 0.5f;
    fc = fa8 / tan(h * 0.01745329238474369f);
    UpdateFrustumPlanes();
}
// 55F3F0 Camera::SetNearClip: Sets the near clip distance, at least 1.
void Cam_55EDA0_D3a::SetNearClip(float v)
{
    f168 = v;
    if (v < 1.0f) f168 = 1.0f;
    f1c4 = 1.0f;
    f1cc = -f168;
    if (m4) m4->v18(f168);
}
// 55F510 Camera::SetPosition: Sets the camera position.
void Cam_55EDA0_D3a::SetPosition(const V3_55EDA0_D3a *p) { c4.Assign(p); f14c = 1; f220 = 0; }
// 55F540 Camera::SetPositionXYZ: Sets the camera position from three numbers.
void Cam_55EDA0_D3a::SetPositionXYZ(float x, float y, float z) { c4.x = x; c4.y = y; c4.z = z; f14c = 1; f220 = 0; }
// 55F580 Camera::Move: Moves the camera by a vector.
void Cam_55EDA0_D3a::Move_55F580(const V3_55EDA0_D3a &d) { c4.Add(d); f14c = 1; f220 = 0; }
// 55F5B0 Camera::MoveXYZ: Moves the camera by three numbers.
void Cam_55EDA0_D3a::MoveXYZ(float x, float y, float z) { c4.x += x; c4.y += y; c4.z += z; f14c = 1; f220 = 0; }
// 55F610 Camera::SetRotation: Sets the rotation and works out the three angles.
void Cam_55EDA0_D3a::SetRotation(const Q_55EDA0_D3a &q)
{
    d0 = q;
    d0.angles(&f140, &f144, &f148);
    f14c = 1;
    f220 = 0;
}
// 55F670 Camera::Rotate: Adds a rotation and works out the three angles.
void Cam_55EDA0_D3a::Rotate(const Q_55EDA0_D3a &q)
{
    d0 = Quaternion_Multiply(q, d0);
    d0.angles(&f140, &f144, &f148);
    f14c = 1;
    f220 = 0;
}
// 55F8B0 Camera::AddRoll: Tilts the camera about the view direction.
void Cam_55EDA0_D3a::AddRoll(float v)
{
    f148 += v;
    d0.SetFromEulerVector(V3_55EDA0_D3a(f144, f148, f140));
    f14c = 1;
    f220 = 0;
}
// 560280 not named: Empty exit function of a static vector.
void f560280_D3a() {}
// sphere against the view volume; f17c keeps which planes the sphere touches
// 560290 Camera::TestModelVisible: Returns true if the model's sphere is in view and notes which of the seven planes cut it.
bool Cam_55EDA0_D3a::TestModelVisible(Obj_55EDA0_D3a *p)
{
#if U9_VER < 118    // padding: four names more before the static one decide the operand order of 1.05 and 1.07
    typedef int zp0, zp1, zp2, zp3;
#endif
#if U9_VER < 105    // padding: 11 more for 1.03
    typedef int zq0, zq1, zq2, zq3, zq4, zq5, zq6, zq7, zq8, zq9, zq10;
#endif
    static V3_55EDA0_D3a v;
    if (f220 == 0) UpdateFrustumCorners();
    f17c = 0;
    if (p->f16)
        v.Assign(p->GetWorldCenter());
    else
        m44.TransformPointTo(p->GetWorldCenter(), &v);
    if (v.y + p->r < f168) return false;
    if (v.y - p->r < f168 + 0.01625f) f17c = 0x10;
    if (p->f6) {
        if ((float)(v.y - p->r) > f16c) return false;
        if (v.y + p->r > f16c - 0.01625f) f17c |= 0x20;
    } else {
        if ((float)(v.y - p->r) > f170) return false;
        if (v.y + p->r > f170 - 0.01625f) f17c |= 0x40;
    }
    float d = (float)(f184 * v.y) + (float)(f180 * v.x);
    if (d + p->r < 0.0f) return false;
    if (d - p->r < 0.01625f) f17c |= 1;
    d = (float)(f194 * v.y) + (float)(f190 * v.x);
    if (d + p->r < 0.0f) return false;
    if (d - p->r < 0.01625f) f17c |= 2;
    d = (float)(f1a4 * v.y) + (float)(f1a8 * v.z);
    if (d + p->r < 0.0f) return false;
    if (d - p->r < 0.01625f) f17c |= 4;
    d = (float)(f1b4 * v.y) + (float)(f1b8 * v.z);
    if (d + p->r < 0.0f) return false;
    if (d - p->r < 0.01625f) f17c |= 8;
    return true;
}
// 560560 Camera::SetAllClipFlags: Marks all planes as cutting.
void Cam_55EDA0_D3a::SetAllClipFlags() { f17c = 0xbf; }
// 560670 not named: Empty function with one argument, unused.
void __stdcall f560670_D3a(int) {}
// 561C90 Camera::TransformAndProjectVertices: Turns the vertices into camera space and projects them on the screen.
void Cam_55EDA0_D3a::TransformAndProjectVertices(Mesh_55EDA0_D3a *m)
{
    int n = m->n;
    Vt_55EDA0_D3a *p = m->GetPoints();
    while (n--) {
        m44.TransformPointTo(&p->a, &p->b);
        p->b.x = p->b.x * f8 / p->b.y + fa4;
        p->b.z = fa8 - p->b.z * fc / p->b.y;
        p++;
    }
}
// 561D50 Camera::CopyVertices: Copies the vertices as if already in camera space.
void __stdcall CopyVertices(Mesh_55EDA0_D3a *m)
{
    int n = m->n;
    Vt_55EDA0_D3a *p = m->GetPoints();
    while (n--) {
        p->b.Assign(&p->a);
        p++;
    }
}
// 562B10 not named: Empty exit function of a static vector.
void f562b10_D3a() {}
// screen triangle against the window: sets clip bits 2..5 of the device, 1 = something is visible
// 562B20 Camera::TestTriangleOnScreen: Returns 1 if a projected triangle touches the screen and tells the renderer which edges cut it.
int Cam_55EDA0_D3a::TestTriangleOnScreen(const V3_55EDA0_D3a *a, const V3_55EDA0_D3a *b, const V3_55EDA0_D3a *c)
{
    static unsigned char clip;
    static int visible;
    visible = 0;
    m4->fl &= ~0x3c;
    clip = 0x3c;
    float x0 = min3_D3a(a->x, b->x, c->x);
    float x1 = max3_D3a(a->x, b->x, c->x);
    float y0 = min3_D3a(a->y, b->y, c->y);
    float y1 = max3_D3a(a->y, b->y, c->y);
    float w = (float)f150 - 0.5f;
    float h = (float)f158 - 0.5f;
    if (x0 < w && x1 > 0.5 && y0 < h && y1 > 0.5) {
        if (!(x0 > 0.5)) clip &= ~4;
        if (!(x1 < w)) clip &= ~8;
        if (!(y0 > 0.5)) clip &= ~0x10;
        if (!(y1 < h)) clip &= ~0x20;
        visible = 1;
    }
    m4->fl |= clip;
    f230 += visible;
    return visible;
}
// 562D40 not named: Returns 0, unused.
int Cam_55EDA0_D3a::f562d40_D3a(int, int) { return 0; }
// screen position + depth to world
// 562D50 Camera::ScreenToWorld: Turns a screen point and a depth into a world position.
void Cam_55EDA0_D3a::ScreenToWorld(float x, float d, float y, float *ox, float *oy, float *oz)
{
    V3_55EDA0_D3a l, o;
    l.y = d;
    l.x = (x - fa4) * d / f8;
    l.z = -(y - fa8) * d / fc;
    m74.TransformPointTo(&l, &o);
    *ox = o.x;
    *oy = o.y;
    *oz = o.z;
}
// 562DE0 Camera::ScreenToWorldInt: Same with whole numbers.
void Cam_55EDA0_D3a::ScreenToWorldInt(int x, int d, int y, int *ox, int *oy, int *oz)
{
    V3_55EDA0_D3a l, o;
    float fd = (float)d;
    l.y = fd;
    l.x = ((float)x - fa4) * fd / f8;
    l.z = -((float)y - fa8) * fd / fc;
    m74.TransformPointTo(&l, &o);
    *ox = (int)o.x;
    *oy = (int)o.y;
    *oz = (int)o.z;
}
// 562ED0 Camera::WorldToScreenWithDepth: Turns a world position into a screen point and depth.
void Cam_55EDA0_D3a::WorldToScreenWithDepth(const V3_55EDA0_D3a *p, float *ox, float *oy, float *oz)
{
    V3_55EDA0_D3a l;
    m44.TransformPointTo(p, &l);
    *ox = f8 * l.x / l.y + fa4;
    *oy = fa8 - fc * l.z / l.y;
    *oz = l.y;
}
// 5636C0 Camera::ResetFarClip: Sets the far clip distance from the options, 3500 if the option is 1.
void Cam_55EDA0_D3a::ResetFarClip()
{
    unsigned dist = g_far_D3a;
    float v = (float)dist;
    if (v == 1.0f) v = 3500.0f;
    setfar(v);
}
