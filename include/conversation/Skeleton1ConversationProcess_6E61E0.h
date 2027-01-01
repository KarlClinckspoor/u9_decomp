struct Npc_S1CP { char _p[0x14500]; };
#ifdef U9_JP
struct NumberedText_6203E0 {
    int GetNpcTextByNumber(Npc_S1CP *, int, int, int);
};
#endif
struct Base_S1CP {
    int WaitForParticipants();
    int FinishStep();
    void StartStep();
    void QueueLine(int, int, int, int, int, char);
    int GetNpcText(Npc_S1CP *, const char *, int, int);
    void SetFight(Npc_S1CP *, Npc_S1CP *);
    char _00[0x218];
    int m218;
};
extern char s_a_S1CP[];
extern char s_b_S1CP[];
extern char s_c_S1CP[];
extern char s_d_S1CP[];
extern Npc_S1CP *g_Npc_S1CP;
extern char g_flag_S1CP;
class Skeleton1ConversationProcess : public Base_S1CP {
public:
    void Run_6E61E0();
};
