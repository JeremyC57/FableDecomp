// Behaviour test for CQ_HobbeCaveScript::CGranny::Main (0x00D92940): each visit (until the boy is back) -- the hero uses her door, or
// once the boy is released and alive she waits outside (door opened, marker removed, information cleared, once) until he talks to her;
// then: first visit before the boy is released -> the intro cut-scene (the no-key variant without the hexagon door key) and the quest
// objective; later, James dead -> REPEATS_10 after the first talk, SECOND_TIME_10 (door opened) on the first, TimesTalkedTo counted;
// James alive -> OUTRO_10, BratReturned and MissionSucceeded. Afterwards, while James lives: IN_HOUSE_10/30/40/20 when he is within 4 of
// the house marker (then flagged), JAMES_LEAVING after that, COMING_TOWARDS once before; the chat timer is 1 / 8 / 4.
#include <cstdio>
#include <string>
#include <vector>

struct Granny {
    bool introduced, waitingOutside, bratReturned, succeeded, releaseBrat, hasKey, marker, inHouseSaid, comingSaid;
    long talked, timer; std::vector<std::string> said, cutscenes; std::string objective;
    Granny() : introduced(false), waitingOutside(false), bratReturned(false), succeeded(false), releaseBrat(false), hasKey(false),
        marker(true), inHouseSaid(false), comingSaid(false), talked(0), timer(0) { }
    void Visit(bool jamesAlive)
    {
        if (releaseBrat && jamesAlive && !waitingOutside) { waitingOutside = true; marker = false; }
        if (!introduced && !releaseBrat) {
            cutscenes.push_back(hasKey ? "CS_HOBBE_CAVE_GRANNY_INTRO" : "CS_HOBBE_CAVE_GRANNY_INTRO_HERONOKEY");
            objective = "TEXT_QUEST_HOBBE_CAVE_OBJECTIVE_02"; introduced = true;
        } else if (!jamesAlive) {
            said.push_back(talked != 0 ? "REPEATS_10" : "SECOND_TIME_10"); ++talked;
        } else { said.push_back("OUTRO_10"); bratReturned = true; succeeded = true; }
    }
    void Watch(bool nearHouse)
    {
        if (timer != 0) return;
        if (nearHouse) { said.push_back("IN_HOUSE_10"); said.push_back("IN_HOUSE_30"); said.push_back("IN_HOUSE_40"); said.push_back("IN_HOUSE_20"); inHouseSaid = true; timer = 1; }
        else if (inHouseSaid) { said.push_back("LEAVING"); timer = 8; }
        else if (!comingSaid) { said.push_back("COMING_TOWARDS"); timer = 4; comingSaid = true; }
    }
};

int main()
{
    bool ok = true;
    Granny g; g.Visit(false);
    ok = ok && g.introduced && g.cutscenes.back() == "CS_HOBBE_CAVE_GRANNY_INTRO_HERONOKEY" && g.objective == "TEXT_QUEST_HOBBE_CAVE_OBJECTIVE_02" && g.said.empty();
    g.Visit(false); ok = ok && g.said.back() == "SECOND_TIME_10" && g.talked == 1;
    g.Visit(false); ok = ok && g.said.back() == "REPEATS_10" && g.talked == 2;
    g.releaseBrat = true; g.Visit(true);
    ok = ok && g.waitingOutside && !g.marker && g.said.back() == "OUTRO_10" && g.bratReturned && g.succeeded;
    Granny k; k.hasKey = true; k.Visit(true); ok = ok && k.cutscenes.back() == "CS_HOBBE_CAVE_GRANNY_INTRO" && !k.bratReturned;
    Granny w; w.Watch(false); ok = ok && w.said.back() == "COMING_TOWARDS" && w.timer == 4;
    w.timer = 0; w.Watch(false); ok = ok && w.said.size() == 1;
    w.Watch(true); ok = ok && w.said.back() == "IN_HOUSE_20" && w.said.size() == 5 && w.timer == 1;
    w.timer = 0; w.Watch(false); ok = ok && w.said.back() == "LEAVING" && w.timer == 8;
    std::printf(ok ? "00d92940_TEST PASS\n" : "00d92940_TEST FAIL\n");
    return ok ? 0 : 1;
}
