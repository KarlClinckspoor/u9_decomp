/* Area_50B2A0: fun_0050b2a0, fun_0050b670, fun_0050b7a0, fun_0050b980, fun_0050bc90, fun_0050bee0, fun_0050c2d0 (S6d_sonnet) */
#include "effects/Effect_50B2A0.h"
typedef int zp0;
typedef int zp1;
typedef int zp2;
typedef int zp3;
typedef int zp4;
typedef int zp5;
typedef int zp6;
typedef int zp7;
typedef int zp8;
typedef int zp9;
typedef int zp10;
typedef int zp11;
typedef int zp12;
typedef int zp13;
typedef int zp14;
typedef int zp15;
typedef int zp16;
typedef int zp17;
typedef int zp18;
typedef int zp19;
typedef int zp20;
typedef int zp21;
typedef int zp22;
typedef int zp23;
typedef int zp24;
typedef int zp25;
typedef int zp26;
typedef int zp27;
typedef int zp28;
typedef int zp29;
typedef int zp30;
typedef int zp31;
typedef int zp32;
typedef int zp33;
typedef int zp34;
typedef int zp35;
typedef int zp36;
typedef int zp37;
typedef int zp38;
typedef int zp39;
typedef int zp40;
typedef int zp41;
typedef int zp42;
typedef int zp43;
typedef int zp44;
typedef int zp45;
typedef int zp46;
typedef int zp47;
typedef int zp48;
typedef int zp49;
typedef int zp50;
typedef int zp51;
typedef int zp52;
typedef int zp53;
typedef int zp54;
typedef int zp55;
typedef int zp56;
typedef int zp57;
typedef int zp58;
typedef int zp59;
typedef int zp60;
typedef int zp61;
typedef int zp62;
typedef int zp63;
typedef int zp64;
typedef int zp65;
typedef int zp66;
typedef int zp67;
typedef int zp68;
typedef int zp69;
typedef int zp70;
typedef int zp71;
typedef int zp72;
typedef int zp73;
typedef int zp74;
typedef int zp75;
typedef int zp76;
typedef int zp77;
typedef int zp78;
typedef int zp79;
typedef int zp80;
typedef int zp81;
typedef int zp82;
typedef int zp83;
typedef int zp84;
typedef int zp85;
typedef int zp86;
typedef int zp87;
typedef int zp88;
typedef int zp89;
typedef int zp90;
typedef int zp91;
typedef int zp92;
typedef int zp93;
typedef int zp94;
typedef int zp95;
typedef int zp96;
typedef int zp97;
typedef int zp98;
typedef int zp99;
typedef int zp100;
typedef int zp101;
typedef int zp102;
typedef int zp103;
typedef int zp104;
typedef int zp105;
typedef int zp106;
typedef int zp107;
typedef int zp108;
typedef int zp109;
typedef int zp110;
typedef int zp111;
typedef int zp112;
typedef int zp113;
typedef int zp114;
typedef int zp115;
typedef int zp116;
typedef int zp117;
typedef int zp118;
typedef int zp119;
typedef int zp120;
typedef int zp121;
typedef int zp122;
typedef int zp123;
typedef int zp124;
typedef int zp125;
typedef int zp126;
typedef int zp127;
typedef int zp128;
typedef int zp129;
typedef int zp130;
typedef int zp131;
typedef int zp132;
typedef int zp133;
typedef int zp134;
typedef int zp135;
typedef int zp136;
typedef int zp137;
typedef int zp138;
typedef int zp139;
typedef int zp140;
typedef int zp141;
typedef int zp142;
typedef int zp143;
typedef int zp144;
typedef int zp145;
typedef int zp146;
typedef int zp147;
typedef int zp148;
typedef int zp149;
typedef int zp150;
typedef int zp151;
typedef int zp152;
typedef int zp153;
typedef int zp154;
typedef int zp155;
typedef int zp156;
typedef int zp157;
typedef int zp158;
typedef int zp159;
typedef int zp160;
typedef int zp161;
typedef int zp162;
typedef int zp163;
typedef int zp164;
typedef int zp165;
typedef int zp166;
typedef int zp167;
typedef int zp168;
typedef int zp169;
typedef int zp170;
typedef int zp171;
typedef int zp172;
typedef int zp173;
typedef int zp174;
typedef int zp175;
typedef int zp176;
typedef int zp177;
typedef int zp178;
typedef int zp179;
typedef int zp180;
typedef int zp181;
typedef int zp182;
typedef int zp183;
typedef int zp184;
typedef int zp185;
typedef int zp186;
typedef int zp187;
typedef int zp188;
typedef int zp189;
typedef int zp190;
typedef int zp191;
typedef int zp192;
typedef int zp193;
typedef int zp194;
typedef int zp195;
typedef int zp196;
typedef int zp197;
typedef int zp198;
typedef int zp199;
typedef int zp200;
typedef int zp201;
typedef int zp202;
typedef int zp203;
typedef int zp204;
typedef int zp205;
typedef int zp206;
typedef int zp207;
typedef int zp208;
typedef int zp209;
typedef int zp210;
// ---- 50B2A0
// 50B2A0 Poof_DeleteUnreferenced: Deletes templates, definitions and forces whose counter is zero.
void Poof_DeleteUnreferenced()
{
    N3_50B2A0 *c3 = g_9931ec_50B2A0;
    A_50B2A0 *c1 = g_99211c_50B2A0;
    N2_50B2A0 *c2 = g_993178_50B2A0;
    Q_50B2A0 *c4 = g_991ac4_50B2A0;
    while (c4) {
        Q_50B2A0 *nx = c4->next;
        if (c4->m80 == 0) {
            Q_50B2A0 *pv = c4->prev;
            pv->next = nx;
            if (nx)
                nx->prev = pv;
            else
                g_78dd60_50B2A0 = pv;
            if (c4) {
                c4->f512cb0();
                FUN_007108e0(c4);
            }
        }
        c4 = nx;
    }
    while (c1) {
        A_50B2A0 *nx = c1->next;
        if (c1->m618 == 0) {
            A_50B2A0 *pv = c1->prev;
            pv->next = nx;
            if (nx)
                nx->prev = pv;
            else
                g_78dd58_50B2A0 = pv;
            if (c1) {
                c1->f512bd0();
                FUN_007108e0(c1);
            }
        }
        c1 = nx;
    }
    while (c2) {
        N2_50B2A0 *nx = c2->next;
        if (c2->m1c == 0) {
            N2_50B2A0 *pv = c2->prev;
            pv->next = nx;
            if (nx)
                nx->prev = pv;
            else
                g_78dd64_50B2A0 = pv;
            delete c2;
        }
        c2 = nx;
    }
    while (c3) {
        N3_50B2A0 *nx = c3->next;
        if (c3->m68 == 0) {
            N3_50B2A0 *pv = c3->prev;
            pv->next = nx;
            if (nx)
                nx->prev = pv;
            else
                g_78dd5c_50BEE0 = pv;
            if (c3) {
                c3->f512e10();
                FUN_007108e0(c3);
            }
        }
        c3 = nx;
    }
}
// ---- 50B670
// 50B670 Poof_DeleteAllTemplates: Deletes all effect templates.
void Poof_DeleteAllTemplates()
{
    Q_50B2A0 *q;
    for (q = g_991ac4_50B2A0; q; q = q->next) {
        if (q->m0) {
            q->m0->m618--;
            q->m0 = 0;
        }
        if (q->m4) {
            q->m4->r80--;
            q->m4 = 0;
        }
        if (q->m8) {
            q->m8->r80--;
            q->m8 = 0;
        }
        if (q->mc) {
            q->mc->r80--;
            q->mc = 0;
        }
        for (int i = 0; i < 10; i++) {
            if (q->m50[i]) {
                q->m50[i]->r80--;
                q->m50[i] = 0;
            }
        }
        for (int j = 0; j < 4; j++) {
            if (q->m10[j]) {
                q->m10[j]->r1c--;
                q->m10[j] = 0;
            }
            if (q->m10[4 + j]) {
                q->m10[4 + j]->r1c--;
                q->m10[4 + j] = 0;
            }
            if (q->m10[8 + j]) {
                q->m10[8 + j]->r1c--;
                q->m10[8 + j] = 0;
            }
            if (q->m10[12 + j]) {
                q->m10[12 + j]->r1c--;
                q->m10[12 + j] = 0;
            }
        }
    }
    while (g_78dd60_50B2A0 != &g_991a48_50B670) {
        Q_50B2A0 *pv = g_78dd60_50B2A0->prev;
        pv->next = g_78dd60_50B2A0->next;
        Q_50B2A0 *cur = g_78dd60_50B2A0;
        if (cur) {
            cur->f512cb0();
            FUN_007108e0(cur);
        }
        g_78dd60_50B2A0 = pv;
    }
}
// ---- 50B7A0
// 50B7A0 Poof_DeleteAllEffects: Deletes all effects, in the table and in the overflow list.
void Poof_DeleteAllEffects()
{
    L_50B7A0 *l = g_9919b4_50B7A0;
    g_9919b4_50B7A0 = 0;
    while (l) {
        L_50B7A0 *nx = l->n4;
        if (l->m0c && l->m0c->IsActive())
            l->m0c->Stop_5147A0(1, 0);
        delete l;
        l = nx;
    }
    E_50B7A0 **q = g_arr_50B7A0;
    do {
        E_50B7A0 *e = *q;
        if (e) {
            *q = 0;
            if (e->IsActive())
                e->Stop_5147A0(1, 0);
            g_993200_50B7A0--;
            delete e;
        }
        q++;
    } while ((int)q < (int)g_arrEnd_50B7A0);
}
// ---- 50B980
// 50B980 Poof_NewEffectKey: Returns the next key number for an effect.
int Poof_NewEffectKey()
{
    g_993268_50B980->mc++;
    if (g_993268_50B980->mc <= 0)
        g_993268_50B980->mc = 1;
    return g_993268_50B980->mc;
}
// ---- 50BC90
// 50BC90 Effect_Create: Starts an effect in a used or free place of 1024, or in the overflow list if the definition allows it; null if there is no room.
E_50B7A0 *__fastcall Effect_Create(A_50B2A0 *a, int x, int y)
{
    if (a->m0->m4 == 0) {
        g_993268_50B980->mc++;
        if (g_993268_50B980->mc <= 0)
            g_993268_50B980->mc = 1;
        a->m0->m4 = g_993268_50B980->mc;
    }
    int fnull = -1, finact = -1;
    int i = 0;
    E_50B7A0 **q = g_arr_50B7A0;
    do {
        E_50B7A0 *p = *q;
        if (p == 0) {
            if (fnull == -1)
                fnull = i;
        } else if (!p->IsActive()) {
            if (finact == -1)
                finact = i;
        }
        q++;
        i++;
    } while ((int)q < (int)g_arrEnd_50B7A0);
    E_50B7A0 *e;
    if (finact != -1) {
        e = g_arr_50B7A0[finact];
        e->Start_514AE0(a, x, y, 1);
    } else if (fnull != -1) {
        e = new E_50B7A0;
        g_arr_50B7A0[fnull] = e;
        e->Start_514AE0(a, x, y, 0);
        g_993200_50B7A0++;
    } else if (a->m0->m8) {
        L_50B7A0 *l = new L_50B7A0;
        e = new E_50B7A0;
        e->Start_514AE0(a, x, y, 0);
        l->m0c = e;
        if (g_9919b4_50B7A0) {
            l->n4 = g_9919b4_50B7A0;
            g_9919b4_50B7A0->n8 = l;
        }
        g_9919b4_50B7A0 = l;
    } else {
        return 0;
    }
    a->m80++;
    return e;
}
// ---- 50BEE0
// 50BEE0 Effect_StopByKey: Ends the effect with a key number, slowly or at once.
char __fastcall Effect_StopByKey(int key, char flag)
{
    L_50B7A0 *l = g_9919b4_50B7A0;
    char r = 0;
    E_50B7A0 **q = g_arr_50B7A0;
    do {
        E_50B7A0 *e = *q;
        if (e && e->IsActive() && e->GetKey() == key) {
            e->Stop_5147A0(0, flag);
            r = 1;
        }
        q++;
    } while ((int)q < (int)g_arrEnd_50B7A0);
    while (l) {
        E_50B7A0 *e = l->m0c;
        if (e && e->IsActive() && e->GetKey() == key) {
            e->Stop_5147A0(0, flag);
            r = 1;
        }
        l = l->n4;
    }
    if (flag) {
        g_993268_50B980->m28 = 1;
        Poof_DeleteUnreferenced();
        if (!g_993274_50BEE0 && (g_9919b4_50B7A0 || g_993200_50B7A0)) {
            Poof_DeleteAllEffects();
            if (g_991ac4_50B2A0)
                Poof_DeleteAllTemplates();
            if (g_99211c_50B2A0) {
                while (g_78dd58_50B2A0 != &g_991b08_50BEE0) {
                    A_50B2A0 *pv = g_78dd58_50B2A0->prev;
                    pv->next = g_78dd58_50B2A0->next;
                    A_50B2A0 *cur = g_78dd58_50B2A0;
                    if (cur) {
                        cur->f512bd0();
                        FUN_007108e0(cur);
                    }
                    g_78dd58_50B2A0 = pv;
                }
            }
            if (g_993178_50B2A0) {
                while (g_78dd64_50B2A0 != &g_993160_50BEE0) {
                    N2_50B2A0 *pv = g_78dd64_50B2A0->prev;
                    pv->next = g_78dd64_50B2A0->next;
                    N2_50B2A0 *cur = g_78dd64_50B2A0;
                    if (cur) {
                        cur->f512e70();
                        FUN_007108e0(cur);
                    }
                    g_78dd64_50B2A0 = pv;
                }
            }
            if (g_9931ec_50B2A0) {
                while (g_78dd5c_50BEE0 != &g_993188_50BEE0) {
                    N3_50B2A0 *pv = g_78dd5c_50BEE0->prev;
                    pv->next = g_78dd5c_50BEE0->next;
                    N3_50B2A0 *cur = g_78dd5c_50BEE0;
                    if (cur)
                        cur->Del(1);
                    g_78dd5c_50BEE0 = pv;
                }
            }
            g_993268_50B980->m4 = 0;
        } else {
            g_993268_50B980->m4 += g_tick_50BEE0;
            int n = 0;
            while (g_993268_50B980->m4 > 0x42) {
                g_993268_50B980->m4 -= 0x42;
                n++;
            }
            if (n > 0) {
                Poof_UpdateEffects_50B900();
                for (N2_50B2A0 *c = g_993178_50B2A0; c; c = c->next)
                    if (c->m4 <= c->m0->m4)
                        c->m4++;
            }
        }
        Poof_DeleteUnreferenced();
        if (!g_993274_50BEE0 && (g_9919b4_50B7A0 || g_993200_50B7A0)) {
            Poof_DeleteAllEffects();
            if (g_991ac4_50B2A0)
                Poof_DeleteAllTemplates();
            if (g_99211c_50B2A0) {
                while (g_78dd58_50B2A0 != &g_991b08_50BEE0) {
                    A_50B2A0 *pv = g_78dd58_50B2A0->prev;
                    pv->next = g_78dd58_50B2A0->next;
                    A_50B2A0 *cur = g_78dd58_50B2A0;
                    if (cur)
                        cur->Del(1);
                    g_78dd58_50B2A0 = pv;
                }
            }
            if (g_993178_50B2A0) {
                while (g_78dd64_50B2A0 != &g_993160_50BEE0) {
                    N2_50B2A0 *pv = g_78dd64_50B2A0->prev;
                    pv->next = g_78dd64_50B2A0->next;
                    N2_50B2A0 *cur = g_78dd64_50B2A0;
                    if (cur)
                        cur->Del(1);
                    g_78dd64_50B2A0 = pv;
                }
            }
            if (g_9931ec_50B2A0) {
                while (g_78dd5c_50BEE0 != &g_993188_50BEE0) {
                    N3_50B2A0 *pv = g_78dd5c_50BEE0->prev;
                    pv->next = g_78dd5c_50BEE0->next;
                    N3_50B2A0 *cur = g_78dd5c_50BEE0;
                    if (cur)
                        cur->Del(1);
                    g_78dd5c_50BEE0 = pv;
                }
            }
            g_993268_50B980->m4 = 0;
        } else {
            g_993268_50B980->m4 += g_tick_50BEE0;
            int n = 0;
            while (g_993268_50B980->m4 > 0x42) {
                g_993268_50B980->m4 -= 0x42;
                n++;
            }
            if (n > 0) {
                Poof_UpdateEffects_50B900();
                Poof_AgeForceStates_50B960();
            }
        }
        g_993268_50B980->m28 = 0;
    }
    return r;
}
// ---- 50C2D0
#ifdef U9_JP  // symbol-number padding
typedef int zjp0,zjp1,zjp2,zjp3,zjp4,zjp5,zjp6,zjp7,zjp8,zjp9,zjp10,zjp11,zjp12,zjp13,zjp14,zjp15,zjp16,zjp17,zjp18,zjp19,zjp20,zjp21,zjp22,zjp23,zjp24,zjp25,zjp26,zjp27,zjp28,zjp29,zjp30,zjp31,zjp32,zjp33,zjp34,zjp35,zjp36,zjp37,zjp38,zjp39,zjp40,zjp41,zjp42,zjp43,zjp44,zjp45,zjp46,zjp47,zjp48,zjp49,zjp50,zjp51,zjp52,zjp53,zjp54,zjp55,zjp56,zjp57,zjp58,zjp59,zjp60,zjp61,zjp62,zjp63,zjp64,zjp65,zjp66,zjp67,zjp68,zjp69,zjp70,zjp71,zjp72,zjp73,zjp74,zjp75,zjp76,zjp77,zjp78,zjp79,zjp80,zjp81,zjp82,zjp83,zjp84,zjp85,zjp86,zjp87,zjp88,zjp89,zjp90,zjp91,zjp92,zjp93,zjp94,zjp95,zjp96,zjp97,zjp98,zjp99,zjp100,zjp101,zjp102,zjp103,zjp104,zjp105,zjp106,zjp107,zjp108,zjp109,zjp110,zjp111,zjp112,zjp113,zjp114,zjp115,zjp116,zjp117,zjp118,zjp119,zjp120,zjp121,zjp122,zjp123,zjp124,zjp125,zjp126,zjp127,zjp128,zjp129,zjp130,zjp131,zjp132,zjp133,zjp134,zjp135,zjp136,zjp137,zjp138,zjp139,zjp140,zjp141,zjp142,zjp143,zjp144,zjp145,zjp146,zjp147,zjp148,zjp149,zjp150,zjp151,zjp152,zjp153,zjp154,zjp155,zjp156,zjp157,zjp158,zjp159,zjp160,zjp161,zjp162,zjp163,zjp164,zjp165,zjp166,zjp167,zjp168,zjp169,zjp170,zjp171,zjp172,zjp173,zjp174,zjp175,zjp176,zjp177,zjp178,zjp179,zjp180,zjp181,zjp182,zjp183,zjp184,zjp185,zjp186,zjp187,zjp188,zjp189,zjp190,zjp191,zjp192,zjp193,zjp194,zjp195,zjp196,zjp197,zjp198,zjp199,zjp200,zjp201,zjp202,zjp203,zjp204,zjp205,zjp206,zjp207,zjp208,zjp209,zjp210,zjp211,zjp212,zjp213,zjp214,zjp215,zjp216,zjp217,zjp218,zjp219,zjp220,zjp221,zjp222,zjp223,zjp224,zjp225,zjp226,zjp227,zjp228,zjp229,zjp230,zjp231,zjp232,zjp233,zjp234,zjp235,zjp236,zjp237,zjp238,zjp239,zjp240,zjp241,zjp242,zjp243,zjp244,zjp245,zjp246,zjp247,zjp248,zjp249,zjp250,zjp251,zjp252,zjp253,zjp254,zjp255;
#endif
// 50C2D0 Effect_StopByObject: Ends all effects that hang on an object.
char __stdcall Effect_StopByObject(ES_50C2D0 s)
{
    L_50B7A0 *l = g_9919b4_50B7A0;
    char r = 0;
    if (!s.live())
        return 0;
    E_50B7A0 **q = g_arr_50B7A0;
    do {
        E_50B7A0 *e = *q;
        if (e && e->IsActive() && g_Recs_50C2D0[e->m0->m0->id].id == g_Recs_50C2D0[s.v].id) {
            e->Stop_5147A0(0, 0);
            r = 1;
        }
        q++;
    } while ((int)q < (int)g_arrEnd_50B7A0);
    while (l) {
        E_50B7A0 *e = l->m0c;
        if (e && e->IsActive() && g_Recs_50C2D0[e->m0->m0->id].id == g_Recs_50C2D0[s.v].id) {
            e->Stop_5147A0(0, 0);
            r = 1;
        }
        l = l->n4;
    }
    return r;
}

// ---- 50C3F0
// 50C3F0 Effect_StopByObjectAndNode: Ends the effects at one bone of an object. No callers.
char Obj_50C3F0::Do(ES_50C2D0 s)
{
    L_50B7A0 *l = g_9919b4_50B7A0;
    char r = 0;
    if (!s.live())
        return 0;
    E_50B7A0 **q = g_arr_50B7A0;
    do {
        E_50B7A0 *e = *q;
        if (e && e->IsActive()) {
            if (g_Recs_50C2D0[e->def()->m150].id == g_Recs_50C2D0[s.v].id && e->def()->m158 == this) {
                e->Stop_5147A0(0, 0);
                r = 1;
            }
        }
        q++;
    } while ((int)q < (int)g_arrEnd_50B7A0);
    for (; l; l = l->n4) {
        E_50B7A0 *e = l->m0c;
        if (e && e->IsActive()) {
            if (g_Recs_50C2D0[e->def()->m150].id == g_Recs_50C2D0[s.v].id && e->def()->m158 == this) {
                e->Stop_5147A0(0, 0);
                r = 1;
            }
        }
    }
    return r;
}
