// vc5flags: /Oa
/* Pk_O3b: fun_005c7090 (O3b_sonnet) */
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4;
#endif
#include "ui/TextPaginator_5C62C0.h"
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
int Lx_5C62C0::GetCharPosition(int len, int *pn, int *px, int *py) {
    Rewind();
    int hit = 0;
    while (!hit) {
        f30 += g_ops_5C62C0[ev[idx]].a;
        idx++;
        switch (ev[idx]) {
        case 0xe: {
            unsigned char *p = GetStepData();
            char *s = (char *)lines[line] + col;
            int n = *p;
            if (n > len) { n = len; hit = 1; }
            if (n > 0) {
                Rc_5C62C0 r;
                MeasureText(&r, s, (int)(s + n));
                x += r.c - r.a;
                col += n;
                len -= n;
            }
            break;
        }
        case 0x11: {
            int *p = (int *)GetStepData();
            x = p[0];
            y = p[1];
            break;
        }
        case 5: case 6:
            n20++;
            break;
        case 1: case 2:
            n1c++;
            break;
        case 9:
            w = *GetStepData();
            break;
        case 3: case 4:
            break;
        default:
            Debug_Print_556480_10_556480_11(s_Inv_5C7090);
        case 0:
            *pn = n1c;
            *px = x;
            *py = y;
            return 0;
        }
        Op_5C62C0 *op = &g_ops_5C62C0[ev[idx]];
        int d = op->c;
        col += d;
        len -= d;
    }
    *pn = n1c;
    *px = x;
    *py = y;
    return 1;
}
