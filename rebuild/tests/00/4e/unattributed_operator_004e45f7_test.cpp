// Behaviour test for 0x004E45F7 CThunderBattleDef::operator=, linked with the row's object: the base's assignment once, on the same two objects, then
// the four members at +0x3C to +0x48, and nothing else.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CParentDefClassBase { public: CParentDefClassBase& operator=(const CParentDefClassBase& other); };
class CThunderBattleDef { public: CThunderBattleDef& operator=(const CThunderBattleDef& other); long Words[0x4C / 4]; };
static int g_bases = 0; static const void *g_this = 0, *g_other = 0; static long g_first = 0;
CParentDefClassBase& CParentDefClassBase::operator=(const CParentDefClassBase& other)
{
    ++g_bases; g_this = this; g_other = &other; g_first = ((long*)this)[15];
    return *this;
}
int main()
{
    CThunderBattleDef a[2], b[2];
    int i;
    for (i = 0; i < 0x4C / 4; ++i) { a[0].Words[i] = 100 + i; a[1].Words[i] = 200 + i; b[0].Words[i] = 300 + i; b[1].Words[i] = 400 + i; }
    CThunderBattleDef* r = &(a[0] = b[0]);
    CHECK(r == &a[0]); CHECK(g_bases == 1 && g_this == &a[0] && g_other == &b[0]); CHECK(g_first == 115);     // the base comes first
    for (i = 0; i < 0x4C / 4; ++i) {
        CHECK(a[0].Words[i] == (i < 15 ? 100 + i : 300 + i));
        CHECK(a[1].Words[i] == 200 + i && b[0].Words[i] == 300 + i && b[1].Words[i] == 400 + i);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("004e45f7_TEST PASS\n");
    return 0;
}
