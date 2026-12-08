// Behaviour test for 0x00DFCC10 CQ_TraderConflictGoodScript::WatchForTradersFreed: a model of the objective choice. While fewer traders
// reached the teleporter than follow the hero the lead-out objective (02) is set each frame and the flag cleared; otherwise the 03A / 03B
// objective is set once per change from the loaded region, the remaining "TraderToRescue" count and whether fewer than two reached it.
#include <cstdio>
#include <string>
static std::string Choose(bool entranceLoaded, bool centreLoaded, unsigned traders, long reached)
{
    if (entranceLoaded) {
        if (traders == 1) return reached < 2 ? "03B_PLURAL/Centre" : "03B_SINGLE/Centre";
        if (traders == 2) return reached < 2 ? "03A_SINGLE/Entrance" : "03B_SINGLE/Centre";
        if (traders == 3) return reached < 2 ? "03A_PLURAL/Entrance" : "03A_SINGLE/Entrance";
        return "";
    }
    if (centreLoaded) {
        if (traders == 1) return "03B_SINGLE/Centre";
        if (traders > 1) return "03B_PLURAL/Centre";
        return reached < 2 ? "03A_SINGLE/Entrance" : "03A_PLURAL/Entrance";
    }
    return "";
}
struct Model {
    long following, reached; bool updated; int sets02, setsOther; std::string last;
    Model() : following(1), reached(0), updated(false), sets02(0), setsOther(0) {}
    void Frame(bool entrance, bool centre, unsigned traders)
    {
        if (reached < following) { ++sets02; updated = false; }
        else if (!updated) { std::string c = Choose(entrance, centre, traders, reached); if (!c.empty()) { ++setsOther; last = c; } updated = true; }
    }
};
int main()
{
    int fail = 0;
    fail |= Choose(true, false, 1, 0) != "03B_PLURAL/Centre" || Choose(true, false, 1, 2) != "03B_SINGLE/Centre";
    fail |= Choose(true, false, 2, 1) != "03A_SINGLE/Entrance" || Choose(true, false, 3, 0) != "03A_PLURAL/Entrance";
    fail |= Choose(true, false, 0, 0) != "" || Choose(false, true, 2, 0) != "03B_PLURAL/Centre" || Choose(false, true, 0, 2) != "03A_PLURAL/Entrance";
    fail |= Choose(false, false, 1, 0) != "";
    Model m; m.Frame(true, false, 3); m.Frame(true, false, 3);
    fail |= m.sets02 != 2 || m.setsOther != 0;
    m.reached = 1; m.Frame(true, false, 2); m.Frame(true, false, 2);   // set once per change
    fail |= m.setsOther != 1 || m.last != "03A_SINGLE/Entrance";
    m.following = 2; m.Frame(true, false, 2); m.reached = 2; m.Frame(false, true, 1);   // back to leading out, then once more
    fail |= m.sets02 != 3 || m.setsOther != 2 || m.last != "03B_SINGLE/Centre";
    if (fail) { std::printf("00dfcc10_TEST FAIL\n"); return 1; }
    std::printf("00dfcc10_TEST PASS\n");
    return 0;
}