// Behaviour test for 0x00CFF110 CQ_AwakeningTheOracleScript::WatchForAliveTablets: with the digging rewards not yet given, three
// random tablets become the C, M and Y expression tablets ("GOOD_ONE"), one random tablet per digging reward is "Neutral", every tablet
// left is a numbered cursed tablet ("BAD_ONE"); each pick removes the tablet from the list and numbers its grave 1, 2, 3 ... in pick
// order; the rewards are then marked given. No tablets at all: nothing is assigned and the thread ends.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
struct Tablet { int id; std::string item, data; int grave; };
static unsigned long seed;
static int Rand() { seed = seed * 214013UL + 2531011UL; return (int)((seed >> 16) & 0x7fff); }
// returns false when the thread ends (no tablets)
static bool Assign(std::vector<Tablet>& all, int rewards, bool& given)
{
    std::vector<int> left;
    for (size_t i = 0; i < all.size(); ++i) left.push_back((int)i);
    if (given) return true;
    long pass = 3, graveNo = 1;
    if (left.size() == 0) return false;
    while (pass > 0) {
        unsigned long n = Rand() % left.size();
        Tablet& t = all[left[n]];
        if (pass == 3) t.item = "OBJECT_SS_EXPRESSION_TABLET_C";
        if (pass == 2) t.item = "OBJECT_SS_EXPRESSION_TABLET_M";
        if (pass == 1) t.item = "OBJECT_SS_EXPRESSION_TABLET_Y";
        t.data = "GOOD_ONE"; t.grave = graveNo++;
        left.erase(left.begin() + n);
        --pass;
    }
    for (int r = 0; r < rewards; ++r) {
        unsigned long n = Rand() % left.size();
        Tablet& t = all[left[n]];
        t.item = "REWARD"; t.data = "Neutral"; t.grave = graveNo++;
        left.erase(left.begin() + n);
    }
    for (unsigned long i = 0; i < left.size(); ++i) {
        Tablet& t = all[left[i]];
        char buf[64]; std::sprintf(buf, "OBJECT_SS_EXPRESSION_TABLET_CURSED_%lu", i + 1);
        t.item = buf; t.data = "BAD_ONE"; t.grave = graveNo++;
    }
    given = true;
    return true;
}
int main()
{
    int fail = 0;
    {
        std::vector<Tablet> all(8);
        for (int i = 0; i < 8; ++i) { all[i].id = i; all[i].grave = 0; }
        bool given = false; seed = 7;
        fail |= !Assign(all, 2, given) || !given;
        int good = 0, neutral = 0, bad = 0, graveSum = 0, cursedMax = 0, c = 0, m = 0, y = 0;
        for (int i = 0; i < 8; ++i) {
            if (all[i].data == "GOOD_ONE") ++good;
            if (all[i].data == "Neutral") ++neutral;
            if (all[i].data == "BAD_ONE") { ++bad; int k = std::atoi(all[i].item.c_str() + 35); if (k > cursedMax) cursedMax = k; }
            if (all[i].item == "OBJECT_SS_EXPRESSION_TABLET_C") ++c;
            if (all[i].item == "OBJECT_SS_EXPRESSION_TABLET_M") ++m;
            if (all[i].item == "OBJECT_SS_EXPRESSION_TABLET_Y") ++y;
            graveSum += all[i].grave;
        }
        fail |= good != 3 || neutral != 2 || bad != 3 || cursedMax != 3 || c != 1 || m != 1 || y != 1 || graveSum != 36;
        std::vector<Tablet> again = all;
        fail |= !Assign(again, 2, given) || again[0].data != all[0].data;   // rewards already given: nothing changes
    }
    {
        std::vector<Tablet> none; bool given = false;
        fail |= Assign(none, 2, given) || given;
    }
    if (fail) { std::printf("00cff110_TEST FAIL\n"); return 1; }
    std::printf("00cff110_TEST PASS\n");
    return 0;
}