// vc5flags: /Oa
#include "ui/Gump_5C4FB0.h"
#ifdef U9_JP
#include "ui/FontCache.h"
struct G4970_007539B0 { char _p[8]; int f8; };
extern G4970_007539B0 *g_G4970_007539B0;      // 0x852158
extern char g_Env_410E10[];                   // 0x851E20: folder of the program
extern unsigned char *g_pcol5D;               // 0x7A4648: numbers of the colors of the interface
// jp 5C6920 TextColor: the color for text before the first font is chosen (set when the program starts)
unsigned short g_textColor_5C5940 = g_pcol5D[8];       // 0x13283B0
#endif

// 5C5940 Font_LoadAll: Loads the 19 fonts from the picture archive and sets their line spacing; returns 1.
int Font_LoadAll() {
#if U9_VER >= 118   // 1.07 loaded them again
    if (g_fonts_5C5940) return 1;
#endif
    g_nfonts_5C5940 = 0x13;
    g_fonts_5C5940 = (FontEnt_5C5940 *)operator new(0xe4);
    for (int i = 0; i < g_nfonts_5C5940; i++) {
        g_fonts_5C5940[i].bmp = g_BMgr_5C5940->LoadBitmap(g_fontIds_5C5940[i]);
        FontEnt_5C5940 *e = &g_fonts_5C5940[i];
        e->b = 0;
        e->c = 0;
    }
    FontEnt_5C5940 *f = g_fonts_5C5940;
    f[0].c = -6;
    f[1].c = -6;
    f[2].c = -6;
    f[3].c = -6;
    f[4].c = -6;
    f[5].c = -6;
    f[6].c = -6;
    f[7].c = -6;
    f[10].c = -1;
    f[11].c = -1;
    f[12].c = -1;
    f[15].c = -1;
    f[16].c = -1;
    f[17].c = -1;
    f[18].c = -1;
#ifdef U9_JP          // the letters themselves come from a Windows font
    FontCache_Open(g_Env_410E10, g_G4970_007539B0->f8);
#endif
    return 1;
}

// 5C5A10 Font_FreeAll: Frees the fonts; returns 1.
int Font_FreeAll() {
#if U9_VER >= 118
    if (g_fonts_5C5940) {
        for (int i = 0; i < g_nfonts_5C5940; i++) {
            operator delete(g_fonts_5C5940[i].bmp);
            g_fonts_5C5940[i].bmp = 0;
        }
        operator delete(g_fonts_5C5940);
        g_fonts_5C5940 = 0;
    }
#else
    for (int i = 0; i < g_nfonts_5C5940; i++)
        delete g_fonts_5C5940[i].bmp;
    delete g_fonts_5C5940;
#endif
#ifdef U9_JP
    FontCache_Close(g_Env_410E10);
#endif
    return 1;
}
