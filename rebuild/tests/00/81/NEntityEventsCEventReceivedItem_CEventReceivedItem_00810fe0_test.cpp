// Behaviour test for NEntityEvents::CEventReceivedItem::~CEventReceivedItem() (0x00810FE0; agent BEH35 port, virtual per Ego_r + FableWin): with KillReceivedItem set
// and the item alive (non-null, not dead), the item is killed (Kill(false)); a dead or missing item, or the flag clear, is left alone.
#include <cstdio>
class CThing { public: bool Dead; int Kills; bool LastArg; void Kill(bool b) { ++Kills; LastArg = b; } bool IsDead() const { return Dead; } };
template <class T> class CIntelligentPointer { public:
    T* PData; CIntelligentPointer(T* p) : PData(p) { } T* operator->() const { return PData; } bool operator!=(int) const { return PData != 0; } };
template <class T> bool IS_THING_ALIVE(const T& thing) { if (thing != 0) { if (!thing->IsDead()) return true; } return false; }
namespace NEntityEvents {
class CEventBase { public: CEventBase() : WorldFrame(0) { } virtual ~CEventBase() { } long WorldFrame; };
class CEventReceivedItem : public CEventBase { public:
    CEventReceivedItem(CThing& buyer, CThing& item, bool kill) : ThingGivingItem(&buyer), ItemReceived(&item), KillReceivedItem(kill) { }
    virtual ~CEventReceivedItem() { if (KillReceivedItem && IS_THING_ALIVE(ItemReceived)) ItemReceived->Kill(false); }
    CIntelligentPointer<CThing> ThingGivingItem; CIntelligentPointer<CThing> ItemReceived; bool KillReceivedItem; };
}
int main()
{
    CThing buyer = { false, 0, true }, item = { false, 0, true };
    { NEntityEvents::CEventReceivedItem e(buyer, item, true); }
    if (item.Kills != 1 || item.LastArg || buyer.Kills != 0) { std::printf("00810fe0_TEST FAIL\n"); return 1; }
    { NEntityEvents::CEventReceivedItem e(buyer, item, false); }
    if (item.Kills != 1) { std::printf("00810fe0_TEST FAIL\n"); return 1; }
    item.Dead = true; { NEntityEvents::CEventReceivedItem e(buyer, item, true); }
    if (item.Kills != 1) { std::printf("00810fe0_TEST FAIL\n"); return 1; }
    NEntityEvents::CEventBase* p = new NEntityEvents::CEventReceivedItem(buyer, buyer, true); delete p;
    if (buyer.Kills != 1) { std::printf("00810fe0_TEST FAIL\n"); return 1; }
    std::printf("00810fe0_TEST PASS\n");
    return 0;
}
