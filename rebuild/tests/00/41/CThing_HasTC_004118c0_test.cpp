#include <cstdio>
#include <cstdlib>
struct Thing {
    unsigned long UsingComponents[9];                     // bitset<274>: 9 words
    bool HasTC(unsigned int t) const {
        if (t >= 274) { std::puts("bitset"); std::abort(); }
        return (UsingComponents[t >> 5] & (1ul << (t & 31))) != 0;
    }
};
static bool check() { Thing t; for (int i = 0; i < 9; ++i) t.UsingComponents[i] = 0; if (t.HasTC(81)) return false;
    t.UsingComponents[2] = 0x20000; return t.HasTC(81) && !t.HasTC(80) && !t.HasTC(273); }
int main()
{
    if (!check()) { std::printf("004118c0_TEST FAIL\n"); return 1; }
    std::printf("004118c0_TEST PASS\n");
    return 0;
}