// vc5flags: /Oa
/* Pk_O11a: fun_005c62c0 (O11a_sonnet) */
#include "ui/TextPaginator_5C6B10.h"
// 15 unused names: operand order depends on the number of declarations in front
typedef int zq0; typedef int zq1; typedef int zq2; typedef int zq3; typedef int zq4; typedef int zq5; typedef int zq6; typedef int zq7; typedef int zq8; typedef int zq9;
typedef int zq10; typedef int zq11; typedef int zq12; typedef int zq13; typedef int zq14;
#ifdef U9_JP
int __fastcall Font_CannotBeginLine(unsigned c);    // jp 5CAEE0
int __fastcall Font_CannotEndLine(unsigned c);      // jp 5CAF20
// 5C62C0 TextPaginator::MeasureWord: (Japanese) A word also ends after every two-byte letter, except that no line may end with an
// opening bracket or begin with a closing one, a full stop or the like. So Japanese text is broken between any two other letters.
Rs_5C62C0 Lx_5C62C0::MeasureWord() {
    Rs_5C62C0 r;
    r.b = &lines[line][col];
    r.p = &lines[line][col];
    r.a = 0;
    r.w = 0;
    unsigned char *s = (unsigned char *)&lines[line][col];
    for (;; s++) {
        int c = *s;
        if (!(c > 0x20 || c == 8)) break;
        switch (c) {
        case 1: {
            fnt_5C6090(w)->Text_LookUpMacro(&s);
            r.b = (char *)s; r.p = (char *)s;
            r.w += Font_GetCharWidth(*s);
            break;
        }
        case 8: {
            r.p = (char *)s - 1;
            r.b = (char *)s;
            r.w += Font_GetCharWidth(*s);
            return r;
        }
        default: {
            if (Font_IsTwoBytes(c)) {
                int k = *s;
                s++;
                r.b = (char *)s; r.p = (char *)s;
                k = k << 8 | *s;
                r.w += Font_GetCharWidth(k);
                r.a = r.w;
                if (Font_CannotEndLine(k)) break;
                int n = s[1];
                if (!Font_IsTwoBytes(n)) return r;
                if (!Font_CannotBeginLine(n << 8 | s[2])) return r;
                break;
            }
            r.b = (char *)s; r.p = (char *)s;
            r.w += Font_GetCharWidth(*s);
            r.a = r.w;
            break;
        }
        }
    }
    return r;
}
#else
Rs_5C62C0 Lx_5C62C0::MeasureWord() {
    Rs_5C62C0 r;
    r.b = &lines[line][col];
    r.p = &lines[line][col];
    r.a = 0;
    r.w = 0;
    unsigned char *s = (unsigned char *)&lines[line][col];
    for (;; s++) {
        int c = *s;
        if (!(c > 0x20 || c == 8)) break;
        switch (c) {
        case 1: {
            fnt_5C6090(w)->Text_LookUpMacro(&s);
            r.b = (char *)s; r.p = (char *)s;
            r.w += fnt_5C6090(w)->GetTextWidth(s);
            break;
        }
        case 8: {
            r.b = (char *)s;
            r.p = (char *)s - 1;
            unsigned char h2 = *s;
            r.a += fnt_5C6090(w)->adv(h2);
            return r;
        }
        default: {
            r.b = (char *)s; r.p = (char *)s;
            unsigned char h = *s;
            r.w += fnt_5C6090(w)->adv(h);
            r.a = r.w;
            break;
        }
        }
    }
    return r;
}
#endif
