#pragma once
/* The five functions of the Japanese font (src/ui/FontCache.cpp) that the text layout needs; ui/FontCache.h has all of them.
   Own small header: the number of declarations decides the operand order in the files of the layout. */
struct FontGlyph;
FontGlyph *__fastcall Font_GetLetter(unsigned c);   // jp 5CAB40
int __fastcall Font_GetCharWidth(unsigned c);       // jp 5CAD80
int __fastcall Font_GetLineHeight(unsigned);        // jp 5CAD90
int __fastcall Font_GetAscent(unsigned);            // jp 5CADA0
int __fastcall Font_IsTwoBytes(unsigned c);         // jp 5CAEA0
