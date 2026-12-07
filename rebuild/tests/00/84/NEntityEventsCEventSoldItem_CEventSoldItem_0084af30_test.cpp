// Behaviour test for NEntityEvents::CEventSoldItem::CEventSoldItem(CThing&, CThing&, bool) (0x0084AF30): WorldFrame 0, the buyer and the
// item set through SetPItem (in member order), KillSoldItem stored; layout ThingBuyingItem +0x08, ItemSold +0x10, KillSoldItem +0x18.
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
class CEventSoldItem : public CEventBase { public:
    CEventSoldItem(CThing& thing_buying_item, CThing& item_sold, bool kill_sold_item)
        : ThingBuyingItem(&thing_buying_item), ItemSold(&item_sold), KillSoldItem(kill_sold_item) { }
    CIntelligentPointer<CThing> ThingBuyingItem; CIntelligentPointer<CThing> ItemSold; bool KillSoldItem; };
}
int main()
{
    CThing buyer, item;
    NEntityEvents::CEventSoldItem e(buyer, item, true);
    if ((char*)&e.ThingBuyingItem - (char*)&e != 8 || (char*)&e.ItemSold - (char*)&e != 0x10 || (char*)&e.KillSoldItem - (char*)&e != 0x18
        || sizeof(e) != 0x1C) { std::printf("0084af30_TEST FAIL\n"); return 1; }
    if (e.WorldFrame != 0 || e.ThingBuyingItem.PData != &buyer || e.ItemSold.PData != &item || g_set != 2 || g_setItem[0] != &buyer
        || g_setItem[1] != &item || !e.KillSoldItem) { std::printf("0084af30_TEST FAIL\n"); return 1; }
    NEntityEvents::CEventSoldItem e2(item, buyer, false);
    if (e2.ThingBuyingItem.PData != &item || e2.ItemSold.PData != &buyer || e2.KillSoldItem) { std::printf("0084af30_TEST FAIL\n"); return 1; }
    std::printf("0084af30_TEST PASS\n"); return 0;
}
