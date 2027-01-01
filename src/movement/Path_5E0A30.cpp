#include "movement/Path_5E0A30.h"
// 5E1340 Surface_PackColor: Packs red, green and blue into 16 bits, with 6 or 5 bits of green as the screen needs.
unsigned __fastcall Surface_PackColor(unsigned char r, unsigned char g, unsigned char b, PixFmt_5E1340 *f)
{
    int rs = f->rs, bs = f->bs;
    int t;
    if (rs < bs) t = (bs == 11); else t = (rs == 11);
#ifdef U9_JP          // with 5 bits of green the top bit is set
    if (t) return ((g >> 2) << f->gs) | ((r >> 3) << rs) | ((b >> 3) << bs);
    return 0x8000 | ((g >> 3) << f->gs) | ((r >> 3) << rs) | ((b >> 3) << bs);
#else
    unsigned gg = t ? (g >> 2) : (g >> 3);
    return (gg << f->gs) | ((unsigned)(r >> 3) << rs) | ((b >> 3) << bs);
#endif
}
// 5E0A30 Path_FindInDirs: Looks for a file in a list of directories separated by semicolons. Unused.
char *__fastcall Path_FindInDirs(char *name, char *path)
{
    W_5E0A30 c(name);
    char buf[260];
    strcpy(buf, path);
    if (File_Exists_5DEB20_10_5DEB20_11_5DEB20_12_5DEB20_13_5DEB20_14(name)) {
        f726a00_5E0A30(c.dir, 0x42);
        return Path_Build_5DFEC0_10_5DFEC0_11_5DFEC0_12_5DFEC0_13_5DFEC0_14_5DFEC0_15_5DFEC0_16_5DFEC0_17_5DFEC0_18_5DFEC0_19_5DFEC0_20_5DFEC0_21(c.drive, c.dir, c.fname, c.fext);
    }
    {
        char *p = f714830_5E0A30(buf, g_sep1_5E0A30);
        while (1) {
            strcpy(c.dir, p);
            if (File_Exists_5DEB20_10_5DEB20_11_5DEB20_12_5DEB20_13_5DEB20_14(Path_Build_5DFEC0_10_5DFEC0_11_5DFEC0_12_5DFEC0_13_5DFEC0_14_5DFEC0_15_5DFEC0_16_5DFEC0_17_5DFEC0_18_5DFEC0_19_5DFEC0_20_5DFEC0_21(c.drive, c.dir, c.fname, c.fext)))
                return Path_Build_5DFEC0_10_5DFEC0_11_5DFEC0_12_5DFEC0_13_5DFEC0_14_5DFEC0_15_5DFEC0_16_5DFEC0_17_5DFEC0_18_5DFEC0_19_5DFEC0_20_5DFEC0_21(c.drive, c.dir, c.fname, c.fext);
            p = f714830_5E0A30(0, g_sep2_5E0A30);
            if (!p) break;
        }
    }
    return 0;
}
