// Surface_754348: software surface / bitmap (16/8/24 bpp), no base class (copy of Surface_754348.h, blitter signatures, plus DrawSprite; never include both).
#pragma once
typedef unsigned char u8;
typedef unsigned short u16;
struct Bm_5E2BA0 { int fl, w, h, ox, oy; int row[1]; };        // RLE bitmap: +14 self-relative row offsets
class Surface_754348;
// 0x5E1340: pack r,g,b to a pixel (__fastcall: r in ecx, g in edx, b + this on the stack)
unsigned short __fastcall Pack_5E1340(unsigned char r, unsigned char g, unsigned char b, Surface_754348 *s);
class Surface_754348 {
public:
    Surface_754348();
    virtual ~Surface_754348();                                   // 0x00
    virtual void DrawLine(int, int, int, int, int);                 // 0x04 line
    virtual char Create_5E1410(int w, int h, int bpp, char *buf, int f); // 0x08
    virtual void BuildColorTable();                               // 0x0C palette -> 16bit table
    virtual void Release_5E15F0();                               // 0x10 release
    virtual void vf014();                                        // 0x14
    virtual int  SetPalette_5E3850(int *pal, int);                  // 0x18
    virtual void Fill_5E3120(int c);                          // 0x1C fill
    virtual void DrawFrame(int, int, int, int, int);        // 0x20 rect outline
    virtual void DrawXorLine(int, int, int, int, u16);                 // 0x24 xor line
    virtual void DrawLine16(int, int, int, int, u16);                 // 0x28 line, 16 bit
    virtual void DrawDottedLine(int, int, int, int, u16);                 // 0x2C dotted line
    virtual void FillRect(int, int, int, int, u16);                 // 0x30 filled rectangle
    int DrawSprite16From8(struct Bm_5E2BA0 *, int x, int y);               // RLE blit, 8 bit source
    int DrawSprite16From16(struct Bm_5E2BA0 *, int x, int y);               // RLE blit, 16 bit source
    int DrawSprite(struct Bm_5E2BA0 *, int x, int y);               // RLE blit, 8 bit surface; hands 16 bit surfaces on
    virtual void PlotPixel(int, int, int);                  // 0x34
    virtual void SetPixel(int x, int y, int c);            // 0x38 put pixel
#ifdef U9_JP    // two more, for the soft edges of the letters: brightness 1 to 4 quarters (the later places move by 8)
    virtual void PlotPixelShaded(int x, int y, int c, int brightness);   // 0x3C
    virtual void SetPixelShaded(int x, int y, int c, int brightness);    // 0x40
#endif
    virtual short GetPixel(int x, int y);                  // 0x3C get pixel
    virtual void vf040();
    virtual void vf044();
    virtual void vf048();

    int m04, m08, m0c, m10;
    int w, h, m1c, bytespp;
    int m24;
    u16 m28, m2a, m2c, m2e;
    int m30, m34, m38;
    unsigned char pal[256][4];      // 0x3c
    unsigned char *pix;             // 0x43c
    char own;                       // 0x440
    char flags;                     // 0x441
    unsigned char *tbl;             // 0x444
    int m448;
};
