// Letters drawn with a Windows font and kept in fcache.dbc; only the Japanese version has them (src/ui/FontCache.cpp).
// A letter is a number: one byte, or the two bytes of Shift-JIS as lead * 256 + trail.
#pragma once
struct FontGlyph {                  // one letter in memory
    char x;                         // +0 empty columns on the left
    char y;                         // +1 first row that has points
    char w;                         // +2 columns
    char h;                         // +3 rows
    char adv;                       // +4 how far the next letter stands to the right
    char pitch;                     // +5 bytes in a row: two points in a byte, brightness 0 to 4, the left one in the high bits
    char _6[2];
    unsigned char *bits;            // +8
};
void __fastcall FontCache_Open(const char *dir, int sixteen);   // jp 5CA060
void __fastcall FontCache_Close(const char *dir);               // jp 5CA5A0
FontGlyph *__fastcall FontCache_Draw(unsigned c);               // jp 5CA710
FontGlyph *__fastcall Font_GetLetter(unsigned c);               // jp 5CAB40
unsigned __fastcall Font_GetKanjiIndex(unsigned c);             // jp 5CAD00
int __fastcall Font_GetCharWidth(unsigned c);                   // jp 5CAD80
int __fastcall Font_GetLineHeight(unsigned);                                       // jp 5CAD90
int __fastcall Font_GetAscent(unsigned);                                           // jp 5CADA0
int Font_IsSmooth();                                            // jp 5CADB0
int __fastcall Font_GetTextWidth(const char *);                 // jp 5CADC0
int __fastcall Font_GetBrightness(unsigned c, int x, int y);    // jp 5CAE10
int __fastcall Font_IsTwoBytes(unsigned c);                     // jp 5CAEA0: a lead byte, or a letter of two bytes
int __fastcall Font_CannotBeginLine(unsigned c);                // jp 5CAEE0
int __fastcall Font_CannotEndLine(unsigned c);                  // jp 5CAF20
