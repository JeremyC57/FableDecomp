// Behaviour test for 0x00643430 std::uninitialized_fill_n<CMinimapData::MinimapTheme*, unsigned int, MinimapTheme>: n copies are
// placement-constructed from first on, the return is first + n, and n == 0 returns first untouched.
#include <cstdio>
#include <new>
enum MinimapTheme { MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Snow = 4 };
static MinimapTheme* UninitFillN(MinimapTheme* first, unsigned int n, const MinimapTheme& x)
{
    MinimapTheme* cur = first;
    for (; n > 0; --n, ++cur) new (cur) MinimapTheme(x);
    return cur;
}
int main()
{
    MinimapTheme a[5] = { MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None };
    MinimapTheme* r = UninitFillN(a + 1, 3, MinimapTheme_Snow);
    int ok = r == a + 4 && a[0] == MinimapTheme_None && a[1] == MinimapTheme_Snow && a[3] == MinimapTheme_Snow && a[4] == MinimapTheme_None;
    ok = ok && UninitFillN(a, 0, MinimapTheme_Grass) == a && a[0] == MinimapTheme_None;
    if (!ok) { std::printf("00643430_TEST FAIL\n"); return 1; }
    std::printf("00643430_TEST PASS\n");
    return 0;
}
