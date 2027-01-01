// vc5flags: /Oa
/* Pk_O3b: fun_005c7230 (O3b_sonnet) */
#ifdef U9_JP   // symbol-number padding
typedef int zjp0;
#endif
#include "ui/TextPaginator_5C62C0.h"
typedef int pd0;
typedef int pd1;
typedef int pd2;
typedef int pd3;
typedef int pd4;
typedef int pd5;
typedef int pd6;
typedef int pd7;
typedef int pd8;
typedef int pd9;
typedef int pd10;
typedef int pd11;
typedef int pd12;
typedef int pd13;
typedef int pd14;
typedef int pd15;
typedef int pd16;
typedef int pd17;
typedef int pd18;
typedef int pd19;
typedef int pd20;
typedef int pd21;
typedef int pd22;
typedef int pd23;
typedef int pd24;
typedef int pd25;
typedef int pd26;
typedef int pd27;
typedef int pd28;
typedef int pd29;
typedef int pd30;
typedef int pd31;
typedef int pd32;
typedef int pd33;
typedef int pd34;
typedef int pd35;
typedef int pd36;
typedef int pd37;
typedef int pd38;
typedef int pd39;
typedef int pd40;
typedef int pd41;
typedef int pd42;
typedef int pd43;
typedef int pd44;
typedef int pd45;
typedef int pd46;
typedef int pd47;
typedef int pd48;
typedef int pd49;
typedef int pd50;
typedef int pd51;
typedef int pd52;
typedef int pd53;
typedef int pd54;
typedef int pd55;
typedef int pd56;
typedef int pd57;
typedef int pd58;
typedef int pd59;
typedef int pd60;
typedef int pd61;
typedef int pd62;
typedef int pd63;
typedef int pd64;
typedef int pd65;
typedef int pd66;
typedef int pd67;
typedef int pd68;
typedef int pd69;
typedef int pd70;
typedef int pd71;
typedef int pd72;
typedef int pd73;
typedef int pd74;
typedef int pd75;
typedef int pd76;
typedef int pd77;
typedef int pd78;
typedef int pd79;
typedef int pd80;
typedef int pd81;
typedef int pd82;
typedef int pd83;
typedef int pd84;
typedef int pd85;
typedef int pd86;
typedef int pd87;
typedef int pd88;
typedef int pd89;
typedef int pd90;
typedef int pd91;
typedef int pd92;
typedef int pd93;
typedef int pd94;
typedef int pd95;
typedef int pd96;
typedef int pd97;
typedef int pd98;
typedef int pd99;
typedef int pd100;
typedef int pd101;
typedef int pd102;
typedef int pd103;
typedef int pd104;
typedef int pd105;
typedef int pd106;
typedef int pd107;
typedef int pd108;
typedef int pd109;
typedef int pd110;
typedef int pd111;
typedef int pd112;
typedef int pd113;
typedef int pd114;
typedef int pd115;
typedef int pd116;
typedef int pd117;
typedef int pd118;
typedef int pd119;
typedef int pd120;
typedef int pd121;
typedef int pd122;
typedef int pd123;
typedef int pd124;
typedef int pd125;
typedef int pd126;
typedef int pd127;
typedef int pd128;
typedef int pd129;
typedef int pd130;
typedef int pd131;
typedef int pd132;
typedef int pd133;
typedef int pd134;
typedef int pd135;
typedef int pd136;
typedef int pd137;
typedef int pd138;
typedef int pd139;
typedef int pd140;
typedef int pd141;
typedef int pd142;
typedef int pd143;
typedef int pd144;
typedef int pd145;
typedef int pd146;
typedef int pd147;
typedef int pd148;
typedef int pd149;
typedef int pd150;
typedef int pd151;
typedef int pd152;
typedef int pd153;
typedef int pd154;
typedef int pd155;
int Lx_5C62C0::GetCharAtPoint(unsigned a, int px, int py, int *out) {
    Rewind();
    int hit = 0;
    *out = 0;
    while (!hit) {
        f30 += g_ops_5C62C0[ev[idx]].a;
        idx++;
        switch (ev[idx]) {
        case 0xe: {
            unsigned char *p = GetStepData();
            Rc_5C62C0 r; int k = 0; char *s = (char *)lines[line] + col; int len = *p;
            for (; k < len; k++) { MeasureText(&r, s, (int)(s + 1)); if (a == (unsigned)n1c && g_PtInRect_5C62C0(&r, Pt_5C62C0(px - x, py - y))) {
                        hit = 1;
 if (px - r.a - x > r.c - px + x) (*out)++;
                        break;
                    } x += r.c - r.a; s++; (*out)++; col++;  }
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
        case 3: case 4:
            break;
        case 9:
            w = *GetStepData();
            break;
        default:
            Debug_Print_556480_10_556480_11(s_Inv_5C7230);
        case 0:
            return 0;
        }
        Op_5C62C0 *op = &g_ops_5C62C0[ev[idx]];
        int d = op->c;
        col += d;
        *out += d;
    }
    return 1;
}
