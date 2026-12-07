// Behaviour test for NEntityEvents::CEventSoldItem::~CEventSoldItem() (0x00811040; agent BEH35 port, virtual per Ego_r + FableWin): with KillSoldItem set
// and the item alive (non-null, not dead), the item is killed (Kill(false)); a dead or missing item, or the flag clear, is left alone.
#include <cstdio>
class CThing { public: bool Dead; int Kills; bool LastArg; void Kill(bool b) { ++Kills; LastArg = b; } bool IsDead() const { return Dead; } };
template <class T> class CIntelligentPointer { public:
    T* PData; CIntelligentPointer(T* p) : PData(p) { } T* operator->() const { return PData; } bool operator!=(int) const { return PData != 0; } };
template <class T> bool IS_THING_ALIVE(const T& thing) { if (thing != 0) { if (!thing->IsDead()) return true; } return false; }
namespace NEntityEvents {
class CEventBase { public: CEventBase() : WorldFrame(0) { } virtual ~CEventBase() { } long WorldFrame; };
class CEventSoldItem : public CEventBase { public:
    CEventSoldItem(CThing& buyer, CThing& item, bool kill) : ThingBuyingItem(&buyer), ItemSold(&item), KillSoldItem(kill) { }
    virtual ~CEventSoldItem() { if (KillSoldItem && IS_THING_ALIVE(ItemSold)) ItemSold->Kill(false); }
    CIntelligentPointer<CThing> ThingBuyingItem; CIntelligentPointer<CThing> ItemSold; bool KillSoldItem; };
}
int main()
{
    CThing buyer = { false, 0, true }, item = { false, 0, true };
    { NEntityEvents::CEventSoldItem e(buyer, item, true); }
    if (item.Kills != 1 || item.LastArg || buyer.Kills != 0) { std::printf("00811040_TEST FAIL\n"); return 1; }
    { NEntityEvents::CEventSoldItem e(buyer, item, false); }
    if (item.Kills != 1) { std::printf("00811040_TEST FAIL\n"); return 1; }
    item.Dead = true; { NEntityEvents::CEventSoldItem e(buyer, item, true); }
    if (item.Kills != 1) { std::printf("00811040_TEST FAIL\n"); return 1; }
    NEntityEvents::CEventBase* p = new NEntityEvents::CEventSoldItem(buyer, buyer, true); delete p;
    if (buyer.Kills != 1) { std::printf("00811040_TEST FAIL\n"); return 1; }
    std::printf("00811040_TEST PASS\n");
    return 0;
}
