#include "conversation/ConversationProcess_61DE40.h"
#include "conversation/ConversationProcess_61E080.h"

static __inline Txt_DG *npckey(Npc_DG *npc, const char *key, int a, int b)
{
    char buf[0x24];
    sprintf(buf, g_Fmt_DG, npc->name);
    Txt_DG *o = Text_LookUp(buf, key);
    if (o) {
        if (npc->GetNumber() == 0xd7 || npc->GetNumber() == 0xee) {
            o->m10.set(npc->GetObject_4F1D90());
            return o;
        }
        o->m10.set(npc->GetObject_4F1D90());
        Npc_DG *rec = &g_Npc_DG[npc->GetNumber()];
        if (a != -1 && o->n74 < 8) {
            o->a14[o->n74] = a;
            o->a34[o->n74] = rec;
            o->a54[o->n74] = b;
            o->n74++;
        }
        return o;
    }
    return 0;
}
// 61DE40 ConversationProcess::GetNpcText: Looks up a line of an NPC (its name is the prefix), sets speaker and gesture and returns the text line; a template is replaced by the real NPC.
Txt_DG *DupreGhostConversationProcess::GetNpcText(Npc_DG *npc, const char *key, int a, int b)
{
    if (npc->m48 & 0x800) {
        unsigned id = npc->GetNumber();
        Npc2_DG * volatile *p = &m248[0];
        int i = 0;
        while (*p) {
            if (i >= 0x10) return 0;
                ObjA_DG *o = (*p)->GetObject_4F1D90();
                if (g_Recs16_DG[o->w].w4 == id) {
                    npc = o->GetNpcRecord_4BF6A0();
                    return npckey(npc, key, a, b);
                }
            p++; i++;
        }
        return 0;
    }
    return npckey(npc, key, a, b);
}

#ifdef U9_JP
struct TextLine_618050;
TextLine_618050 *__fastcall Text_GetNpcTextByNumber(Npc_DG *, int, int, int);
struct NumberedText_6203E0 : public Base_DG {
    TextLine_618050 *GetNpcTextByNumber(Npc_DG *, int, int, int);
};
// jp 6203E0 ConversationProcess::GetNpcTextByNumber: Same as GetNpcText, but the line is named by its number in text.flx.
TextLine_618050 *NumberedText_6203E0::GetNpcTextByNumber(Npc_DG *npc, int id, int a, int b)
{
    if (npc->m48 & 0x800) {
        unsigned number = npc->GetNumber();
        Npc2_DG * volatile *p = &m248[0];
        int i = 0;
        while (*p && i < 0x10) {
            ObjA_DG *o = (*p)->GetObject_4F1D90();
            if (g_Recs16_DG[o->w].w4 == number)
                return Text_GetNpcTextByNumber(o->GetNpcRecord_4BF6A0(), id, a, b);
            p++; i++;
        }
        return 0;
    }
    return Text_GetNpcTextByNumber(npc, id, a, b);
}
#endif

/* twin of 0061E0A0 (auto_twin.py) */
// 61E080 ConversationProcess::GetOneHandedLevel: Returns the OneHandedLevel skill of the Avatar, 0 to 3.
int K61E080::GetOneHandedLevel()
{
    return At_(g_Npc_61E0A0->m130, -8);
}

#ifdef U9_JP
// In the Japanese program a conversation can name a line by its number in text.flx instead of by its English text.
typedef unsigned short wchar_t;
char __fastcall Text_GetLineLength(int, int *);
char __fastcall Text_ReadLine(int, wchar_t *);

struct TextLine_618050 {
    TextLine_618050(const char *key, const wchar_t *text, int id);
    char _0[0x10];
    Slot_DG m10;
    int a14[8];
    Npc_DG *a34[8];
    int a54[8];
    int n74;
    char _78[0xa4 - 0x78];
};

// the speaker and the gesture of a text line (as in Conversation.cpp)
static __inline TextLine_618050 *fill(Npc_DG *npc, TextLine_618050 *o, int a, int b) {
    if (npc->GetNumber() == 0xd7 || npc->GetNumber() == 0xee) {
        o->m10.set(npc->GetObject_4F1D90());
        return o;
    }
    o->m10.set(npc->GetObject_4F1D90());
    Npc_DG *rec = &g_Npc_DG[npc->GetNumber()];
    if (a != -1 && o->n74 < 8) {
        o->a14[o->n74] = a;
        o->a34[o->n74] = rec;
        o->a54[o->n74] = b;
        o->n74++;
    }
    return o;
}
// jp 618050 Text_GetNpcTextByNumber: Reads line id of text.flx, makes a text line without an English key, sets speaker and gesture; returns the text line.
// (VC5 treats the first function of a file differently: there it writes the exit of the function three times.)
TextLine_618050 *__fastcall Text_GetNpcTextByNumber(Npc_DG *npc, int id, int a, int b)
{
    int len;
    wchar_t *text;
    if (Text_GetLineLength(id, &len) != 1) len = -1;
    if (len != -1) {
        text = new wchar_t[len];
        if (Text_ReadLine(id, text) != 1) {
            delete text;
            text = 0;
        }
    } else text = 0;
    TextLine_618050 *o = new TextLine_618050(" ", text, id);
    delete text;
    if (o) return fill(npc, o, a, b);
    return 0;
}
#endif
