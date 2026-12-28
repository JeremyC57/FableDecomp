// Behaviour test for 0x009431E0, CAIStateGroup_WorkAtSchool::GetRandomOccupiedSeatInBuilding. It links the row's object.
// std::for_each with CAddOccupiedSeatToList (0x00943990, here the test's own) gets the seat list of the component 0x21 of the building and fills a vector of 0 to 5 seats.
// The seat with the number (the next world seed) modulo (the seats) is returned; the seed is stepped once, and only when there are seats; the memory of the vector is freed. Without the component, or with an empty vector, the result is null.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(x) if (!(x)) { std::printf("009431e0_TEST FAIL line %d\n", __LINE__); return 1; }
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

static unsigned long g_seed; static int g_seedCalls, g_turns, g_count, g_eachCalls; static Node *g_from, *g_to; static bool g_empty; static CThingObject** g_memory;
class CAIStateGroupBase { protected: unsigned long* GetPWorldSeed() const; };
unsigned long* CAIStateGroupBase::GetPWorldSeed() const { ++g_seedCalls; return &g_seed; }
class CAIStateGroup_WorkAtSchool : public CAIStateGroupBase { friend int main(); protected: CThingObject* GetRandomOccupiedSeatInBuilding(CThingBuilding& building) const; };
long __fastcall GFROR13(unsigned long value) { ++g_turns; return (long)(value >> 13 | value << 19); }
struct Vector { CThingObject **First, **Last, **End; };
class CAddOccupiedSeatToList { public: Vector* List; CAddOccupiedSeatToList(const CAddOccupiedSeatToList& o) : List(o.List) { } };
namespace std { template <class I, class F> F __fastcall for_each(I first, I last, F f); }
template <> CAddOccupiedSeatToList __fastcall std::for_each<Iterator, CAddOccupiedSeatToList>(Iterator first, Iterator last, CAddOccupiedSeatToList add)
{
    ++g_eachCalls; g_from = first.At; g_to = last.At; Vector* v = add.List; g_empty = v->First == 0 && v->Last == 0 && v->End == 0;
    if (g_count >= 0) { v->First = g_memory = (CThingObject**)std::malloc(32); v->Last = v->First + g_count; v->End = v->First + 8; for (int i = 0; i < g_count; ++i) v->First[i] = (CThingObject*)(0x5000 + 16 * i); }
    return add;
}
int main()
{
    static CAIStateGroup_WorkAtSchool group;
    for (g_count = -1; g_count <= 5; ++g_count) for (int turn = 0; turn < 20; ++turn) {
        Build(true); g_seed = 12345u * turn + 7u; unsigned long next = g_seed * 0x24a1u + 0x24dfu; next = next >> 13 | next << 19; unsigned long old = g_seed;
        g_seedCalls = g_turns = g_eachCalls = 0;
        CThingObject* seat = group.GetRandomOccupiedSeatInBuilding(*(CThingBuilding*)&g_building);
        CHECK(g_eachCalls == 1 && g_from == &g_one && g_to == &g_head && g_empty)
        if (g_count > 0) CHECK(seat == (CThingObject*)(0x5000 + 16 * (next % g_count)) && g_seed == next && g_seedCalls == 1 && g_turns == 1)
        if (g_count <= 0) CHECK(seat == 0 && g_seed == old && g_turns == 0)
    }
    g_count = 1; Build(true); Lose(); CHECK(group.GetRandomOccupiedSeatInBuilding(*(CThingBuilding*)&g_building) == (CThingObject*)0x5000)
    Build(false); g_eachCalls = 0; g_count = 3;
    CHECK(group.GetRandomOccupiedSeatInBuilding(*(CThingBuilding*)&g_building) == 0 && g_eachCalls == 0)
    std::printf("009431e0_TEST PASS\n");
    return 0;
}
