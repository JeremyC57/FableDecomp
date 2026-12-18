// Behaviour test for 0x006433D0 std::__uninitialized_copy<CMinimapData::MinimapTheme*, MinimapTheme*> (__false_type): each source
// element is placement-copied to the destination in order, the return is the end of the copied range, an empty range returns result.
#include <cstdio>
#include <new>
enum MinimapTheme { MinimapTheme_None, MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood };
static MinimapTheme* UninitCopy(MinimapTheme* first, MinimapTheme* last, MinimapTheme* result)
{
    MinimapTheme* cur = result;
    for (; first != last; ++first, ++cur) new (cur) MinimapTheme(*first);
    return cur;
}
int main()
{
    MinimapTheme s[3] = { MinimapTheme_Grass, MinimapTheme_Earth, MinimapTheme_Wood };
    MinimapTheme d[4] = { MinimapTheme_None, MinimapTheme_None, MinimapTheme_None, MinimapTheme_None };
    MinimapTheme* r = UninitCopy(s, s + 3, d);
    int ok = r == d + 3 && d[0] == MinimapTheme_Grass && d[1] == MinimapTheme_Earth && d[2] == MinimapTheme_Wood && d[3] == MinimapTheme_None;
    ok = ok && UninitCopy(s, s, d + 3) == d + 3;
    if (!ok) { std::printf("006433d0_TEST FAIL\n"); return 1; }
    std::printf("006433d0_TEST PASS\n");
    return 0;
}
