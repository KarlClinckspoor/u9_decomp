#include "ui/TextLine_615DB0.h"
// 615DB0 TextLine::SetDisplayText: Converts the translated wide text to the code page of the system and makes it the displayed text.
void TextLine::SetDisplayText()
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
#ifdef U9_JP
        int r = g_WCTMB_TL(1, 0, w, -1, buf, n + 1, 0, 0);
        if (r == 0)
            g_GLE_TL();
#else
        if (!g_WCTMB_TL(0, 0, w, -1, buf, n + 1, 0, 0))
            g_GLE_TL();
#endif
        buf[n] = 0;
        delete m_p0;
        m_p0 = new char[strlen(buf) + 1];
        strcpy(m_p0, buf);
        delete buf;
    }
}
