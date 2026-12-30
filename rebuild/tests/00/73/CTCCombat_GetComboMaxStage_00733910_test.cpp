// Links the row's object: CTCCombat::GetComboMaxStage: the highest stage of the running chain among the animations of the creature. Expected: 0 without a chain (-999) and when the search finds none (-777).
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" long __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetComboMaxStage@CTCCombat@@ABEJXZ")
class CGetMaxComboStage { public: long Stage, Id; CGetMaxComboStage(long stage, long id) : Stage(stage), Id(id) { } };
class CAnimationSet; class CAnimationEntry;
static const void *g_first = (void*)0x1000, *g_last = (void*)0x2000; static const void* g_set[2]; static char g_self[0x40], g_creature[4]; static long g_stage, g_max; static int g_looked;
namespace std {                                                      // the callee is a template: its name is spelled by the compiler
template <class A, class B> struct pair;
template <class I, class F> F __fastcall for_each(I first, I last, F f) { CHECK((void*)first == g_first && (void*)last == g_last); CHECK(f.Stage == -777 && f.Id == At<long>(g_self, 0x10)); ++g_looked; f.Stage = g_stage; f.Id = 0x99; return f; }
template CGetMaxComboStage __fastcall for_each(const pair<unsigned long, CAnimationEntry>*, const pair<unsigned long, CAnimationEntry>*, CGetMaxComboStage);
}
#pragma comment(linker, "/alternatename:?GetCombatAnimationSet@CThingCreatureBase@@QBEABVCAnimationSet@@XZ=@Set@4")
extern "C" const void* __fastcall Set(const void* self) { CHECK(self == g_creature); return g_set; }
int main()
{
    static const long chains[5] = { -999, -1000, 0, 3, -777 }, stages[5] = { -777, -776, 0, 4, 9 }; int i, k;
    std::memset(g_self, 0x11, sizeof g_self); At<void*>(g_self, 0x24) = g_creature; g_set[0] = g_first; g_set[1] = g_last;
    for (i = 0; i < 5; ++i) for (k = 0; k < 5; ++k) {
        At<long>(g_self, 0x10) = chains[i]; g_stage = stages[k]; g_looked = 0;
        CHECK(Row(g_self) == (i == 0 || k == 0 ? 0 : stages[k])); CHECK(g_looked == (i != 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00733910_TEST PASS\n");
    return 0;
}
