// Takes in the source of the row, whose class stands in the unnamed namespace of that file: CThingFilter_IsAffectedByObstructions: false only for a creature in mode 0x5F.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/7f/CThingFilterIsAffectedByObstructions_operator_007fda20.cpp"
static const void* g_manager; static int g_bad; static long g_type;
struct TMode { void* table; }; static TMode g_mode;
static unsigned long __fastcall Kind(void* mode) { if (mode != (void*)&g_mode) ++g_bad; return g_type; }
static void* g_table[2] = { 0, (void*)Kind };
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const { if ((const void*)this != g_manager) ++g_bad; g_mode.table = g_table; return *(CModeBase*)&g_mode; }
#define CHECK(x) if (!(x)) { std::printf("007fda20_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned long thing[64], manager[8], other[2][8]; struct Entry { long key; void* tc; } entries[3];
    entries[0].key = 0x30; entries[0].tc = other[0]; entries[1].key = 0x31; entries[1].tc = manager; entries[2].key = 0x32; entries[2].tc = other[1]; g_manager = manager;
    thing[17] = (unsigned long)entries; thing[18] = (unsigned long)(entries + 3); const CThing& it = *(const CThing*)thing; CThingFilter_IsAffectedByObstructions filter;
    for (g_type = 0; g_type < 0x100; ++g_type) {
        thing[9] = 0xFFFDFFFF; CHECK(filter(it) == true)                        // no mode manager
        thing[9] = 0x20000; CHECK(filter(it) == (g_type != 0x5f))
    }
    CHECK(g_bad == 0)
    std::printf("007fda20_TEST PASS\n");
    return 0;
}
