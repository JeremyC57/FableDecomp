// Behaviour test for CQ_GuildTrainingScript::CBirdKiller::Main (0x00D4DEA0): first run (BirdMode 0) spawns one
// CREATURE_BIRD_GUILD_SPARROW named "KillBird" at every "BirdMarker", clears the quest's CurrentBirdsKilled and enters mode 2.
// Mode 2: with the hero within 5.5 and the 15-tick chat timer spent, the HELP line; talked to -> GREET + QUESTION the first time
// (HaveChatted set), REPEAT_QUESTION after; yes -> mode 1 and the CS_GUILD_GULLS_INTRO cut-scene, no -> REFUSE.
// Mode 1: chat line ANY_MORE once a bird was handed in, ANY before; talked to -> ONE (GUI_GoldPerBird gold), MORE (kills x
// GUI_GoldPerBird) or NONE; the kills are banked into CurrentBirds, and at 7 the DONE line, GUI_BirdGoldBonus gold, mode 3 and the
// information marker cleared, else NOT_DONE. Mode 3: the FINISHED chat line forever.
#include <cstdio>
#include <string>
#include <vector>

struct Killer {
    long mode, birds, questKills, gold, timer; bool chatted, info; int markers, spawned;
    std::vector<std::string> said, cutscenes;
    float goldPerBird, bonus;
    Killer() : mode(0), birds(0), questKills(5), gold(0), timer(0), chatted(false), info(true), markers(7), spawned(0), goldPerBird(10.5f), bonus(100.0f) { }
    void Start()
    {
        if (mode == 0) { for (int i = 0; i < markers; ++i) ++spawned; questKills = 0; mode = 2; }
        timer = 15;
    }
    void Chat(bool heroNear)
    {
        if (!heroNear || timer > 0) return;
        if (mode == 2) said.push_back("HELP");
        else if (mode == 1) said.push_back(birds != 0 ? "ANY_MORE" : "ANY");
        else said.push_back("FINISHED");
        timer = 15;
    }
    void Talk(long answer)
    {
        if (mode == 2) {
            if (chatted) said.push_back("REPEAT_QUESTION"); else { chatted = true; said.push_back("GREET"); said.push_back("QUESTION"); }
            if (answer == 1) { mode = 1; cutscenes.push_back("CS_GUILD_GULLS_INTRO"); } else said.push_back("REFUSE");
        } else if (mode == 1) {
            if (questKills == 1) { said.push_back("ONE"); gold += (long)goldPerBird; }
            else if (questKills != 0) { said.push_back("MORE"); gold += (long)(questKills * goldPerBird); }
            else said.push_back("NONE");
            birds += questKills;
            if (questKills != 0) {
                questKills = 0;
                if (birds == 7) { said.push_back("DONE"); gold += (long)bonus; mode = 3; info = false; }
                else said.push_back("NOT_DONE");
            }
        }
    }
};

int main()
{
    bool ok = true;
    Killer k; k.Start();
    ok = ok && k.spawned == 7 && k.questKills == 0 && k.mode == 2 && k.timer == 15;
    k.Chat(true); ok = ok && k.said.empty();
    k.timer = 0; k.Chat(true); ok = ok && k.said.back() == "HELP" && k.timer == 15;
    k.Talk(0); ok = ok && k.chatted && k.said.back() == "REFUSE" && k.said[k.said.size() - 3] == "GREET" && k.mode == 2;
    k.Talk(1); ok = ok && k.said.back() == "REPEAT_QUESTION" && k.mode == 1 && k.cutscenes.size() == 1;
    k.timer = 0; k.Chat(true); ok = ok && k.said.back() == "ANY";
    k.questKills = 0; k.Talk(-1); ok = ok && k.said.back() == "NONE" && k.gold == 0;
    k.questKills = 1; k.Talk(-1); ok = ok && k.said.back() == "NOT_DONE" && k.gold == 10 && k.birds == 1 && k.questKills == 0;
    k.timer = 0; k.Chat(true); ok = ok && k.said.back() == "ANY_MORE";
    k.questKills = 6; k.Talk(-1); ok = ok && k.said.back() == "DONE" && k.gold == 10 + 63 + 100 && k.mode == 3 && !k.info;
    k.timer = 0; k.Chat(true); ok = ok && k.said.back() == "FINISHED";
    Killer r; r.mode = 1; r.Start(); ok = ok && r.spawned == 0 && r.questKills == 5;
    std::printf(ok ? "00d4dea0_TEST PASS\n" : "00d4dea0_TEST FAIL\n");
    return ok ? 0 : 1;
}
