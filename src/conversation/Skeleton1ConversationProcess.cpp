#include "conversation/Skeleton1ConversationProcess_6E6180.h"
#include "conversation/Skeleton1ConversationProcess_6E61E0.h"

/* twin of 006F22F0 (auto_twin.py) */
// 6E6180 Skeleton1ConversationProcess::InitParticipants: Fills the list of speaking NPCs (Skeleton, Skeleton) and sets the first state: 1, or the number of the trigger that started it.
void K6E6180::Init_6F22F0()
{
    m214 = 1;
    int t = g_trig_S7;
    if (t)
        m214 = t;
    m248 = (int)g_Npc_S7 + 0x14368;
    m24c = (int)g_Npc_S7 + 0x144a4;
    m250 = 0;
    ResolveGenericSpeaker();
    m218 = m214;
}

#define SAY(S, O, A) QueueLine(GetNpcText((Npc_S1CP *)((char *)g_Npc_S1CP + O), S, -1, 0), A, 0, 0, 1, g_flag_S1CP)
// the Japanese program names these four lines by their numbers in text.flx
#define SAY_NUMBER(N, O) QueueLine(((NumberedText_6203E0 *)this)->GetNpcTextByNumber((Npc_S1CP *)((char *)g_Npc_S1CP + O), N, -1, 0), -1, 0, 0, 1, g_flag_S1CP)
// 6E61E0 Skeleton1ConversationProcess::Run: Slot 004: conversation of Skeleton1 as a state machine with 2 states; may fight.
void Skeleton1ConversationProcess::Run_6E61E0()
{
    if (WaitForParticipants()) return;
    if (FinishStep()) return;
    switch (m218) {
    case 100: {
        unsigned char bit = 0x20;
        if (!(*((unsigned char *)g_Npc_S1CP + 0x143b0) & bit) && !(*((unsigned char *)g_Npc_S1CP + 0x144ec) & bit)) {
#ifdef U9_JP
            SAY_NUMBER(0x839, 0x14368);
            SAY_NUMBER(0x83a, 0x144a4);
            SAY_NUMBER(0x83b, 0x14368);
            SAY_NUMBER(0x83c, 0x144a4);
#else
            SAY(s_a_S1CP, 0x14368, -1);
            SAY(s_b_S1CP, 0x144a4, -1);
            SAY(s_c_S1CP, 0x14368, 0x46);
            SAY(s_d_S1CP, 0x144a4, -1);
#endif
            m218 = 4;
            StartStep();
            return;
        }
        m218 = 4;
        break;
    }
    case 4:
        SetFight((Npc_S1CP *)((char *)g_Npc_S1CP + 0x14368), g_Npc_S1CP);
        SetFight((Npc_S1CP *)((char *)g_Npc_S1CP + 0x144a4), g_Npc_S1CP);
        m218 = 0;
        break;
    default:
        m218 = 0;
        break;
    }
    StartStep();
}
