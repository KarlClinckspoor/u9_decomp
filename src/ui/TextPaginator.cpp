// vc5flags: /Oa
#ifdef U9_JP   // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39;
#endif
#include "ui/TextPaginator_5C62C0.h"
#include "ui/TextPaginator_5C7620.h"

/* Area_5C62C0: fun_005c68e0 (A12i_sonnet) */
// 5C68E0 TextPaginator::AddTextRun: Adds characters to the line: lengthens the last text step or starts a new one.
void Lx_5C62C0::AddTextRun(unsigned char b, int d) {
    if (ev[idx] == 0xe) {
        unsigned char *p = GetStepData();
        if (*p + b < 0x100) {
            *p += b;
            col += b;
            x += d;
            return;
        }
    }
    unsigned char *p = AddStep(0xe);
    *p = b;
    col += b;
    x += d;
}

/* Pk_O1f: fun_005c7620, fun_005c7720, fun_005c7750 (O1f_sonnet) */
// 5C7620 TextPaginator::Paginate: Lays a text out over the areas of all pages and records every step.
void TextLay_5C7620::Paginate(Font_5C7620 *font, const char *text, int width, int)
{
    m18 = text;
    m14 = width;
    m10 = font;
    m24 = 0;
    m28 = 0;
    m1c = 0;
    m20 = 0;
    m2c = 0;
#if U9_VER >= 118   // 1.07 made new buffers for every text and lost the old ones
    if (!m38) {
        m38 = new char[0x10000];
        m44 = 0x10000;
    }
    if (!m34) {
        m34 = new char[0x1000];
        m40 = 0x1000;
        *m34 = 0;
    }
    if (!m3c) {
        m3c = new char[0x8000];
        m48 = 0x8000;
    }
#else
    m38 = new char[0x10000];
    m44 = 0x10000;
    m34 = new char[0x1000];
    m40 = 0x1000;
    *m34 = 0;
    m3c = new char[0x8000];
    m48 = 0x8000;
#endif
    m30 = 0;
    m4c = 0;
    font->GetColumnOrigin(&m4, &m8, 0, 0);
    do {
        LayoutLine();
        int k = TextPaginator_FindOrphan();
        if (k > 0) {
            UndoToIndex(k);
            AddStep(0x12);
            AddStep(1);
        }
        k = TextPaginator_FindWidow();
        if (k > 0) {
            UndoToIndex(k);
            AddStep(0x13);
            AddStep(1);
        }
    } while (m34[m2c]);
}

// 5C7720 TextPaginator::TextPaginator: Constructor: no text and no buffers.
TextLay_5C7620::TextLay_5C7620()
{
    m10 = 0;
    m18 = 0;
    m34 = m38 = m3c = 0;
    m40 = m44 = m48 = 0;
}

// 5C7750 TextPaginator::~TextPaginator: Destructor: frees the three buffers.
TextLay_5C7620::~TextLay_5C7620()
{
    if (m34) {
        delete m34;
        m34 = 0;
    }
    if (m38) {
        delete m38;
        m38 = 0;
    }
    if (m3c) {
        delete m3c;
        m3c = 0;
    }
}
