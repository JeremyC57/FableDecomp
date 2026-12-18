// Behaviour test for 0x006431E0 std::fill<CMinimapData::MinimapTheme*, MinimapTheme>: every slot of [first, last) gets the value,
// nothing outside it changes, and an empty range writes nothing.
#include <cstdio>
enum MinimapTheme { MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood };
static void Fill(MinimapTheme* first, MinimapTheme* last, const MinimapTheme& val) { for (; first != last; ++first) *first = val; }
int main()
{
    MinimapTheme a[6] = { MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None };
    Fill(a + 1, a + 4, MinimapTheme_Wood);
    int ok = a[0] == MinimapTheme_None && a[1] == MinimapTheme_Wood && a[3] == MinimapTheme_Wood && a[4] == MinimapTheme_None;
    Fill(a + 2, a + 2, MinimapTheme_Grass);
    ok = ok && a[2] == MinimapTheme_Wood;
    if (!ok) { std::printf("006431e0_TEST FAIL\n"); return 1; }
    std::printf("006431e0_TEST PASS\n");
    return 0;
}
