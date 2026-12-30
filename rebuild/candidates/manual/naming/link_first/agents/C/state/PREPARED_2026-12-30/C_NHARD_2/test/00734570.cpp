// Links the row's object: CTCCombat::SetNextComboChainPos for the animation of an action. Expected: an animation without a stage (-777) ends the chain; else the place goes on by one (1 at the start), the chain is that of the animation, and it ends again when no animation can follow.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self, int, const void* action);
#pragma comment(linker, "/alternatename:@Row@12=?SetNextComboChainPos@CTCCombat@@QAEXABVCCombatActionBase@@@Z")
class CAnimComponentCombatComboChain { public: long Unused[2], Stage, Id; };
class CAnimationEntry { public: template <class T> void GetComponent(const T** component) const; long Data[4]; };
static CAnimComponentCombatComboChain g_chain; static CAnimationEntry g_entry;
template <class T> void CAnimationEntry::GetComponent(const T** component) const { CHECK(this == &g_entry); *component = &g_chain; }
template void CAnimationEntry::GetComponent(const CAnimComponentCombatComboChain**) const;                 // the callee is a member template: its name is spelled by the compiler
static char g_self[0x20], g_action[0x80]; static bool g_follows; static int g_asked; static long g_place, g_id;
#pragma comment(linker, "/alternatename:?HasAppropriateFollowingCombo@CTCCombat@@QBE_NABVCAnimationEntry@@@Z=@Follows@12")
extern "C" bool __fastcall Follows(const void* self, int, const void* entry) { CHECK(self == g_self && entry == &g_entry); ++g_asked; g_place = At<long>(self, 0xC); g_id = At<long>(self, 0x10); return g_follows; }
int main()
{
    static const long stages[3] = { -777, -773, 4 }, places[5] = { -777, -776, 0, 1, 7 }; int i, k, follows; At<void*>(g_action, 0x74) = &g_entry;
    for (follows = 0; follows < 2; ++follows) for (i = 0; i < 3; ++i) for (k = 0; k < 5; ++k) {
        std::memset(g_self, 0x22, sizeof g_self); At<long>(g_self, 0xC) = places[k]; g_chain.Stage = stages[i]; g_chain.Id = 55 + k; g_follows = follows != 0; g_asked = 0;
        Row(g_self, 0, g_action); long next = places[k] == -777 ? 1 : places[k] + 1;
        CHECK(g_asked == (i != 0)); if (i) { CHECK(g_place == next); CHECK(g_id == 55 + k); }
        CHECK(At<long>(g_self, 0xC) == (i && follows ? next : -777)); CHECK(At<long>(g_self, 0x10) == (i && follows ? 55 + k : -999)); CHECK(At<long>(g_self, 8) == 0x22222222 && At<long>(g_self, 0x14) == 0x22222222);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00734570_TEST PASS\n");
    return 0;
}
