// Behaviour test for 0x00ED2BB0 CV_SingingStonesScript::WatchForCompleteTune: after four stones the hero's tune is compared with the
// winning play list (D B A C) and the rude one (C D B A); the winning tune syncs the stones and ends the thread, the rude tune spawns
// balverines only the first time, any other tune is sung back as TEXT_QST_060_NAME_ + one letter per stone, and the index resets.
#include <cstdio>
#include <cstring>
struct Q { long index; long play[4], rude[4], mine[4]; bool rudePlayed, synced; int spawns, movies; char text[32]; };
static int Step(Q& q, int markers)   // 0 = no tune yet, 1 = winner (thread ends), 2 = rude, 3 = wrong
{
    if (q.index != 4) return 0;
    bool winner = true, rude = true;
    for (int i = 0; i < 4; ++i) { if (q.play[i] != q.mine[i]) winner = false; if (q.rude[i] != q.mine[i]) rude = false; }
    if (winner) { q.synced = true; q.index = 0; return 1; }
    if (rude && !q.rudePlayed) { q.rudePlayed = true; ++q.movies; q.index = 0; q.spawns += markers; return 2; }
    std::strcpy(q.text, "TEXT_QST_060_NAME_");
    for (int i = 0; i < 4; ++i) { const char* l = q.mine[i] == 0 ? "A" : q.mine[i] == 1 ? "B" : q.mine[i] == 2 ? "C" : q.mine[i] == 3 ? "D" : ""; std::strcat(q.text, l); }
    ++q.movies; q.index = 0; return 3;
}
static Q Make(long a, long b, long c, long d)
{
    Q q = { 4, { 3, 1, 0, 2 }, { 2, 3, 1, 0 }, { a, b, c, d }, false, false, 0, 0, "" };
    return q;
}
int main()
{
    int fail = 0;
    { Q q = Make(3, 1, 0, 2); fail |= Step(q, 3) != 1 || !q.synced || q.index != 0 || q.movies != 0; }
    { Q q = Make(2, 3, 1, 0); fail |= Step(q, 3) != 2 || q.spawns != 3 || !q.rudePlayed;
      q.index = 4; fail |= Step(q, 3) != 3 || q.spawns != 3 || std::strcmp(q.text, "TEXT_QST_060_NAME_CDBA") != 0 || q.movies != 2; }
    { Q q = Make(0, 0, 1, 3); fail |= Step(q, 2) != 3 || std::strcmp(q.text, "TEXT_QST_060_NAME_AABD") != 0 || q.index != 0; }
    { Q q = Make(0, 1, 2, 3); q.index = 3; fail |= Step(q, 2) != 0; }
    if (fail) { std::printf("00ed2bb0_TEST FAIL\n"); return 1; }
    std::printf("00ed2bb0_TEST PASS\n");
    return 0;
}