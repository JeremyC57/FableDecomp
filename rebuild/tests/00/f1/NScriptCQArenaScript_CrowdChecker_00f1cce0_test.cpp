// Behaviour test for 0x00F1CCE0 CQ_ArenaScript::CrowdChecker: a model of the crowd ranking. NewCrowdPoints ranks against 0 / 200 / 400
// from the top (level 0 at the bottom whatever the points), decays by 4 per 5-second tick and is capped at 400; the source loops pick
// CrowdLoopTags[base][happiness] (index base * 5 + happiness); a happy crowd chants the hero's title (title N -> NAME line of the
// alphabetical list) and a hit costs 5 points.
#include <cstdio>
#include <cstring>
static long Rank(long points)
{
    long thresholds[3] = { 0, 200, 400 };
    long level = -1;
    for (long i = 2; i >= 0; --i) {
        if (points >= thresholds[i] || i == 0) { level = i; break; }
    }
    return level;
}
static long Decay(long points)
{
    points -= 4;
    if (points > 400) points = 400;
    return points;
}
static int TagIndex(long base, long happiness) { return (int)(base * 5 + happiness); }
static int ChantLine(int title)
{
    static const int lines[21] = { 0, 17, 20, 11, 6, 3, 12, 4, 15, 10, 13, 7, 16, 18, 9, 8, 19, 1, 14, 5, 2 };
    return (title >= 1 && title <= 20) ? lines[title] : 0;
}
int main()
{
    int fail = 0;
    fail |= Rank(500) != 2 || Rank(400) != 2 || Rank(399) != 1 || Rank(200) != 1 || Rank(0) != 0 || Rank(-50) != 0;
    fail |= Decay(410) != 400 || Decay(100) != 96 || Decay(0) != -4;
    fail |= TagIndex(0, 0) != 0 || TagIndex(3, 4) != 19 || TagIndex(1, 2) != 7;
    fail |= ChantLine(17) != 1 || ChantLine(2) != 20 || ChantLine(1) != 17 || ChantLine(21) != 0;
    long points = 100;
    points -= 5;
    fail |= points != 95;
    if (fail) { std::printf("00f1cce0_TEST FAIL\n"); return 1; }
    std::printf("00f1cce0_TEST PASS\n");
    return 0;
}