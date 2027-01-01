// vc5flags: /Od /Ox /Gy
/* Pk_O11h: fun_004d3c30 (O11h_sonnet) */
#include "input/Key.h"
inline void Cut(char *p, int n)
{
    int i;
    for (i = 0; p[i] = p[i + n], p[i + n]; i++)
        ;
    p[i] = 0;
}
// 4D3C30 Key_ParseName: Turns a key name such as ctrl+shift+f into a key code; shows a message box for an unknown name.
unsigned short __fastcall Key_ParseName_4D3C30(char *s)
{
    char msg[0x80];
    if (f711c10_4D(s, "undefined") == 0) return 0;
    char ctrl[] = "CTRL+"; char alt[] = "ALT+"; char shift[] = "SHIFT+"; char *mods[3] = { shift, alt, ctrl };
    unsigned short result = 0;
    for (int m = 0; m < 3; m++) {
        s = f713900_4D(s);
        char *p = f711510_4D3C(s, mods[m]);
        if (p) {
            result |= (int)pow(2.0, m + 8);
            Cut(p, strlen(mods[m]));
        }
    }
    char found = 0;
    if (strlen(s) == 1) {
        for (int i = 0; i < g_nshift_788DF8; i++) {
            if (s[0] == g_shift_788D50[i].c) { result |= 0x100; s[0] = g_shift_788D50[i].b; }
        }
    }
    int j;
    for (j = 0; j < g_nkeys_7897A0; j++) { if (f711c10_4D(s, g_keys_788E00[j].name) == 0) { found = 1; break; } }
    if (found) {
        result |= g_keys_788E00[j].key; if (g_keys_788E00[j].f) result |= 0x800; return (unsigned short)result;
    }
#ifdef U9_JP          // Shift-JIS as numbers: "There is a problem in the keymap file." ... " cannot be used"
    strcpy(msg, "\203L\201[\203}\203b\203v\203t\203@\203C\203\213\202\311\226\342\221\350\202\252\202\240\202\350\202\334\202\267\201B\012"); strcat(msg, s); strcat(msg, " \202\315\216g\202\246\202\334\202\271\202\361");
#else
    strcpy(msg, "There is an error in your keymap file.  "); strcat(msg, s); strcat(msg, " is not a recognized key.");
#endif
    MessageBoxA(0, msg, 0, 0x40);
    return 0;
}