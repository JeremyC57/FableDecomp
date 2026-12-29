// Links the row's object: std::vector<CIntelligentPointer<const CThing> >::erase(first, last). The elements behind the range move forward through GetPItem and SetPItem (bound here), the
// vacated places are destroyed in order through the class table (flags 0), the end moves back and the first iterator is returned.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { Ptr *first, *last, *end; };
extern "C" Ptr* __fastcall Row(Vec* self, int, Ptr* first, Ptr* last);   // the row's function
#pragma comment(linker, "/alternatename:@Row@16=?erase@?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV3@0@Z")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
static Ptr g_room[12]; static Ptr* g_gone[12]; static int g_goneCount = 0, g_sets = 0; static Vec g_vec;
static void* __fastcall Delete(Ptr* self, int, unsigned int flags)
{
    CHECK(flags == 0); if (g_goneCount < 12) g_gone[g_goneCount] = self; ++g_goneCount; self->Item = 0; return self;
}
static void* g_table[1] = { (void*)Delete };
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { ++g_sets; self->Item = item; }
int main()
{
    int size, from, to, i;
    for (size = 0; size <= 7; ++size) for (from = 0; from <= size; ++from) for (to = from; to <= size; ++to) {
        for (i = 0; i < 12; ++i) { g_room[i].Table = g_table; g_room[i].Item = (void*)(0x100 + i); g_gone[i] = 0; }
        g_vec.first = g_room + 1; g_vec.last = g_room + 1 + size; g_vec.end = g_room + 10; g_goneCount = g_sets = 0;
        CHECK(Row(&g_vec, 0, g_room + 1 + from, g_room + 1 + to) == g_room + 1 + from);
        int count = to - from, left = size - count;
        CHECK(g_vec.first == g_room + 1 && g_vec.last == g_room + 1 + left && g_vec.end == g_room + 10);
        CHECK(g_goneCount == count && g_sets == size - to);
        for (i = 0; i < count; ++i) CHECK(g_gone[i] == g_room + 1 + left + i);
        for (i = 0; i < left; ++i) CHECK(g_room[1 + i].Item == (void*)(0x101 + (i < from ? i : i + count)));
        for (i = 0; i < 12; ++i) if (i < 1 + left || i >= 1 + size) CHECK(g_room[i].Table == g_table && (i >= 1 && i < 1 + left || g_room[i].Item == (void*)(0x100 + i)));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00738d70_TEST PASS\n");
    return 0;
}
