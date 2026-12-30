// Links the row's object: CCombatManager::RegisterSequence puts the pair of the name and the creator into the map at +4; the copy of the name and the name itself are destroyed.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self, int, void* creator, const char* name);
#pragma comment(linker, "/alternatename:@Row@16=?RegisterSequence@CCombatManager@@AAEXP6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@ZVCCharString@@@Z")
static long g_self[8]; static int g_step; static void *g_name, *g_copy, *g_creator; static const char* g_text;
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
extern "C" void* __fastcall Copy(void** self, int, const char* const* from) { CHECK(g_step++ == 0); CHECK(*from == g_text); g_name = (void*)from; g_copy = self; *self = (void*)*from; return self; }
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@2@@Z=@Insert@16")
extern "C" void* __fastcall Insert(void* self, int, void** result, void* const* pair)
{ CHECK(g_step++ == 1); CHECK(self == g_self + 1); CHECK(pair == g_copy); CHECK(pair[0] == g_text && pair[1] == g_creator); result[0] = result[1] = (void*)0x55555555; return result; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Drop@4")
extern "C" void __fastcall Drop(void* self) { CHECK(self == (g_step == 2 ? g_copy : g_name)); CHECK(g_step == 2 || g_step == 3); ++g_step; }
int main()
{
    int i; for (i = 0; i < 5; ++i) { g_text = "name" + i; g_creator = (void*)(0x1000 + i); g_step = 0; Row(g_self, 0, g_creator, g_text); CHECK(g_step == 4); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006eab60_TEST PASS\n");
    return 0;
}
