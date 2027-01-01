// vc5flags: /Od /Ox /Gy /Oa
#ifdef U9_JP
// The letters of the Japanese version. Windows draws each letter once, white on black, with the font named in fcache.ini;
// the points are kept in one block of memory, which is written to fcache.dbc at the end and read again at the next start.
// The pictures of letters in the archive (Font_LoadAll) are still loaded but no longer drawn.
//
// fcache.ini, section [Font]: Family (MS Gothic), Weight (400), CharSet (128 = Shift-JIS), Use16BitFont (0).
// Use16BitFont 1, on a screen with 16-bit colors: letters are drawn in double size, and each square of 2 x 2 points becomes one point
// with a brightness of 0 to 4 quarters. Otherwise a point is either 0 or 4.
// Other settings than those in fcache.dbc: all letters are drawn again.
#ifdef U9_JP   // symbol-number padding: stands for the many names of the Windows headers (64 or more were needed, 90 fits all functions)
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39,zjp40,zjp41,zjp42,zjp43,zjp44,zjp45,zjp46,zjp47,zjp48,zjp49,zjp50,zjp51,zjp52,zjp53,zjp54,zjp55,zjp56,zjp57,zjp58,zjp59,zjp60,zjp61,zjp62,zjp63,zjp64,zjp65,zjp66,zjp67,zjp68,zjp69,zjp70,zjp71,zjp72,zjp73,zjp74,zjp75,zjp76,zjp77,zjp78,zjp79,zjp80,zjp81,zjp82,zjp83,zjp84,zjp85,zjp86,zjp87,zjp88,zjp89;
#endif
#include "ui/FontCache.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long DWORD;
typedef void *HANDLE;
struct RECT { long left, top, right, bottom; };
struct SIZE { long cx, cy; };
struct ABC { int abcA; unsigned abcB; int abcC; };
struct LOGBRUSH { unsigned lbStyle; DWORD lbColor; long lbHatch; };
struct PALETTEENTRY { u8 peRed, peGreen, peBlue, peFlags; };
struct LOGPALETTE { u16 palVersion, palNumEntries; PALETTEENTRY palPalEntry[1]; };
struct RGBQUAD { u8 rgbBlue, rgbGreen, rgbRed, rgbReserved; };
struct BITMAPINFOHEADER {
    DWORD biSize; long biWidth, biHeight; u16 biPlanes, biBitCount; DWORD biCompression, biSizeImage;
    long biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant;
};
struct BITMAPINFO { BITMAPINFOHEADER bmiHeader; RGBQUAD bmiColors[1]; };
struct TEXTMETRIC {
    long tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading, tmAveCharWidth, tmMaxCharWidth, tmWeight, tmOverhang,
        tmDigitizedAspectX, tmDigitizedAspectY;
    u8 tmFirstChar, tmLastChar, tmDefaultChar, tmBreakChar, tmItalic, tmUnderlined, tmStruckOut, tmPitchAndFamily, tmCharSet;
};
#define WINAPI __declspec(dllimport)
extern "C" {
WINAPI char *__stdcall lstrcpyA(char *, const char *);
WINAPI char *__stdcall lstrcatA(char *, const char *);
WINAPI int __stdcall lstrlenA(const char *);
WINAPI int __stdcall lstrcmpA(const char *, const char *);
WINAPI DWORD __stdcall GetPrivateProfileStringA(const char *, const char *, const char *, char *, DWORD, const char *);
WINAPI unsigned __stdcall GetPrivateProfileIntA(const char *, const char *, int, const char *);
WINAPI HANDLE __stdcall CreateFileA(const char *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
WINAPI DWORD __stdcall GetFileSize(HANDLE, DWORD *);
WINAPI int __stdcall ReadFile(HANDLE, void *, DWORD, DWORD *, void *);
WINAPI int __stdcall WriteFile(HANDLE, const void *, DWORD, DWORD *, void *);
WINAPI int __stdcall CloseHandle(HANDLE);
WINAPI void *__stdcall GlobalAlloc(unsigned, DWORD);
WINAPI void *__stdcall GlobalFree(void *);
WINAPI HANDLE __stdcall CreateCompatibleDC(HANDLE);
WINAPI int __stdcall DeleteDC(HANDLE);
WINAPI HANDLE __stdcall SelectObject(HANDLE, HANDLE);
WINAPI int __stdcall DeleteObject(HANDLE);
WINAPI HANDLE __stdcall CreatePalette(const LOGPALETTE *);
WINAPI HANDLE __stdcall SelectPalette(HANDLE, HANDLE, int);
WINAPI HANDLE __stdcall CreateDIBSection(HANDLE, const BITMAPINFO *, unsigned, void **, HANDLE, DWORD);
WINAPI HANDLE __stdcall CreateFontA(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, const char *);
WINAPI int __stdcall GetTextMetricsA(HANDLE, TEXTMETRIC *);
WINAPI HANDLE __stdcall CreateBrushIndirect(const LOGBRUSH *);
WINAPI int __stdcall SetStretchBltMode(HANDLE, int);
WINAPI int __stdcall SetBrushOrgEx(HANDLE, int, int, void *);
WINAPI DWORD __stdcall SetTextColor(HANDLE, DWORD);
WINAPI DWORD __stdcall SetBkColor(HANDLE, DWORD);
WINAPI int __stdcall SetBkMode(HANDLE, int);
WINAPI int __stdcall GetTextExtentPoint32A(HANDLE, const char *, int, SIZE *);
WINAPI int __stdcall GetCharABCWidthsA(HANDLE, unsigned, unsigned, ABC *);
WINAPI int __stdcall TextOutA(HANDLE, int, int, const char *, int);
WINAPI int __stdcall SetRect(RECT *, int, int, int, int);
WINAPI int __stdcall FillRect(HANDLE, const RECT *, HANDLE);
void *memcpy(void *, const void *, unsigned);
int memcmp(const void *, const void *, unsigned);
unsigned strlen(const char *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
}
#pragma intrinsic(memcpy, memcmp, strlen, strcpy, strcat)

enum { LETTERS = 0x2d0f, NBITS = 144000 };     // 256 letters of one byte and the table of 60 x 188, without the last place
struct FontFileGlyph { char x, y, w, h, adv, pitch; int off; };    // off 0: not drawn yet, 1: drawn and empty, else place in bits
struct FontFile {                   // fcache.dbc, the same in memory
    char family[64];                // +00
    int charset;                    // +40
    int weight;                     // +44
    int lineHeight;                 // +48
    int ascent;                     // +4c
    int below;                      // +50 empty rows under a line
    int above;                      // +54 empty rows over a line
    int smooth;                     // +58
    unsigned size;                  // +5c bytes in bits
    unsigned used;                  // +60
    unsigned count;                 // +64
    FontFileGlyph g[LETTERS];       // +68
    char magic[5];                  // +21d1c
    u8 bits[1];                     // +21d21
};

char g_fcSection[] = "Font";         // 0x7A424C
HANDLE g_fcOldPalette;              // 0x13283C0
RECT g_fcRect;                      // 0x13283C8 the whole picture, 64 x 64
FontFile *g_fcFile;                 // 0x13283D8
HANDLE g_fcOldBitmap;               // 0x13283DC
HANDLE g_fcOldFont;                 // 0x13283E0
HANDLE g_fcBitmap;                  // 0x13283E4
HANDLE g_fcFont;                    // 0x13283E8
HANDLE g_fcPalette;                 // 0x13283EC
HANDLE g_fcBrush;                   // 0x13283F0
FontGlyph g_fcDrawn;                // 0x13283F8 what FontCache_Draw returns
u8 g_fcDrawnBits[2048];             // 0x1328408
HANDLE g_fcOldBrush;                // 0x1328C08
HANDLE g_fcDC;                      // 0x1328C0C
u8 *g_fcPoints;                     // 0x1328C10 the points of the picture, one byte each, lowest row first
FontGlyph g_fcLetter;               // 0x1328C18 what Font_GetLetter returns

// Black, and white as number 1.
inline void FontCache_MakePalette()
{
    LOGPALETTE *pal = (LOGPALETTE *)GlobalAlloc(0, sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
    pal->palVersion = 0x300;
    pal->palNumEntries = 256;
    for (int i = 0; i < 256; i++) {
        pal->palPalEntry[i].peRed = 0;
        pal->palPalEntry[i].peGreen = 0;
        pal->palPalEntry[i].peBlue = 0;
        pal->palPalEntry[i].peFlags = 0;
    }
    pal->palPalEntry[1].peRed = pal->palPalEntry[1].peGreen = pal->palPalEntry[1].peBlue = 0xff;
    g_fcPalette = CreatePalette(pal);
    GlobalFree(pal);
    g_fcOldPalette = SelectPalette(g_fcDC, g_fcPalette, 1);
}

// The picture on which the letters are drawn, 64 x 64 with a byte for each point.
inline void FontCache_MakeBitmap()
{
    BITMAPINFO *bi = (BITMAPINFO *)GlobalAlloc(0, sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD));    // never freed
    for (int i = 0; i < 256; i++) {
        bi->bmiColors[i].rgbBlue = 0;
        bi->bmiColors[i].rgbGreen = 0;
        bi->bmiColors[i].rgbRed = 0;
        bi->bmiColors[i].rgbReserved = 0;
    }
    bi->bmiColors[1].rgbBlue = 0xff;
    bi->bmiColors[1].rgbGreen = 0xff;
    bi->bmiColors[1].rgbRed = 0xff;
    bi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi->bmiHeader.biWidth = 64;
    bi->bmiHeader.biHeight = 64;
    bi->bmiHeader.biPlanes = 1;
    bi->bmiHeader.biBitCount = 8;
    bi->bmiHeader.biCompression = 0;
    bi->bmiHeader.biSizeImage = 0;
    bi->bmiHeader.biXPelsPerMeter = 0;
    bi->bmiHeader.biYPelsPerMeter = 0;
    bi->bmiHeader.biClrUsed = 0;
    bi->bmiHeader.biClrImportant = 0;
    g_fcBitmap = CreateDIBSection(g_fcDC, bi, 0, (void **)&g_fcPoints, 0, 0);
    g_fcOldBitmap = SelectObject(g_fcDC, g_fcBitmap);
}

// The font 14 rows high, or 28 for soft edges, and the measures of a line.
inline void FontCache_MakeFont()
{
    TEXTMETRIC tm;
    if (g_fcFile->smooth) {
        g_fcFont = CreateFontA(28, 0, 0, 0, g_fcFile->weight, 0, 0, 0, g_fcFile->charset, 0, 0, 0, 4, g_fcFile->family);
        g_fcOldFont = SelectObject(g_fcDC, g_fcFont);
        GetTextMetricsA(g_fcDC, &tm);
        g_fcFile->below = (tm.tmHeight + 19) / 20;
        g_fcFile->above = (tm.tmHeight + 9) / 10 - g_fcFile->below;
        g_fcFile->lineHeight = (tm.tmHeight + 1) / 2 + g_fcFile->below + g_fcFile->above;
        g_fcFile->ascent = (tm.tmAscent + 1) / 2 + g_fcFile->above;
    } else {
        g_fcFont = CreateFontA(14, 0, 0, 0, g_fcFile->weight, 0, 0, 0, g_fcFile->charset, 0, 0, 0, 4, g_fcFile->family);
        g_fcOldFont = SelectObject(g_fcDC, g_fcFont);
        GetTextMetricsA(g_fcDC, &tm);
        g_fcFile->below = (tm.tmHeight + 9) / 10;
        g_fcFile->above = (tm.tmHeight + 4) / 5 - g_fcFile->below;
        g_fcFile->lineHeight = tm.tmHeight + g_fcFile->below + g_fcFile->above;
        g_fcFile->ascent = tm.tmAscent + g_fcFile->above;
    }
}

// The black brush that wipes the picture.
inline void FontCache_MakeBrush()
{
    LOGBRUSH lb;
    lb.lbStyle = 0;
    lb.lbColor = 0;
    lb.lbHatch = 0;
    g_fcBrush = CreateBrushIndirect(&lb);
    g_fcOldBrush = SelectObject(g_fcDC, g_fcBrush);
}

// White letters, nothing behind them.
inline void FontCache_SetUp()
{
    SetRect(&g_fcRect, 0, 0, 64, 64);
    SetStretchBltMode(g_fcDC, 4);
    SetBrushOrgEx(g_fcDC, 0, 0, 0);
    SetTextColor(g_fcDC, 0xffffff);
    SetBkColor(g_fcDC, 0);
    SetBkMode(g_fcDC, 1);
}

// jp 5CA060 FontCache_Open: Reads the settings and the letters kept from the last time, and prepares the font and a picture to draw on.
void __fastcall FontCache_Open(const char *dir, int sixteen)
{
    char path[260];
    int ok = 0;
    int weight, charset, smooth;
    {
    char family[64];
    lstrcpyA(path, dir);
    int n = lstrlenA(path);
    if (n && path[n - 1] != '\\' && path[n - 1] != ':') lstrcatA(path, "\\");
    lstrcatA(path, "fcache.ini");
    GetPrivateProfileStringA(g_fcSection, "Family",
        "\202\154\202\162\040\202\157\203\123\203\126\203\142\203\116"                       // "MS Gothic"
        , family, 64, path);
    weight = GetPrivateProfileIntA(g_fcSection, "Weight", 400, path);
    charset = GetPrivateProfileIntA(g_fcSection, "CharSet", 0x80, path);
    smooth = GetPrivateProfileIntA(g_fcSection, "Use16BitFont", 0, path);
    if (!sixteen) smooth = 0;

    lstrcpyA(path, dir);
    n = lstrlenA(path);
    if (n && path[n - 1] != '\\' && path[n - 1] != ':') lstrcatA(path, "\\");
    lstrcatA(path, "fcache.dbc");
    HANDLE f = CreateFileA(path, 0x80000000, 3, 0, 3, 0x80, 0);
    if (f != (HANDLE)-1) {
        DWORD size = GetFileSize(f, 0);
        if (size > sizeof(FontFile)) {
            g_fcFile = (FontFile *)GlobalAlloc(0, size);
            if (g_fcFile) {
                DWORD got;
                if (ReadFile(f, g_fcFile, size, &got, 0) && size == got)
                    ok = 1;
                else {
                    ok = 0;
                    GlobalFree(g_fcFile);
                }
            }
        }
        CloseHandle(f);
    }
    if (ok) {
        if (memcmp(g_fcFile->magic, "OYOYO", 5) || lstrcmpA(g_fcFile->family, family) || g_fcFile->charset != charset
            || g_fcFile->weight != weight || g_fcFile->smooth != smooth) {
            GlobalFree(g_fcFile);
            ok = 0;
        }
    }
    if (!ok) {
        g_fcFile = (FontFile *)GlobalAlloc(0x40, sizeof(FontFile) + NBITS);
        memcpy(g_fcFile->magic, "OYOYO", 5);
        lstrcpyA(g_fcFile->family, family);
        g_fcFile->charset = charset;
        g_fcFile->weight = weight;
        g_fcFile->size = NBITS;
        g_fcFile->used = 0;
        g_fcFile->count = LETTERS;
        g_fcFile->smooth = smooth;
    }
    }

    g_fcDC = CreateCompatibleDC(0);
    FontCache_MakePalette();
    FontCache_MakeBitmap();
    FontCache_MakeFont();
    FontCache_MakeBrush();
    FontCache_SetUp();
}

// jp 5CA5A0 FontCache_Close: Gives the drawing things back and writes the letters drawn so far to fcache.dbc.
void __fastcall FontCache_Close(const char *dir)
{
    SelectObject(g_fcDC, g_fcOldBrush);
    DeleteObject(g_fcBrush);
    SelectObject(g_fcDC, g_fcOldFont);
    DeleteObject(g_fcFont);
    SelectPalette(g_fcDC, g_fcOldPalette, 0);
    DeleteObject(g_fcPalette);
    SelectObject(g_fcDC, g_fcOldBitmap);
    DeleteObject(g_fcBitmap);
    DeleteDC(g_fcDC);

    char path[260];
    strcpy(path, dir);
    int n = strlen(path);
    if (n && path[n - 1] != '\\' && path[n - 1] != ':') strcat(path, "\\");
    strcat(path, "fcache.dbc");
    HANDLE f = CreateFileA(path, 0xc0000000, 1, 0, 2, 0x80, 0);
    if (f != (HANDLE)-1) {
        DWORD put;
        WriteFile(f, g_fcFile, g_fcFile->size + sizeof(FontFile), &put, 0);
        CloseHandle(f);
    }
    GlobalFree(g_fcFile);
}

// The four loops over points were assembly in the original too (loop, lodsw, stosb), put in place by the compiler.
// Has one of two rows of points something in it? n = pairs of points
inline int FontCache_TestRows(const u8 *b, const u8 *a, int n)
{
    int r;
    __asm {
        mov edi, a
        mov ecx, n
        mov eax, 0
        repe scasw
        jne full
        mov edi, b
        mov ecx, n
        repe scasw
        je done
    full:
        inc eax
    done:
        mov r, eax
    }
    return r;
}

// The same for one row of n points.
inline int FontCache_TestRow(const u8 *a, int n)
{
    int r;
    __asm {
        mov edi, a
        mov ecx, n
        mov eax, 0
        repe scasb
        je done
        inc eax
    done:
        mov r, eax
    }
    return r;
}

// Makes n bytes, each from two squares of 2 x 2 points: the number of white points, 0 to 4, in each half.
inline void FontCache_Shrink(u8 *to, const u8 *from, int n)
{
    __asm {
        mov edi, to
        mov esi, from
        mov ecx, n
    next:
        mov bx, [esi + 64]
        lodsw
        and ax, 0x101
        and bx, 0x101
        add ax, bx
        add al, ah
        mov dl, al
        shl dl, 4
        mov bx, [esi + 64]
        lodsw
        and ax, 0x101
        and bx, 0x101
        add ax, bx
        add al, ah
        or al, dl
        stosb
        loop next
    }
}

// Makes n bytes, each from two points: 0 or 4 in each half.
inline void FontCache_Pack(u8 *to, const u8 *from, int n)
{
    __asm {
        mov edi, to
        mov esi, from
        mov ecx, n
    next:
        lodsw
        and al, al
        je second
        mov al, 0x40
    second:
        and ah, ah
        je both
        mov ah, 4
    both:
        or al, ah
        stosb
        loop next
    }
}

// jp 5CA710 FontCache_Draw: Lets Windows draw one letter and packs its points, without the empty rows over and under it.
FontGlyph *__fastcall FontCache_Draw(unsigned c)
{
    int x, w, h, adv;
    {
    char s[3];
    int n;
    if (c > 0xff) {
        s[0] = (char)(c >> 8);
        s[1] = (char)c;
        s[2] = 0;
        n = 2;
    } else {
        s[0] = (char)c;
        s[1] = 0;
        n = 1;
    }
    SIZE size;
    GetTextExtentPoint32A(g_fcDC, s, n, &size);
    ABC abc;
    GetCharABCWidthsA(g_fcDC, c, c, &abc);
    if (g_fcFile->smooth) {
        x = abc.abcA;
        w = (abc.abcB + 1) / 2;
        h = (size.cy + 1) / 2;
        adv = (abc.abcA + abc.abcB + abc.abcC + 1) / 2 + 1;
        FillRect(g_fcDC, &g_fcRect, g_fcBrush);
        TextOutA(g_fcDC, -x, 0, s, n);
        if (w > 32) w = 32;
        if (h > 32) h = 32;
    } else {
        x = abc.abcA;
        w = abc.abcB;
        h = size.cy;
        adv = abc.abcA + abc.abcB + abc.abcC + 1;
        FillRect(g_fcDC, &g_fcRect, g_fcBrush);
        TextOutA(g_fcDC, -x, 0, s, n);
        if (w > 64) w = 64;
        if (h > 64) h = 64;
    }
    }
    int top, rows, pitch;

    if (!w) {
        w = 0;
        rows = 0;
        top = 0;
        x = 0;                      // pitch is not set here
    } else {
        int y, first, last, bytes;
        first = -1;
        if (g_fcFile->smooth) {
            for (y = 0; y < h; y++) {
                if (FontCache_TestRows(g_fcPoints + (62 - y * 2) * 64, g_fcPoints + (63 - y * 2) * 64, w)) {
                    if (first < 0) first = y;
                    last = y;
                }
            }
            if (first >= 0) {
                rows = last - first + 1;
                pitch = (w + 1) / 2;
                bytes = pitch * rows;
            } else {
                pitch = 0;
                w = 0;
                rows = 0;
                first = 0;
                bytes = 0;
            }
            if (bytes) {
                for (y = first; y <= last; y++)
                    FontCache_Shrink(g_fcDrawnBits + (y - first) * pitch, g_fcPoints + (31 - y) * 128, pitch);
            }
            x /= 2;
            top = first;
        } else {
            for (y = 0; y < h; y++) {
                if (FontCache_TestRow(g_fcPoints + (63 - y) * 64, w)) {
                    if (first < 0) first = y;
                    last = y;
                }
            }
            if (first >= 0) {
                rows = last - first + 1;
                pitch = (w + 1) / 2;
                bytes = pitch * rows;
            } else {
                pitch = 0;
                w = 0;
                rows = 0;
                first = 0;
                bytes = 0;
            }
            if (bytes) {
                for (y = first; y <= last; y++)
                    FontCache_Pack(g_fcDrawnBits + (y - first) * pitch, g_fcPoints + (63 - y) * 64, pitch);
            }
            top = first;
        }
    }
    g_fcDrawn.x = x;
    g_fcDrawn.y = top;
    g_fcDrawn.w = w;
    g_fcDrawn.h = rows;
    g_fcDrawn.adv = adv;
    g_fcDrawn.pitch = pitch;
    g_fcDrawn.bits = g_fcDrawnBits;
    return &g_fcDrawn;
}

// jp 5CAB40 Font_GetLetter: Finds a letter; draws it first if it is new, and makes the memory 64 KB larger when it is full.
// The letter drawn first of all gets the place 0, which also means "not drawn": it is drawn a second time.
FontGlyph *__fastcall Font_GetLetter(unsigned c)
{
    unsigned i;
    if (c > 0xff) {
        i = Font_GetKanjiIndex(c);
        if (i) i += 0x100;
    } else
        i = c;
    if (i >= g_fcFile->count) return 0;
    if (!g_fcFile->g[i].off) {
        FontGlyph *d = FontCache_Draw(c);
        int bytes = d->h * d->pitch;
        if (g_fcFile->used + bytes >= g_fcFile->size) {
            unsigned size = g_fcFile->size + 0x10000;
            FontFile *f = (FontFile *)GlobalAlloc(0, size + sizeof(FontFile));
            memcpy(f, g_fcFile, g_fcFile->size + sizeof(FontFile));
            f->size = size;
            GlobalFree(g_fcFile);
            g_fcFile = f;
        }
        g_fcFile->g[i].x = d->x;
        g_fcFile->g[i].y = d->y + g_fcFile->above;
        g_fcFile->g[i].w = d->w;
        g_fcFile->g[i].h = d->h;
        g_fcFile->g[i].adv = d->adv;
        g_fcFile->g[i].pitch = d->pitch;
        if (bytes) {
            g_fcFile->g[i].off = g_fcFile->used;
            memcpy(g_fcFile->bits + g_fcFile->g[i].off, d->bits, bytes);
            g_fcFile->used += bytes;
        } else
            g_fcFile->g[i].off = 1;
    }
    g_fcLetter.x = g_fcFile->g[i].x;
    g_fcLetter.y = g_fcFile->g[i].y;
    g_fcLetter.w = g_fcFile->g[i].w;
    g_fcLetter.h = g_fcFile->g[i].h;
    g_fcLetter.adv = g_fcFile->g[i].adv;
    g_fcLetter.pitch = g_fcFile->g[i].pitch;
    g_fcLetter.bits = g_fcFile->bits + g_fcFile->g[i].off;
    return &g_fcLetter;
}

// jp 5CAD00 Font_GetKanjiIndex: The number of a letter of two bytes in the table of 188 letters for each lead byte; 0 if it is none.
unsigned __fastcall Font_GetKanjiIndex(unsigned c)
{
    unsigned lead = c >> 8, trail = c & 0xff;
    if (((lead >= 0x81 && lead <= 0x9f) || (lead >= 0xe0 && lead <= 0xfc)) && ((trail >= 0x40 && trail <= 0x7e) || (trail >= 0x80 && trail <= 0xfc))) {
        if (trail >= 0x80) trail -= 0x41; else trail -= 0x40;
        if (lead >= 0xe0) lead -= 0xc1; else lead -= 0x81;
        return lead * 188 + trail;
    }
    return 0;
}

// jp 5CAD80 Font_GetCharWidth: How far the next letter stands to the right.
int __fastcall Font_GetCharWidth(unsigned c) { return Font_GetLetter(c)->adv; }

// jp 5CAD90 Font_GetLineHeight: The height of a line of text.
int __fastcall Font_GetLineHeight(unsigned) { return g_fcFile->lineHeight; }

// jp 5CADA0 Font_GetAscent: How far the line on which the letters stand lies under the top of the text.
int __fastcall Font_GetAscent(unsigned) { return g_fcFile->ascent; }

// jp 5CADB0 Font_IsSmooth: Are the letters drawn with soft edges? Unused.
int Font_IsSmooth() { return g_fcFile->smooth; }

// jp 5CADC0 Font_GetTextWidth: The width of a text in one line.
int __fastcall Font_GetTextWidth(const char *s)
{
    int w = 0;
    unsigned c;
    while ((c = (u8)*s++) != 0) {
        if (Font_IsTwoBytes(c)) c = c << 8 | (u8)*s++;
        w += Font_GetCharWidth(c);
    }
    return w;
}

// jp 5CAE10 Font_GetBrightness: The brightness, 0 to 4, of one point of a letter. Unused.
int __fastcall Font_GetBrightness(unsigned c, int x, int y)
{
    FontGlyph *g = Font_GetLetter(c);
    if (x >= 0 && x < g->w && y >= 0 && y < g->h) {
        u8 b = g->bits[y * g->pitch + x / 2];
        if (x % 2) b = b % 16;
        else b >>= 4;
        return b;
    }
    return 0;
}

// jp 5CAEA0 Font_IsTwoBytes: Is this a lead byte of Shift-JIS, or already a letter of two bytes?
int __fastcall Font_IsTwoBytes(unsigned c)
{
    if (c > 0xff) return 1;
    if ((c >= 0x81 && c <= 0x9f) || (c >= 0xe0 && c <= 0xfc)) return 1;
    return 0;
}

// closing quotation marks and brackets, comma, full stop, small kana, marks of repetition and length, question and exclamation mark, percent ...
const u8 *g_fcNotFirst = (const u8 *)
    "\201\221\201\213\201\146\201\150\201\361\201\214\201\215\201\216"
    "\201\101\201\102\201\130\201\162\201\164\201\166\201\170\201\172"
    "\201\154\202\237\202\241\202\243\202\245\202\247\202\301\202\341"
    "\202\343\202\345\202\354\201\112\201\113\201\124\201\125\203\100"
    "\203\102\203\104\203\106\203\110\203\142\203\203\203\205\203\207"
    "\203\216\203\225\203\226\201\105\201\133\201\122\201\123\201\111"
    "\201\223\201\152\201\103\201\104\201\106\201\107\201\110\201\156"
    "\201\160";

// jp 5CAEE0 Font_CannotBeginLine: May this letter not stand at the beginning of a line?
int __fastcall Font_CannotBeginLine(unsigned c)
{
    if (c >= 0x100) {
        const u8 *p = g_fcNotFirst;
        u8 lead = (u8)(c >> 8);
        while (*p) {
            if (p[0] == lead && p[1] == (u8)c) return 1;
            p += 2;
        }
    }
    return 0;
}

// opening quotation marks and brackets, signs of currency
const u8 *g_fcNotLast = (const u8 *)
    "\201\222\201\145\201\147\201\161\201\163\201\165\201\167\201\171"
    "\201\153\201\220\201\151\201\155\201\157\201\222\201\217";

// jp 5CAF20 Font_CannotEndLine: May this letter not stand at the end of a line?
int __fastcall Font_CannotEndLine(unsigned c)
{
    if (c >= 0x100) {
        const u8 *p = g_fcNotLast;
        u8 lead = (u8)(c >> 8);
        while (*p) {
            if (p[0] == lead && p[1] == (u8)c) return 1;
            p += 2;
        }
    }
    return 0;
}
#endif
