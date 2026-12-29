// Links the row object: CAIStateGroup_EatAtTavern::IsStaffed: one living person of the creature's village works in the building of the state.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

enum ETCInterfaceType { T0 }; class CTCBase;
namespace std { template<class A, class B> struct pair { A first; B second; }; }
template<class K, class V> class CKeyPairCompareLess;
typedef std::pair<ETCInterfaceType, CTCBase*> TEntry;
static int g_wrong; static const void* g_villager; static void* g_village;
class CTCVillage; class CTCVillageMember { public: CTCVillage* GetPVillage() const; };
CTCVillage* CTCVillageMember::GetPVillage() const { if (this != g_villager) ++g_wrong; return (CTCVillage*)g_village; }
class CAIStateGroup_EatAtTavern { public: bool Run() const { return IsStaffed(); } protected: bool IsStaffed() const; };
static void* __fastcall Building(void*) { return (void*)0x01230000; }
struct Person { Person *next, *prev; void* table; unsigned long* thing; };
#define CHECK(x) if (!(x)) { printf("0096d2d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static void* table[15]; table[14] = (void*)Building;
    unsigned long group[2], brain[8], creature[40], people[3][96], village[12]; TEntry entries[3]; Person head, list[3]; int i;
    memset(creature, 0, sizeof creature); memset(people, 0, sizeof people);
    group[0] = (unsigned long)table; group[1] = (unsigned long)brain; brain[6] = (unsigned long)creature; creature[9] = 8; creature[17] = (unsigned long)entries; creature[18] = (unsigned long)(entries + 2);
    for (i = 0; i < 3; ++i) { entries[i].first = (ETCInterfaceType)(0x22 + i); entries[i].second = (CTCBase*)&entries[i]; }
    g_villager = &entries[1]; g_village = village; village[11] = (unsigned long)&head;
    for (i = 0; i < 3; ++i) { list[i].next = i < 2 ? &list[i + 1] : &head; list[i].thing = people[i]; people[i][0x174 / 4] = 0x01230004; ((unsigned char*)people[i])[0x91] = 0xFE; }
    head.next = list; const CAIStateGroup_EatAtTavern* state = (const CAIStateGroup_EatAtTavern*)group;
    CHECK(!state->Run())                                                       // all work elsewhere
    people[2][0x174 / 4] = 0x01230000; CHECK(state->Run())
    ((unsigned char*)people[2])[0x91] = 0xFF; CHECK(!state->Run())                // dead
    list[2].thing = 0; CHECK(!state->Run())
    people[0][0x174 / 4] = 0x01230000; CHECK(state->Run())
    g_village = 0; CHECK(!state->Run()); g_village = village;
    creature[9] = ~8UL; CHECK(!state->Run()); creature[9] = 8;
    head.next = &head; CHECK(!state->Run()); head.next = list;
    entries[1].first = (ETCInterfaceType)0x24; g_villager = &entries[2]; CHECK(state->Run() && g_wrong == 0)           // no entry of the kind: the end of the map is read
    printf("0096d2d0_TEST PASS\n");
    return 0;
}
