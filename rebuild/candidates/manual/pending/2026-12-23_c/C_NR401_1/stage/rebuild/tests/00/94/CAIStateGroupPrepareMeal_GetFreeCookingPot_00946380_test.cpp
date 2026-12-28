// Behaviour test for 0x00946380, CAIStateGroup_PrepareMeal::GetFreeCookingPot. It links the row's object.
// std::find_if with CIsFreeCookingPot (0x009465E0, here the test's own) gets the list of the component 0x21 of the creature's home; the thing of the node that it finds is returned, null when it finds none, when there is no home, or when the home has no such component.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(x) if (!(x)) { std::printf("00946380_TEST FAIL line %d\n", __LINE__); return 1; }
int main();
class CTCBase; class CThing; class CThingObject; class CThingBuilding;
template <class T> class CIntelligentPointer;
struct Node { Node *Next, *Prev; long Pointer[2]; };
namespace std { template <class T> struct _Const_traits; template <class T, class C> struct _List_iterator { Node* At; _List_iterator(Node* at) : At(at) { } }; }
typedef std::_List_iterator<CIntelligentPointer<CThing>, std::_Const_traits<CIntelligentPointer<CThing> > > Iterator;
struct Component { long Type; void* Object; };
struct Building { char Before[0x20]; unsigned long Has[9]; Component *First, *Last, *End; char After[0x40]; };   // the table of a thing's components
struct Seats { char Before[0xc]; Node* Head; long After[4]; };
static Building g_building; static Component g_part[5]; static Seats g_seats; static Node g_head, g_one;
static void Build(bool has) { std::memset(&g_building, 0, sizeof g_building); g_part[0].Type = 5; g_part[1].Type = 0x21; g_part[1].Object = &g_seats; g_part[2].Type = 0x40; g_building.First = g_part; g_building.Last = g_part + 3; g_building.End = g_part + 4; g_building.Has[0] = 1ul << 5; g_building.Has[1] = has ? 2 : ~2ul; g_part[3].Type = g_part[4].Type = 0x99; g_part[3].Object = g_part[4].Object = 0; g_seats.Head = &g_head; g_head.Next = &g_one; g_head.Prev = &g_one; g_one.Next = &g_head; g_one.Prev = &g_head; }
static void Lose() { g_part[1].Type = 0x22; g_part[1].Object = 0; g_part[3].Object = &g_seats; }      // the bit is set but the type is missing in the table: the record behind the last one is taken

class CBaseObject;
class CBaseIntelligentPointer { public: void* Table; void* Item; CBaseObject* GetPItem() const; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)Item; }
class CIsFreeCookingPot { public: CIsFreeCookingPot(); };
static Node* g_found; static int g_calls; static Node *g_from, *g_to;
namespace std { template <class I, class P> I __fastcall find_if(I first, I last, P p); }
template <> Iterator __fastcall std::find_if<Iterator, CIsFreeCookingPot>(Iterator first, Iterator last, CIsFreeCookingPot) { ++g_calls; g_from = first.At; g_to = last.At; return Iterator(g_found ? g_found : last.At); }
class CAIStateGroup_PrepareMeal { friend int main(); private: CThing* GetFreeCookingPot() const; };
int main()
{
    static struct { char Before[0x168]; CBaseIntelligentPointer Home; char After[16]; } creature; static struct { char Before[0x18]; void* Creature; } brain; static void* group[16];
    brain.Creature = &creature; group[1] = &brain; g_one.Pointer[1] = 0x7000; g_head.Pointer[1] = 0x7777;
    const CAIStateGroup_PrepareMeal* meal = (const CAIStateGroup_PrepareMeal*)group;
    Build(true); creature.Home.Item = &g_building;
    g_found = &g_one; g_calls = 0; CHECK(meal->GetFreeCookingPot() == (CThing*)0x7000 && g_calls == 1 && g_from == &g_one && g_to == &g_head)
    g_found = 0; g_calls = 0; CHECK(meal->GetFreeCookingPot() == 0 && g_calls == 1)
    g_one.Pointer[1] = 0; g_found = &g_one; CHECK(meal->GetFreeCookingPot() == 0)
    g_one.Pointer[1] = 0x7000; Lose(); CHECK(meal->GetFreeCookingPot() == (CThing*)0x7000)
    g_calls = 0; Build(false); CHECK(meal->GetFreeCookingPot() == 0 && g_calls == 0)
    creature.Home.Item = 0; CHECK(meal->GetFreeCookingPot() == 0 && g_calls == 0)
    std::printf("00946380_TEST PASS\n");
    return 0;
}
