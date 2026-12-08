// Behaviour test for 0x00E06440 CQ_TraderEscortScript::WatchForMissionRules: a model of one frame of the rules loop. The end starts
// when the hero is within 4 units of M_EndTheQuestHere with every living trader present (no EndTrader alive, BarrowFields loaded);
// success pays TE_TraderGoldReward per trader; the quest fails when no trader is left; the autosaves fire once on Darkwood4 / Darkwood6.
#include <cstdio>
#include <cstring>
struct Rules { bool EndStarted, SavedInMiddle, SavedNearEnd; long Alive; int saves; };
static bool EndReached(const Rules& r, bool barrow, bool endTraderAlive, float dist, long tradersHere)
{
    return !r.EndStarted && barrow && !endTraderAlive && dist < 4.0f && tradersHere == r.Alive;
}
static long Reward(long traders, long perTrader) { return traders * perTrader; }
static void OnRegion(Rules& r, const char* region)
{
    if (!r.SavedInMiddle && std::strcmp(region, "Darkwood4") == 0) { r.SavedInMiddle = true; ++r.saves; }
    if (!r.SavedNearEnd && std::strcmp(region, "Darkwood6") == 0) { r.SavedNearEnd = true; ++r.saves; }
}
int main()
{
    int fail = 0;
    Rules r = { false, false, false, 3, 0 };
    fail |= !EndReached(r, true, false, 3.5f, 3) || EndReached(r, true, false, 4.5f, 3) || EndReached(r, true, true, 1.0f, 3);
    fail |= EndReached(r, false, false, 1.0f, 3) || EndReached(r, true, false, 1.0f, 2);
    fail |= Reward(3, 250) != 750 || Reward(0, 250) != 0;
    OnRegion(r, "Darkwood4"); OnRegion(r, "Darkwood4"); OnRegion(r, "Darkwood5"); OnRegion(r, "Darkwood6");
    fail |= r.saves != 2 || !r.SavedInMiddle || !r.SavedNearEnd;
    if (fail) { std::printf("00e06440_TEST FAIL\n"); return 1; }
    std::printf("00e06440_TEST PASS\n");
    return 0;
}