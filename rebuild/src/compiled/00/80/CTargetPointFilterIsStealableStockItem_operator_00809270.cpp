// CTargetPointFilter_IsStealableStockItem::operator()(const NPlayerTargeting::CTargetPoint& point) -- true when the target point's thing is shop stock (stock-item component) that belongs to a shop and is flagged stealable
// Leaf: ??RCTargetPointFilter_IsStealableStockItem@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00809270, 89 bytes (+ int3 padding), __fastcall (`this` unused: the
//   filter is empty), `ret 4`.
// Name: Ego_r.pdb `anonymous namespace'::CTargetPointFilter_IsStealableStockItem` (NPlayerTargeting TU, _anon_58ED6966);
//   the same body is inlined into the landed remove_copy_if 0x00809D60. The catalog's "CTCStockItem_IsSpecialItem" is
//   descriptive.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the const CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
//   0x004365B0, CTCStockItem::GetShopTC 0x007F4FC0.
// Layout: retail CThing UsingComponents bitset +0x20 (TCI_STOCK_ITEM 0x54 = word 2 bit 20), components CVectorMap +0x44
//   (entries {type, component}); CTCStockItem Stealable +0x0D.
// Shape: the landed 0x00809D60 HasTC / GetTC forms -- HasTC as `if (bit) return true; return false;` (the masked
//   `test dword ptr`), GetTC with the key homed in the dead `point` argument slot, `it == end || type < it->first ? end
//   : it` with end read after the lookup; then `GetShopTC() != 0 && Stealable` as `if (..) return true;` inside the
//   HasTC block and one shared `return false` (the `mov al,1` / shared `xor al,al` tail; `return a && b` gives
//   `mov eax,1` and an early `return false` duplicates the epilogue).
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CThingComponentMap;
class CTCBase;
class CTCShop;


class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[9];                     // +0x20 bitset<274>
    CThingComponentMap Components;                                    // +0x44
    FABLE_FORCEINLINE bool HasTC(ETCInterfaceType type) const
    {
        if (UsingComponents[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(ETCInterfaceType type) const
    {
        ETCInterfaceType key = type;
        const CThingComponentMap* map = &Components;
        CThingComponentMap::const_iterator it = map->LowerBound(key);
        CThingComponentMap::const_iterator end = map->end();
        return (it == end || type < it->first ? end : it)->second;
    }
};
class CTCStockItem { public:
    unsigned char _pad00[0xc];
    bool ForSale;                                         // +0x0C
    bool Stealable;                                       // +0x0D
    bool Initialised;                                     // +0x0E
    long Price;                                           // +0x10
    CTCShop* GetShopTC() const;                           // 0x007F4FC0
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: 
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
#include "engine/C3DVector.h"
namespace NPlayerTargeting {
class CTargetPoint { public:                                     // 0x1c bytes
    CIntelligentPointer<CThing> PThing;                   // +0x00
    long Index;                                           // +0x08
    C3DVector TargetingPosition;                          // +0x0C
    long FrameRejected;                                   // +0x18
};
}
using NPlayerTargeting::CTargetPoint;

namespace {
struct CTargetPointFilter_IsStealableStockItem {
    bool operator()(const CTargetPoint& point) const;
};
}

bool CTargetPointFilter_IsStealableStockItem::operator()(const CTargetPoint& point) const
{
    const CThing* thing = point.PThing.GetPItem();
    if (thing->HasTC(TCI_STOCK_ITEM)) {
        const CTCStockItem* item = (const CTCStockItem*)thing->GetTC(TCI_STOCK_ITEM);
        if (item->GetShopTC() != 0 && item->Stealable)
            return true;
    }
    return false;
}