// Behaviour test for 0x00E83D50 CV_FisticuffsClubScript::ActivateFisticuffsAtNight: a model of the night's spawn plan. Six fighters are
// named "Fighter1".."Fighter6" in spawn order; each appears at the FighterAppearsHere marker when it is alive, off screen and over 20
// units from the hero, else at FisticuffsUseThis; the club opens only outside a Knothole Glade that is not a punch club.
#include <cstdio>
#include <string>
static std::string SpawnAt(bool alive, bool onScreen, float heroDistance)
{
    if (alive && !onScreen && heroDistance > 20.0f) return "FighterAppearsHere";
    return "FisticuffsUseThis";
}
static bool ClubOpens(bool knotholeLoaded, bool knotholeNotAPunchClub) { return !(knotholeLoaded && knotholeNotAPunchClub); }
int main()
{
    int fail = 0;
    std::string names;
    for (long fighters = 0; fighters < 6; ) { ++fighters; char b[16]; std::sprintf(b, "Fighter%ld;", fighters); names += b; }
    fail |= names != "Fighter1;Fighter2;Fighter3;Fighter4;Fighter5;Fighter6;";
    fail |= SpawnAt(true, false, 25.0f) != "FighterAppearsHere" || SpawnAt(true, true, 25.0f) != "FisticuffsUseThis";
    fail |= SpawnAt(false, false, 25.0f) != "FisticuffsUseThis" || SpawnAt(true, false, 20.0f) != "FisticuffsUseThis";
    fail |= !ClubOpens(false, true) || !ClubOpens(true, false) || ClubOpens(true, true);
    if (fail) { std::printf("00e83d50_TEST FAIL\n"); return 1; }
    std::printf("00e83d50_TEST PASS\n");
    return 0;
}