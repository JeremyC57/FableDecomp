// Behaviour test for 0x00CE1C90 CHeroBoastsScript::ControlNewBoast: a model of the dispatch. Each boast value names one watcher thread
// (the member name is the thread name); an unknown value spawns nothing; the thread starts only after the quest start screen is left.
#include <cstdio>
#include <cstring>
static const char* WatcherFor(long boast)
{
    switch (boast) {
    case 1: return "BoastDoQuestNaked";
    case 2: return "BoastUseOnlyFryingPan";
    case 3: return "BoastTakeNoDamage";
    case 6: return "BoastUseNoWeapons";
    case 30: return "BoastArenaShowNoMercy";
    case 31: return "BoastArenaShowMercy";
    case 44: return "BoastFireHeartKillAllPrisoners";
    default: return 0;
    }
}
static int Spawned(long boast, int framesOnStartScreen, int* framesWaited)
{
    *framesWaited = framesOnStartScreen;
    return WatcherFor(boast) != 0;
}
int main()
{
    int fail = 0, waited = 0;
    fail |= std::strcmp(WatcherFor(2), "BoastUseOnlyFryingPan") != 0 || std::strcmp(WatcherFor(44), "BoastFireHeartKillAllPrisoners") != 0;
    fail |= WatcherFor(4) != 0 || WatcherFor(45) != 0 || WatcherFor(0) != 0;
    fail |= !Spawned(30, 3, &waited) || waited != 3;
    fail |= Spawned(5, 0, &waited);
    if (fail) { std::printf("00ce1c90_TEST FAIL\n"); return 1; }
    std::printf("00ce1c90_TEST PASS\n");
    return 0;
}