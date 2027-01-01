/* O17a: 41B3D0, layout of the lines of a text widget (vtable 7423C8, slot 5C) and the line under the mouse */
#ifndef O17A_41B3D0_H
#define O17A_41B3D0_H
struct Pt_O17a_41B3D0 { int x, y; };
extern "C" { __declspec(dllimport) int __stdcall GetCursorPos(Pt_O17a_41B3D0 *); }
#ifdef U9_JP          // a margin above and below
struct Rc_O17a_41B3D0 { int l, t, r, b; void clear(int m) { r = 0; t = m; l = 0; b = m; } };
#else
struct Rc_O17a_41B3D0 { int l, t, r, b; void clear() { r = 0; t = 0; l = 0; b = 0; } };
#endif
struct Font_O17a_41B3D0 {
    int a, b, c; int **d; int e, f;
    void MeasureLines(Rc_O17a_41B3D0 *, int, int);
    void MeasureText(Rc_O17a_41B3D0 *, char *, int);
};
class Cls_O17a_41B3D0 {
public:
    virtual ~Cls_O17a_41B3D0();
    char _4[0x28];
    Rc_O17a_41B3D0 box;          /* +2c */
    char _3c[0x30];
    Font_O17a_41B3D0 font;       /* +6c */
    int f84;
    char *f88;
    Rc_O17a_41B3D0 *f8c;         /* one rectangle per line */
    int f90, f94;
    void Layout();
};
#endif
