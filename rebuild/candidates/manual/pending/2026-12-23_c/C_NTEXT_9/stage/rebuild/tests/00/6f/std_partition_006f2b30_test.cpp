// Takes in the source of the row, whose class stands in the unnamed namespace of that file: std::__partition brings the free, unblocked prongs to the front.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/6f/std_partition_006f2b30.cpp"
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((void**)this)[1]; }

typedef CDefendingCombatantInfo::CProng CProng;
static int g_swaps;
template<> void __fastcall std::swap<CProng>(CProng& a, CProng& b) { char t[28]; ++g_swaps; std::memcpy(t, (void*)&a, 28); std::memcpy((void*)&a, (void*)&b, 28); std::memcpy((void*)&b, t, 28); }
#define CHECK(x) if (!(x)) { std::printf("006f2b30_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned long people[2][0x100 / 4]; ((unsigned char*)people[1])[0x91] = 1;                       // the first lives, the second is dead
    CHECK(sizeof(CProng) == 28)
    for (int n = 0; n <= 5; ++n) {
        int all = 1; for (int i = 0; i < n; ++i) all *= 4;
        for (int c = 0; c < all; ++c) {                                          // kind of a prong: 0 no attacker, 1 a dead one, 2 a living one, 3 blocked
            unsigned char mem[6 * 28]; std::memset(mem, 0, sizeof mem); int k = c, usable = 0, left = 0, right = 0, kinds[5];
            for (int i = 0; i < n; ++i, k /= 4) { kinds[i] = k % 4; if (kinds[i] < 2) ++usable; }
            for (int i = 0; i < n; ++i) {
                unsigned char* p = mem + 28 * i; p[0] = kinds[i] == 3; *(void**)(p + 24) = kinds[i] == 1 ? people[1] : kinds[i] == 2 ? people[0] : 0; p[5] = (unsigned char)(i + 1);
                if (i < usable && kinds[i] >= 2) ++left; if (i >= usable && kinds[i] < 2) ++right;
            }
            g_swaps = 0; CProng* first = (CProng*)mem;
            CProng* mid = std::__partition(first, first + n, CIsProngUsable(), std::bidirectional_iterator_tag());
            CHECK(mid == first + usable && left == right && g_swaps == left)
            int seen = 0;
            for (int i = 0; i < n; ++i) { unsigned char* p = mem + 28 * i; int id = p[5]; CHECK(id >= 1 && id <= n) seen |= 1 << id; CHECK((kinds[id - 1] < 2) == (i < usable)) if ((id - 1 < usable) == (i < usable)) CHECK(id == i + 1) }
            CHECK(seen == (2 << n) - 2)
        }
    }
    std::printf("006f2b30_TEST PASS\n");
    return 0;
}
