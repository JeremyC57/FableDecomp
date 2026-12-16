// CTCContainerRewardHero::OnDie() -- when the container thing dies, drop its rewards as an item-pickup container: unless its interface-0xA0 component already flags them handled (+0x10), and only while Enabled (+0x18) and the owner is neither a creature (type 2) nor type 13
// Leaf: ?OnDie@CTCContainerRewardHero@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074F080, length 95 bytes; vtable CTCSearchableContainer 0x012431F4 slot 13
// (slot 13 is OnDie across the TC vtables).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (the landed GetInterface family),
// CTCContainerRewardHero::CreateItemPickupContainer @ 0x0074EC50.
// Label: the manifest "CTCSearchableContainer::vfunc_13" is a slot placeholder; the body sits in the CTCContainerRewardHero
// code (0x0074E240..0x0074FCB0) and is inherited by CTCSearchableContainer. PDB CTCContainerRewardHero (0x20 bytes) has
// Enabled at +0x1c; retail reads +0x18 (the retail class is 4 bytes narrower), so the class is modelled on CTCBase.h.
// Shape: the thing's inline GetInterface(type, &out) of the landed 0x0075D8F0 (type 0xA0 -> bitset word 5 at +0x34, bit 0:
// `test byte ptr [edi+34h],1`; key in the `push ecx` slot; map pointer local in esi; a miss yields the end entry); the
// owner is a named local (edi); `if (GetInterface && flag) return;` then one `&&` chain on Enabled and the owner type byte.
#define FABLE_RETAIL_CTCBASE   // the polymorphic retail CTCBase (existing opt-in): the self is virtual (R11b)
#include "engine/CTCBase.h"

struct CTCComponent;

class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CTCRewardsHandled {                          // the interface-0xA0 component (class not established)
    unsigned char _pad[0x10];
    bool          m_handled;                        // +0x10
};

class CTCContainerRewardHero : public CTCBase { public:
    unsigned char _pad0c[0xc];
    bool          Enabled;                          // +0x18 (PDB +0x1c)
    protected: void CreateItemPickupContainer(); public:               // 0x0074EC50
    virtual void OnDie();
};

void CTCContainerRewardHero::OnDie()
{
    CThing* owner = ParentThing;
    const CTCRewardsHandled* handled;
    if (owner->PeekTC(TCI_SUMMONABLE_CREATURE, &handled) && handled->m_handled)
        return;
    if (Enabled && owner->GetType() != 2 && owner->GetType() != 0xd)
        CreateItemPickupContainer();
}