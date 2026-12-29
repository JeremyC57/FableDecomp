// Takes in the source of the row, whose class stands in the unnamed namespace of that file: std::find_if: the first entry whose thing is the one of the predicate.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/80/std_findif_0080e2a0.cpp"
static int g_live, g_wrong; static const void* g_at[16];
static void Born(const void* p) { ++g_live; for (int i = 0; i < 16; ++i) if (!g_at[i]) { g_at[i] = p; return; } ++g_wrong; }
static void Dies(const void* p) { --g_live; for (int i = 0; i < 16; ++i) if (g_at[i] == p) { g_at[i] = 0; return; } ++g_wrong; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Born(this); ((void**)this)[1] = 0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Dies(this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { ((void**)this)[1] = item; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((void**)this)[1]; }
#define CHECK(x) if (!(x)) { std::printf("0080e2a0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned long things[10][4]; struct Entry { void* table; void* item; long number; } entries[9]; CThingEntry* first = (CThingEntry*)entries;
    CHECK(sizeof(CThingEntry) == 12 && sizeof(CIsFirstElementEqualTo) == 8)
    for (int i = 0; i < 9; ++i) { entries[i].table = 0; entries[i].item = things[i]; entries[i].number = i; }
    for (int n = 0; n <= 9; ++n) for (int want = 0; want < 10; ++want) {
        { CIsFirstElementEqualTo equal; equal.Value.SetPItem((CBaseObject*)things[want]); CHECK(std::find_if(first, first + n, equal) == first + (want < n ? want : n)) CHECK(g_live == 1) }
        CHECK(g_live == 0 && g_wrong == 0)
    }
    entries[2].item = entries[6].item = 0;                                        // two empty ones: the first is found
    { CIsFirstElementEqualTo equal; CHECK(std::find_if(first, first + 9, equal) == first + 2 && std::find_if(first + 3, first + 9, equal) == first + 6 && std::find_if(first + 7, first + 9, equal) == first + 9) }
    CHECK(g_live == 0 && g_wrong == 0)
    std::printf("0080e2a0_TEST PASS\n");
    return 0;
}
