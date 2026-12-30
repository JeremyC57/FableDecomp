// Links the row's object: CTCCombat::HasAppropriateFollowingCombo. Expected: no for an animation without a chain (-999); else what the search in the creature's animations says, asked with the chain of the animation, the place in the running chain and its highest stage (0 without one).
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(const void* self, int, const void* entry);
#pragma comment(linker, "/alternatename:@Row@12=?HasAppropriateFollowingCombo@CTCCombat@@QBE_NABVCAnimationEntry@@@Z")
class CAnimComponentCombatComboChain { public: long Unused[2], Stage, Id; };
class CAnimationEntry { public: template <class T> void GetComponent(const T** component) const; long Data[4]; };
static CAnimComponentCombatComboChain g_chain; static CAnimationEntry g_entry;
template <class T> void CAnimationEntry::GetComponent(const T** component) const { CHECK(this == &g_entry); *component = &g_chain; }
template void CAnimationEntry::GetComponent(const CAnimComponentCombatComboChain**) const;                 // the callee is a member template: its name is spelled by the compiler
class CGetMaxComboStage { public: long Stage, Id; CGetMaxComboStage(long stage, long id) : Stage(stage), Id(id) { } };
class CAnimationSet; 
static const void *g_first = (void*)0x1000, *g_last = (void*)0x2000; static const void* g_set[2]; static char g_self[0x40], g_creature[4]; static long g_stage, g_max; static int g_looked;
namespace std {                                                      // the callee is a template: its name is spelled by the compiler
template <class A, class B> struct pair;
template <class I, class F> F __fastcall for_each(I first, I last, F f) { CHECK((void*)first == g_first && (void*)last == g_last); CHECK(f.Stage == -777 && f.Id == At<long>(g_self, 0x10)); ++g_looked; f.Stage = g_stage; f.Id = 0x99; return f; }
template CGetMaxComboStage __fastcall for_each(const pair<unsigned long, CAnimationEntry>*, const pair<unsigned long, CAnimationEntry>*, CGetMaxComboStage);
}
#pragma comment(linker, "/alternatename:?GetCombatAnimationSet@CThingCreatureBase@@QBEABVCAnimationSet@@XZ=@Set@4")
extern "C" const void* __fastcall Set(const void* self) { CHECK(self == g_creature); return g_set; }
class CIsCombatAnimAppropriateFollowingCombo { public: const CAnimComponentCombatComboChain* Chain; long Place, Max; };
class CAnimationSet { public: template <class P> bool IsAppropriateEntryExisting(const P& predicate) const; };
static bool g_exists; static int g_asked;
template <class P> bool CAnimationSet::IsAppropriateEntryExisting(const P& p) const { CHECK((void*)this == g_set); CHECK(p.Chain == &g_chain && p.Place == At<long>(g_self, 0xC) && p.Max == g_max); ++g_asked; return g_exists; }
template bool CAnimationSet::IsAppropriateEntryExisting(const CIsCombatAnimAppropriateFollowingCombo&) const;
int main()
{
    static const long chains[4] = { -999, -998, 0, 3 }, stages[4] = { -777, -773, 0, 4 }; int i, k, own, exists;
    std::memset(g_self, 0x11, sizeof g_self); At<void*>(g_self, 0x24) = g_creature; g_set[0] = g_first; g_set[1] = g_last; g_chain.Stage = 0x12;
    for (exists = 0; exists < 2; ++exists) for (own = 0; own < 4; ++own) for (i = 0; i < 4; ++i) for (k = 0; k < 4; ++k) {
        At<long>(g_self, 0x10) = chains[i]; At<long>(g_self, 0xC) = 10 * i + k; g_chain.Id = chains[own]; g_stage = stages[k]; g_max = i == 0 || k == 0 ? 0 : stages[k]; g_exists = exists != 0; g_looked = g_asked = 0;
        CHECK(Row(g_self, 0, &g_entry) == (own != 0 && g_exists)); CHECK(g_asked == (own != 0)); CHECK(g_looked == (own != 0 && i != 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00733950_TEST PASS\n");
    return 0;
}
