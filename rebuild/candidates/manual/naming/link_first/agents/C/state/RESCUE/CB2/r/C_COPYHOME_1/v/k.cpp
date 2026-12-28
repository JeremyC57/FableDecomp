#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
// std::remove_copy_if(NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last, NPlayerTargeting::CTargetPoint* result, CFilter_Bind2<CThingFilter_IsInFOV,CTargetPointFilter_IsStealableStockItem> pred) -- copy the target points that are not stealable shop stock inside the field of view to result; returns the new end
// Flags: /Gr
// Leaf: ??$remove_copy_if@PAVCTargetPoint@NPlayerTargeting@@PAV12@V?$CFilter_Bind2@VCThingFilter_IsInFOV@@VCTargetPointFilter_IsStealableStockItem@?A0x4d99c013@@@@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PAV12@00V?$CFilter_Bind2@VCThingFilter_IsInFOV@@VCTargetPointFilter_IsStealableStockItem@?A0x4d99c013@@@@@Z
// Retail: Fable.exe @ 0x00809D60, 213 bytes of code (/O2). Callees: CThingFilter_IsInFOV::operator()
// (const CTargetPoint&) 0x006A7380 (a 16-byte forwarder: `&tp.TargetingPosition` -> 0x006A7270; catalog label
// `_Cons_val<...EHeroMorphType...>` is a propagated name), CBaseIntelligentPointer::GetPItem 0x00A01B50,
// SetPItem 0x00A01B90, the const CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x004365B0,
// CTCStockItem::GetShopTC 0x007F4FC0.
// Shape: STLport `for (; first != last; ++first) if (!pred(*first)) { *result = *first; ++result; } return
// result;` over the 28-byte NPlayerTargeting::CTargetPoint (as in 0x00807B70). The 8-byte CFilter_Bind2
// (Ego_r.pdb: F1 CThingFilter_IsInFOV* +0, F2 CTargetPointFilter_IsStealableStockItem* +4) is
// `(*F1)(t) && (*F2)(t)`; the empty stock-item filter is inline: the thing's TCI_STOCK_ITEM (0x54) component
// bit (retail CThing UsingComponents bitset<274> at +0x20, Ego_r +0x20: word 2 bit 20), then the inline
// component lookup (CVectorMap at retail +0x44: LowerBound(&key), end read after it, `it == end || type < it->first`
// -> end, ->second; the landed CThingDeadCreature HasTC/GetTC forms),
// then GetShopTC() != 0 && CTCStockItem::Stealable (+0xD). /Gr: first=ecx, last=edx (spilled), result +
// the predicate's two pointers on the stack (`ret 0Ch`).
// Label correction: catalog `_Remove_if<CTargetPoint*,CFilter_Bind2<...>>` is the remove_copy_if half (the
// caller inlines find_if and calls this from the element after the hit).
// Name: the retail caller 0x00804020 binds this address under this spelling (STLport 4.6, the stock item filter in the anonymous namespace); engine/TargetingPlayerSupport.h.
// Shared headers now: the row had its own pointer, pair and class models in a namespace of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
//TOP
#define FABLE_RETAIL_CTCSTOCKITEM_TARGETING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/NPlayerTargeting.h"
#include "engine/CThingFilter_IsInFOV.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCStockItem.h"

namespace {
class CTargetPointFilter_IsStealableStockItem { public:   // as in engine/TargetingPlayerSupport.h
    FABLE_FORCEINLINE bool operator()(const NPlayerTargeting::CTargetPoint& point) const
    {
        const CThing& thing = *point.PThing.Get();
        const CTCStockItem* ptc_stock;
        if (thing.PeekTC(&ptc_stock) && ptc_stock->GetShopTC() && ptc_stock->IsStealable())
            return true;
        return false;
    }
};
}
typedef NPlayerTargeting::CTargetPoint Point;
typedef CFilter_Bind2<CThingFilter_IsInFOV, CTargetPointFilter_IsStealableStockItem> Pred;
namespace { class CThingFilter_IsTargetableBehind { public: typedef NPlayerTargeting::CTargetPoint argument_type; const CThing& Targeter;const CThing* PTargetedThing; bool operator()(const NPlayerTargeting::CTargetPoint&)const; }; }
namespace std { template<class P> class UN{protected:P _M_pred;public:bool operator()(const typename P::argument_type&x)const{return !_M_pred(x);}}; }
typedef CFilter_Bind2<CThingFilter_IsInFOV, std::UN<CThingFilter_IsTargetableBehind> > PredB;
template Point* __fastcall std::remove_copy_if<Point*, Point*, Pred>(Point*, Point*, Point*, Pred);
template Point* __fastcall std::remove_copy_if<Point*, Point*, PredB>(Point*, Point*, Point*, PredB);
