#include "ui/TextLine_615A10.h"
#include "ui/TextLine_615CA0.h"
#include "ui/BookDeleteButton.h"
#ifdef U9_JP
#define CP_TL 1
#else
#define CP_TL 0
#endif

// expanded in the constructor (the out-of-line copy is 615DB0)
inline void TextLine::SetDisplayText()
{
    if (hT(this)) {
#ifdef U9_JP
        // code page 1 (the OEM one): a letter may take two bytes, so the length is asked for
        int n = g_WCTMB_TL(1, 0, m_p8, -1, 0, 0, 0, 0);
#else
        int n = wcsl_TL(m_p8);
#endif
        char *buf = new char[n + 1];
        const wchar_t *w = m_p8;
        if (!g_WCTMB_TL(CP_TL, 0, w, -1, buf, n + 1, 0, 0))
            g_GLE_TL();
        buf[n] = 0;
        delete m_p0;
        m_p0 = new char[strlen(buf) + 1];
        strcpy(m_p0, buf);
        delete buf;
    }
}

// 615A10 TextLine::TextLine: Constructor: keeps the English key twice, the translated wide text (if any) with its multibyte copy, and the text id.
TextLine::TextLine(const char *key, const wchar_t *text, int id)
{
    m_74 = 0;
    if (key) {
        int n = strlen(key) + 1;
        m_p0 = new char[n];
        strcpy(m_p0, key);
        m_p4 = new char[n];
        strcpy(m_p4, key);
    }
    if (text) {
        int n = wcsl_TL(text) + 1;
        m_p8 = new wchar_t[n];
        wcsc_TL(m_p8, text);
        SetDisplayText();
    } else
        m_p8 = 0;
    m_c = id;
}

// 615CA0 TextLine::AddGesture: Adds a gesture (speaker, code, repeat count) to the line; at most 8, code -1 is ignored.
void Tab_D4a::AddGesture(int a, int b, int c)
{
    if (b != -1 && m74 < 8) {
        m14[m74] = b;
        m34[m74] = a;
        m54[m74] = c;
        m74++;
    }
}
// 615CF0 TextLine::GetWideText: Returns the translated wide text or null.
const wch_D4a *Txt_D4a::GetWideText() { return m8; }
// 615D10 TextLine::GetKey: Returns the English key of the line; unused.
int Txt_D4a::GetKey() { return m4; }
// 615D20 TextLine::GetWideLength: Returns the length of the translated wide text; unused.
int Txt_D4a::GetWideLength() { return wcslen_D4a(m8); }
// 615D30 TextLine::GetTextLength: Returns the length of the displayed text; unused.
int Txt_D4a::GetTextLength() { return strlen(m0); }

// 615D00 TextLine::GetText: Returns the text that is displayed.
char *Obj615c00::GetText() { return p0; }
