// Behaviour test for 0x0066000A: std::find_if over std::list<CIntelligentPointer<CThingAICreature> > with HasGuardProperty: the first node the predicate accepts, else the end
// linked with the row's own object; the predicate and the pointer's copy are the test's own functions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
struct SPointer { void* VTable; void* Object; };
struct SNode { SNode* Next; SNode* Previous; SPointer Creature; };
extern "C" SNode** __fastcall Function(SNode** result, int, SNode* first, SNode* last, long predicate);
#pragma comment(linker, "/alternatename:@Function@20=??$find_if@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@UHasGuardProperty@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@0@U10@0UHasGuardProperty@@@Z")
static SNode g_n[5]; static int g_copies, g_asked; static void* g_wanted;
extern "C" SPointer* __fastcall CopyPointer(SPointer* self, int, const SPointer* from) { ++g_copies; self->VTable = from->VTable; self->Object = from->Object; return self; }
extern "C" unsigned long __fastcall HasProperty(const void* self, int, SPointer creature) { CHECK(self != 0 && creature.Object >= g_n && creature.Object < g_n + 4); ++g_asked; return creature.Object == g_wanted ? 0xFFFFFF01 : 0xFFFFFF00; }
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingAICreature@@@@QAE@ABV0@@Z=@CopyPointer@12")
#pragma comment(linker, "/alternatename:??RHasGuardProperty@@QBE_NV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@HasProperty@16")
static void Find(int first, int last, void* wanted, int expected)
{
    SNode* result[2] = { 0, (SNode*)0x1234 }; g_copies = g_asked = 0; g_wanted = wanted;
    CHECK(Function(result, 0, g_n + first, g_n + last, 0) == result && result[0] == g_n + expected && result[1] == (SNode*)0x1234);
    int looked = expected == last ? last - first : expected - first + 1;
    CHECK(g_copies == looked && g_asked == looked);                            // one by one, and none behind the hit
}
int main()
{
    for (int i = 0; i < 4; ++i) { g_n[i].Next = g_n + i + 1; g_n[i + 1].Previous = g_n + i; g_n[i].Creature.Object = g_n + i; }                       // g_n[4] is the list's end node
    Find(0, 4, g_n, 0); Find(0, 4, g_n + 2, 2); Find(0, 4, g_n + 3, 3);
    Find(0, 4, 0, 4); Find(0, 2, g_n + 2, 2); Find(1, 4, g_n, 4); Find(4, 4, g_n, 4);
    printf(g_fails ? "0066000a_TEST FAIL\n" : "0066000a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
