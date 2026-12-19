// Behaviour test for CQ_ArenaScript::CRoth::Main (0x00F21880): the per-frame step of Roth in the arena cells -- the PlayerLeaving
// "Roth wimp" cut scene with its gold-multiplier line (0/1 short, 2/3 middle, 4 good, else excellent) that also marks both chats
// done; the come-on wander state machine once the arena is open (state 0 -> 1 with a 10 s timer, 1 -> 2 when it runs out, 2 says
// COME_ON and returns to RothPoint when the hero is within 5 m, else re-centres on the hero every 3 s); talk (pre-Cham chat once,
// post-Cham chat once, then hints 1..6 with the sixth falling back to the fifth); and the hit cut-scene with its re-entry guard.
#include <cstdio>
#include <cstring>

enum { MAS_CELLS_PRE_ARENA_NORMAL = 3, MAS_CELLS_PRE_ARENA_NORMAL_GO = 5, MAS_IN_ARENA = 6 };

struct Parent { long ArenaState, GoldMultiplier; bool InHitCutsceneAlready, PlayerLeaving; };

struct Roth {
    Parent* ParentClass;
    bool EarlyTalk, ChamTalk;
    long HintNumber, WanderState, Timer, Lines, Heals, Recentres;
    char Last[64], Say[64];
    void Line(const char* text) { ++Lines; std::strcpy(Last, text); }
    void Step(bool talked, bool hit, float heroDist)
    {
        if (ParentClass->PlayerLeaving) {
            long g = ParentClass->GoldMultiplier;
            std::strcpy(Say, g <= 1 && g >= 0 ? "SHORT" : (g == 2 || g == 3) ? "MIDDLE" : g == 4 ? "GOOD" : "EXCELLENT");
            Line("CS_ARENA_ROTHWIMP");
            ParentClass->PlayerLeaving = false;
            EarlyTalk = true; ChamTalk = true;
        }
        if (ParentClass->ArenaState == MAS_CELLS_PRE_ARENA_NORMAL_GO) {
            if (WanderState == 2) {
                if (heroDist < 5.0f) { Line("COME_ON"); WanderState = 1; Timer = 10; ++Recentres; }
                else if (Timer <= 0) { ++Recentres; Timer = 3; }
            } else {
                if (Timer <= 0 && WanderState == 1) { ++Recentres; WanderState = 2; Timer = 3; }
                else if (WanderState == 0) { Timer = 10; WanderState = 1; }
            }
        }
        if (talked) {
            if (ParentClass->ArenaState == MAS_CELLS_PRE_ARENA_NORMAL && !EarlyTalk) { Line("PRE_CHAM"); EarlyTalk = true; }
            else if (ParentClass->ArenaState == MAS_CELLS_PRE_ARENA_NORMAL_GO && !ChamTalk) { Line("POST_CHAM"); ChamTalk = true; }
            else {
                static const char* hints[6] = { "FIRST_HINT", "SECOND_HINT", "THIRD_HINT", "FOURTH_HINT", "FIFTH_HINT", "SIXTH_HINT" };
                if (HintNumber >= 0 && HintNumber <= 5) {
                    Line(hints[HintNumber]);
                    if (HintNumber == 5) HintNumber = 4; else ++HintNumber;
                }
            }
        } else if (hit) {
            if (!ParentClass->InHitCutsceneAlready) {
                ParentClass->InHitCutsceneAlready = true;
                Line("ATTACKED"); ++Heals;
                ParentClass->InHitCutsceneAlready = false;
            }
        }
        if (Timer > 0) --Timer;
    }
};

static int fails;
static void check(bool c, const char* what) { if (!c) { std::printf("FAIL %s\n", what); ++fails; } }

int main()
{
    Parent p = { MAS_CELLS_PRE_ARENA_NORMAL, 0, false, false };
    Roth r; std::memset(&r, 0, sizeof r); r.ParentClass = &p;
    r.Step(true, false, 10.0f); check(!std::strcmp(r.Last, "PRE_CHAM") && r.EarlyTalk, "pre-cham chat");
    r.Step(true, false, 10.0f); check(!std::strcmp(r.Last, "FIRST_HINT") && r.HintNumber == 1, "first hint");
    p.ArenaState = MAS_CELLS_PRE_ARENA_NORMAL_GO;
    r.Step(true, false, 10.0f); check(!std::strcmp(r.Last, "POST_CHAM") && r.ChamTalk, "post-cham chat");
    check(r.WanderState == 1, "wander 0 -> 1");
    for (int i = 0; i < 12; ++i) r.Step(false, false, 10.0f);
    check(r.WanderState == 2, "wander 1 -> 2 after the timer");
    r.Step(false, false, 3.0f); check(!std::strcmp(r.Last, "COME_ON") && r.WanderState == 1, "come on when close");
    for (int k = 2; k <= 6; ++k) r.Step(true, false, 10.0f);
    check(!std::strcmp(r.Last, "SIXTH_HINT") && r.HintNumber == 4, "sixth hint falls back to the fifth");
    r.Step(true, false, 10.0f); check(!std::strcmp(r.Last, "FIFTH_HINT") && r.HintNumber == 5, "fifth hint again");
    r.Step(false, true, 10.0f); check(r.Heals == 1 && !p.InHitCutsceneAlready, "hit heals");
    p.InHitCutsceneAlready = true; r.Step(false, true, 10.0f); check(r.Heals == 1, "hit guard");
    p.InHitCutsceneAlready = false;
    const long golds[6] = { 0, 1, 2, 3, 4, 7 }; const char* says[6] = { "SHORT", "SHORT", "MIDDLE", "MIDDLE", "GOOD", "EXCELLENT" };
    for (int i = 0; i < 6; ++i) {
        p.GoldMultiplier = golds[i]; p.PlayerLeaving = true; r.EarlyTalk = r.ChamTalk = false;
        r.Step(false, false, 10.0f);
        check(!std::strcmp(r.Say, says[i]) && !p.PlayerLeaving && r.EarlyTalk && r.ChamTalk, "wimp cut scene");
    }
    if (fails) return 1;
    std::printf("00f21880_TEST PASS\n");
    return 0;
}
