// Behaviour test for 0x0080F240 CTCNymph::MakeSummonedCreaturesImmuneToTrap, linked with the row's object: the trap learns of the thing of every
// pointer in the list of all summoned creatures, in order.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CBaseObject;
class CThing { public: int id; };
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; };
template <class T> class CIntelligentPointer;
namespace std { template <class T> class allocator; template <class T, class A = allocator<T> > class list { public: void* _M_node; }; }
class CTCAISummon { public: static std::list<CIntelligentPointer<CThing> >& __fastcall GetAllSummonedCreatures(); };
class CTCTrapBase { public: void SetThingAsImmune(CThing& thing); };
class CTCNymph { public: static void __fastcall MakeSummonedCreaturesImmuneToTrap(CTCTrapBase* trap); };
struct Node { Node* next; Node* prev; long table; CBaseObject* object; };
static Node g_sentinel; static std::list<CIntelligentPointer<CThing> > g_list; static int g_lists = 0, g_things = 0; static const void *g_trap = 0, *g_immune[8];
std::list<CIntelligentPointer<CThing> >& __fastcall CTCAISummon::GetAllSummonedCreatures() { ++g_lists; return g_list; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return ((const Node*)((const char*)this - 8))->object; }
void CTCTrapBase::SetThingAsImmune(CThing& thing) { g_trap = this; if (g_things < 8) g_immune[g_things] = &thing; ++g_things; }
int main()
{
    CTCTrapBase trap; CThing things[3]; Node n[3];
    g_list._M_node = &g_sentinel; g_sentinel.next = g_sentinel.prev = &g_sentinel; g_sentinel.object = 0;
    CTCNymph::MakeSummonedCreaturesImmuneToTrap(&trap);              // an empty list
    CHECK(g_lists == 1 && g_things == 0);
    for (int i = 0; i < 3; ++i) { n[i].next = i == 2 ? &g_sentinel : &n[i + 1]; n[i].prev = i == 0 ? &g_sentinel : &n[i - 1]; n[i].table = 0; n[i].object = (CBaseObject*)&things[2 - i]; }
    g_sentinel.next = &n[0]; g_sentinel.prev = &n[2];
    CTCNymph::MakeSummonedCreaturesImmuneToTrap(&trap);
    CHECK(g_lists == 2 && g_things == 3 && g_trap == &trap); CHECK(g_immune[0] == &things[2] && g_immune[1] == &things[1] && g_immune[2] == &things[0]);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0080f240_TEST PASS\n");
    return 0;
}
