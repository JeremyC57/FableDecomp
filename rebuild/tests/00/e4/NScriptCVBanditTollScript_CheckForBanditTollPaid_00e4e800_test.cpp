// Behaviour test for 0x00E4E800 CV_BanditTollScript::CheckForBanditTollPaid: a model of what angers the toll bandits. Each frame
// before BanditsAngered: the hero using one of the three chests within 10 units of the nearest taunting bandit, hitting the toll
// bandit or a living bandit (a plain hit, or any special ability that is not Heal Life), or sneaking past the marker without paying.
// After that, once, every living bandit is put in FACTION_NEUTRAL when BanditsFlee, else FACTION_BANDITS.
#include <cstdio>
#include <string>
static bool IsHostileHit(bool hit, bool anySpecial, bool healLife) { return hit || (anySpecial && !healLife); }
static bool ChestTheft(bool gold, bool weapon, bool aug, float tauntingBanditDistance)
{
    return (gold || weapon || aug) && tauntingBanditDistance < 10.0f;
}
static bool SneakedPast(bool tollPaid, float markerDistance, long sneakDistance) { return !tollPaid && markerDistance < (float)sneakDistance; }
static std::string Faction(bool banditsFlee) { return banditsFlee ? "FACTION_NEUTRAL" : "FACTION_BANDITS"; }
int main()
{
    int fail = 0;
    fail |= !IsHostileHit(true, false, false) || !IsHostileHit(false, true, false);
    fail |= IsHostileHit(false, true, true) || IsHostileHit(false, false, false);
    fail |= !ChestTheft(false, true, false, 5.0f) || ChestTheft(false, true, false, 10.0f) || ChestTheft(false, false, false, 1.0f);
    fail |= !SneakedPast(false, 3.0f, 8) || SneakedPast(true, 3.0f, 8) || SneakedPast(false, 9.0f, 8);
    fail |= Faction(true) != "FACTION_NEUTRAL" || Faction(false) != "FACTION_BANDITS";
    if (fail) { std::printf("00e4e800_TEST FAIL\n"); return 1; }
    std::printf("00e4e800_TEST PASS\n");
    return 0;
}