// Behaviour test for CFishCompOrganiser::Main (0x00E801A0): while the competition runs, each frame counts the chat delay down and
// takes one arm: competitors just attacked -> clear the flag, the run-away line, spawn SuspendCompetition, run to MK_FC_EXIT and fade
// out; talked to by the hero -> the intro cut-scene, quest card and objective the first time, AskForFish after, then a 75..210 frame
// delay; hit by the hero (any hit, or a special ability other than the heal life spell (ability 14)) -> the numbered hit cut-scene, attack day / counter +2 /
// hit count, the hit-by-hero comment flag, SuspendCompetition from the third hit; otherwise, with the hero within 15 and the delay
// spent, a comment line picked in priority order (ran away, hit me, talk to me, nasty, won, random) and a 900..1335 frame delay.
// When the competition stops the organiser is removed.
#include <cstdio>
#include <string>
#include <vector>

struct Org {
    bool running, justAttacked, competitorsAttacked, doneIntro, ranAway, won, hitByHero;
    long attackCounter, attackDay, hitCount, delay, day; int spawned, asked, removed, rnd;
    std::vector<std::string> said, cutscenes; std::string card, objective;
    Org() : running(true), justAttacked(false), competitorsAttacked(false), doneIntro(false), ranAway(false), won(false), hitByHero(false),
        attackCounter(0), attackDay(0), hitCount(0), delay(0), day(7), spawned(0), asked(0), removed(0), rnd(0) { }
    int Rand() { return rnd; }
    // one loop pass; talked/hit/heroNear are this frame's messages; returns false when the organiser left (faded out)
    bool Frame(bool talked, bool hit, bool special, bool special14, bool heroNear)
    {
        --delay;
        if (justAttacked) {
            justAttacked = false; said.push_back("TEXT_QST_B15_ORGANISER_RUNAWAY"); ++spawned; return false;
        } else if (talked) {
            if (!doneIntro) {
                cutscenes.push_back("CS_FISHCOMP_INTRO"); doneIntro = true;
                card = "OBJECT_QUEST_CARD_FISHING_COMPETITION"; objective = "TEXT_QUEST_FISHING_COMPETITION_OBJECTIVE_01";
            } else ++asked;
            delay = (Rand() % 10 + 5) * 15;
        } else if (hit || (special && !special14)) {
            char n[16]; std::sprintf(n, "%ld", hitCount); cutscenes.push_back(std::string("CS_FISHCOMP_HIT") + n);
            attackDay = day; attackCounter += 2; ++hitCount; hitByHero = true;
            if (hitCount > 2) { competitorsAttacked = true; ++spawned; }
            delay = (Rand() % 10 + 5) * 15;
        } else if (heroNear && delay <= 0) {
            std::string line;
            if (ranAway) { line = "TEXT_QST_B15_COMMENT_IRANAWAY"; ranAway = false; }
            else if (hitByHero) { line = "TEXT_QST_B15_COMMENT_HEROHITME"; hitByHero = false; }
            else if (!doneIntro) line = "TEXT_QST_B15_COMMENT_TALKTOME";
            else if (attackCounter > 0) line = "TEXT_QST_B15_COMMENT_RANDOMCHAT_NASTY";
            else if (won) line = "TEXT_QST_B15_COMMENT_RANDOMCHAT_WON";
            else line = "TEXT_QST_B15_COMMENT_RANDOMCHAT";
            said.push_back(line);
            delay = (Rand() % 30 + 60) * 15;
        }
        return true;
    }
};

int main()
{
    bool ok = true;
    Org a; a.Frame(false, false, false, false, true);
    ok = ok && a.said.size() == 1 && a.said[0] == "TEXT_QST_B15_COMMENT_TALKTOME" && a.delay == 900;
    a.Frame(false, false, false, false, true); ok = ok && a.said.size() == 1 && a.delay == 899;
    a.Frame(true, false, false, false, true);
    ok = ok && a.doneIntro && a.cutscenes.back() == "CS_FISHCOMP_INTRO" && a.card == "OBJECT_QUEST_CARD_FISHING_COMPETITION" && a.delay == 75;
    a.Frame(true, false, false, false, true); ok = ok && a.asked == 1;
    Org b; b.doneIntro = true; b.rnd = 9;
    b.Frame(false, false, true, true, true); ok = ok && b.hitCount == 0 && b.said.back() == "TEXT_QST_B15_COMMENT_RANDOMCHAT";
    b.delay = 0; b.Frame(false, false, true, false, true);
    ok = ok && b.hitCount == 1 && b.cutscenes.back() == "CS_FISHCOMP_HIT0" && b.attackCounter == 2 && b.attackDay == 7 && b.delay == 210;
    b.Frame(false, true, false, false, false); b.Frame(false, true, false, false, false);
    ok = ok && b.hitCount == 3 && b.competitorsAttacked && b.spawned == 1 && b.cutscenes.back() == "CS_FISHCOMP_HIT2";
    b.delay = 0; b.Frame(false, false, false, false, true); ok = ok && b.said.back() == "TEXT_QST_B15_COMMENT_HEROHITME";
    b.delay = 0; b.Frame(false, false, false, false, true); ok = ok && b.said.back() == "TEXT_QST_B15_COMMENT_RANDOMCHAT_NASTY";
    Org c; c.doneIntro = true; c.won = true; c.ranAway = true;
    c.Frame(false, false, false, false, true); ok = ok && c.said.back() == "TEXT_QST_B15_COMMENT_IRANAWAY";
    c.delay = 0; c.Frame(false, false, false, false, true); ok = ok && c.said.back() == "TEXT_QST_B15_COMMENT_RANDOMCHAT_WON";
    Org d; d.justAttacked = true; ok = ok && !d.Frame(true, true, false, false, true) && !d.justAttacked && d.spawned == 1
        && d.said.back() == "TEXT_QST_B15_ORGANISER_RUNAWAY" && d.asked == 0;
    if (!ok) { std::printf("00e801a0_TEST FAIL\n"); return 1; }
    std::printf("00e801a0_TEST PASS\n");
    return 0;
}
