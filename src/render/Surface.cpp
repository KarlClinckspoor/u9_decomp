#include "render/Surface_754348.h"
#include "render/Palette.h"

// 5E13C0 Surface::Surface: Constructor of an empty software picture.
Surface_754348::Surface_754348() {
    w = 0;
    h = 0;
    m1c = 0;
    bytespp = 0;
    pix = 0;
    own = 0;
    flags = 0;
    tbl = 0;
    m448 = 0;
}

/* Surface_754348: 5 methods byte-matched by a class worker (N2_sonnet); model in include/cls/Surface_754348.h */
/* ---- all ---- */
// 5E3880 Surface::PlotPixel: Sets one pixel by calling SetPixel.
void Surface_754348::PlotPixel(int a, int b, int c) { SetPixel(a, b, c); }
#ifdef U9_JP
// jp 5E5A90 Surface::PlotPixelShaded: Sets one pixel with a brightness by calling SetPixelShaded.
void Surface_754348::PlotPixelShaded(int a, int b, int c, int d) { SetPixelShaded(a, b, c, d); }
#endif
#include "render/Surface_754348.h"
// 5E1650 Surface::GetPixel: Reads one byte at the place of a pixel.
short Surface_754348::GetPixel(int x, int y) {
    return ((char *)pix)[(w * y + x) * bytespp];
}
#include "render/Surface_754348.h"
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
// 5E3850 Surface::SetPalette: Copies a palette of 256 colors into the picture.
int Surface_754348::SetPalette_5E3850(int *p, int) {
    memcpy(pal, p, 1024);
    BuildColorTable();
    return 1;
}
#include "render/Surface_754348.h"
// 5E1C00 Surface::DrawFrame: Draws the outline of a rectangle.
void Surface_754348::DrawFrame(int a1, int a2, int a3, int a4, int a5) {
    DrawLine(a1, a2, a1, a4, a5);
    DrawLine(a3, a2, a3, a4, a5);
    DrawLine(a1, a2, a3, a2, a5);
    DrawLine(a1, a4, a3, a4, a5);
}
#include "render/Surface_754348.h"
void *operator new(unsigned);
// 5E1410 Surface::Create: Sets size and color depth and makes or takes over the pixel memory.
char Surface_754348::Create_5E1410(int ww, int hh, int bpp, char *buf, int f) {
    Release_5E15F0();
    if (buf) {
        pix = (unsigned char *)buf;
        own = 0;
    } else {
        pix = (unsigned char *)operator new((bpp * hh * ww) >> 3);
        own = 1;
    }
    if (pix == 0) return 0;
    m0c = ww - 1;
    m10 = hh - 1;
    m08 = 0;
    m04 = 0;
    w = ww;
    h = hh;
    m448 = ww;
    m1c = bpp;
    bytespp = bpp >> 3;
    if (bytespp > 1) {
        if (f) {
            m30 = 11;
            m34 = 5;
            m38 = 0;
            m28 = 0xf800;
            m2a = 0x7e0;
        } else {
            m30 = 10;
            m34 = 5;
            m38 = 0;
            m28 = 0x7c00;
            m2a = 0x3e0;
        }
        m2c = 0x1f;
        BuildColorTable();
    }
    flags |= 1;
    return 1;
}

/* fun_005e15f0 (promote_one) */
void operator delete(void *);
// 5E15F0 Surface::Release: Frees pixels and color table.
void Surface_754348::Release_5E15F0() {
    if ((flags & 1) && own)
        delete pix;
    delete tbl;
    tbl = 0;
    w = 0;
    m448 = 0;
    h = 0;
    m1c = 0;
    pix = 0;
    own = 0;
    flags = 0;
}

// 5E3840 not named: Empty virtual function of the software picture; no override shows its purpose.
void Surf_5E3840::vf014(int) {}
// 5E38A0 not named: Virtual function that only returns 0; its purpose was not found.
int Surf_5E3840::vf040() { return 0; }
// 5E38B0 Surface::GetPixels: Returns the address of the pixel memory.
int Surf_5E3840::GetPixels() { return m43c; }
// 5E38C0 not named: Virtual function that only returns 1; probably the partner of the one before it.
int Surf_5E3840::vf048() { return 1; }
// 5E3B80 Palette::SaveFile: Writes the colors to a file.
char Pal_5E3A30::SaveFile(const char *name)
{
    VB_5E3A30 f;
    if (!f.Open(name, 0xc0000000, 0, 2, 0x80))
        return 0;
    f.Write(p + 4, *(unsigned short *)(p + 2) << 2, -1);
    return 1;
}
