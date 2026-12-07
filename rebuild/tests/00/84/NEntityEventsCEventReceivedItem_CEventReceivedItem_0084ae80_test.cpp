// Behaviour test for NEntityEvents::CEventReceivedItem::CEventReceivedItem(CThing&, CThing&, bool) (0x0084AE80): WorldFrame 0, the giver and the
// item set through SetPItem (in member order), KillReceivedItem stored; layout ThingGivingItem +0x08, ItemReceived +0x10, KillReceivedItem +0x18.
#include <cstdio>
class CThing { public: int Id; };
static int g_set = 0; static CThing* g_setItem[2];
#pragma pack(push, 1)
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer() : PData(0) { }
    virtual ~CBaseIntelligentPointer() { }
    void SetPItem(CThing* item) { if (g_set < 2) g_setItem[g_set] = item; ++g_set; PData = item; }
    CThing* PData; };
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* pointer) { SetPItem(pointer); } };
#pragma pack(pop)
namespace NEntityEvents {
class CEventBase { public: CEventBase() : WorldFrame(0) { } virtual ~CEventBase() { } long WorldFrame; };
class CEventReceivedItem : public CEventBase { public:
    CEventReceivedItem(CThing& thing_giving_item, CThing& item_received, bool kill_received_item)
        : ThingGivingItem(&thing_giving_item), ItemReceived(&item_received), KillReceivedItem(kill_received_item) { }
    CIntelligentPointer<CThing> ThingGivingItem; CIntelligentPointer<CThing> ItemReceived; bool KillReceivedItem; };
}
int main()
{
    CThing buyer, item;
    NEntityEvents::CEventReceivedItem e(buyer, item, true);
    if ((char*)&e.ThingGivingItem - (char*)&e != 8 || (char*)&e.ItemReceived - (char*)&e != 0x10 || (char*)&e.KillReceivedItem - (char*)&e != 0x18
        || sizeof(e) != 0x1C) { std::printf("0084ae80_TEST FAIL\n"); return 1; }
    if (e.WorldFrame != 0 || e.ThingGivingItem.PData != &buyer || e.ItemReceived.PData != &item || g_set != 2 || g_setItem[0] != &buyer
        || g_setItem[1] != &item || !e.KillReceivedItem) { std::printf("0084ae80_TEST FAIL\n"); return 1; }
    NEntityEvents::CEventReceivedItem e2(item, buyer, false);
    if (e2.ThingGivingItem.PData != &item || e2.ItemReceived.PData != &buyer || e2.KillReceivedItem) { std::printf("0084ae80_TEST FAIL\n"); return 1; }
    std::printf("0084ae80_TEST PASS\n"); return 0;
}
