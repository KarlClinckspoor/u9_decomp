// vc5flags: /Od /Ox /Gy
/* Pk_D4e: fun_00654d80 (D4e_sonnet) */
/* D4e: the clock says the time in words, unused: 654D80 */
#include "usecode/Usecode_6544D0.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
#ifdef U9_JP
// 654D80 Usecode_UseClock: Use handler of the clock: the Japanese version says hour and minute with the part of the day.
void Use_D4e::Usecode_UseClock()
{
    unsigned h = g_Clock_D4e->t / 540000;
    unsigned m = g_Clock_D4e->t / 9000 % 60;
    switch (h) {            // Shift-JIS as numbers: "(part of the day), %d hours %d minutes"
    case 0: case 1: case 2: case 3: case 4: sprintf(m1c, "\226\351\222\206\202\314%d\216\236%d\225\252\202\305\202\267", h, m); break;   // midnight hours
    case 5: case 6: sprintf(m1c, "\226\276\202\257\225\373\202\314%d\216\236%d\225\252\202\305\202\267", h, m); break;   // dawn
    case 7: case 8: case 9: sprintf(m1c, "\222\251\202\314%d\216\236%d\225\252\202\305\202\267", h, m); break;   // morning
    case 10: case 11: case 12: sprintf(m1c, "\222\213\202\314%d\216\236%d\225\252\202\305\202\267", h, m); break;   // midday
    case 13: sprintf(m1c, "\222\213\202\314%d\216\236%d\225\252\202\305\202\267", h - 12, m); break;   // midday
    case 14: case 15: case 16: sprintf(m1c, "\214\337\214\343\202\314%d\216\236%d\225\252\202\305\202\267", h - 12, m); break;   // afternoon
    case 17: case 18: sprintf(m1c, "\227[\225\373\202\314%d\216\236%d\225\252\202\305\202\267", h - 12, m); break;   // early evening
    case 19: case 20: case 21: case 22: sprintf(m1c, "\226\351\202\314%d\216\236%d\225\252\202\305\202\267", h - 12, m); break;   // night
    case 23: sprintf(m1c, "\226\351\222\206\202\314%d\216\236%d\225\252\202\305\202\267", h - 12, m); break;   // midnight hours
    }
    Subtitle_ShowReplacing(g_Recs_D4e[s0.v].id, "clock", m1c, 2, 1);
}
#else
// 654D80 Usecode_UseClock: Use handler of the clock: shows the time in words, or as numbers in other languages than English.
void Use_D4e::Usecode_UseClock()
{
    unsigned h = g_Clock_D4e->t / 540000;
    unsigned m = g_Clock_D4e->t / 9000 % 60;
    if (g_lang_D4e) {
        sprintf(m1c, "%d:%d", h, m);
        Subtitle_ShowReplacing(g_Recs_D4e[s0.v].id, "clock", m1c, 2, 1);
        return;
    }
    if (m > 30) {
        h++;
        if (h > 23) h -= 24;
    }
    char hour[32] = {0};
    char part[32] = {0};
    switch (h) {
    case 0: strcpy(hour, "midnight"); break;
    case 1: case 13: strcpy(hour, "one"); break;
    case 2: case 14: strcpy(hour, "two"); break;
    case 3: case 15: strcpy(hour, "three"); break;
    case 4: case 16: strcpy(hour, "four"); break;
    case 5: case 17: strcpy(hour, "five"); break;
    case 6: case 18: strcpy(hour, "six"); break;
    case 7: case 19: strcpy(hour, "seven"); break;
    case 8: case 20: strcpy(hour, "eight"); break;
    case 9: case 21: strcpy(hour, "nine"); break;
    case 10: case 22: strcpy(hour, "ten"); break;
    case 11: case 23: strcpy(hour, "eleven"); break;
    case 12: strcpy(hour, "noon"); break;
    }
    if (h > 0 && h < 12) strcat(hour, " in the morning");
    if (h > 12 && h < 17) strcat(hour, " in the afternoon");
    if (h > 16 && h <= 23) strcat(hour, " in the evening");
    switch (m) {
    case 15: strcpy(part, "a quarter past"); break;
    case 30: strcpy(part, "half past"); break;
    case 45: strcpy(part, "a quarter till"); break;
    }
    if (m == 0) {
        sprintf(m1c, "It is %s.", hour);
        Subtitle_ShowReplacing(g_Recs_D4e[s0.v].id, "clock", m1c, 2, 1);
    } else if (part[0]) {
        sprintf(m1c, "It is %s %s.", part, hour);
        Subtitle_ShowReplacing(g_Recs_D4e[s0.v].id, "clock", m1c, 2, 1);
    } else {
        char rel[8];
        char *plural = "**";
        if (m > 30) {
            m = 60 - m;
            strcpy(rel, "till");
        } else {
            strcpy(rel, "past");
        }
        strcpy(plural, m == 1 ? " " : "s ");
        sprintf(m1c, "It is %d minute%s%s %s.", m, plural, rel, hour);
        Subtitle_ShowReplacing(g_Recs_D4e[s0.v].id, "clock", m1c, 2, 1);
    }
}
#endif
