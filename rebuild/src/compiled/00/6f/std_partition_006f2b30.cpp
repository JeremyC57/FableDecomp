// std::__partition(CProng* first, CProng* last, CIsProngUsable pred, const bidirectional_iterator_tag&) -- STLport partition of the combat-ring prongs: usable prongs (free or dead occupier, not blocked) to the front
// Leaf: ??$__partition@PAVCProng@CDefendingCombatantInfo@@VCIsProngUsable@?A0xff009c84@@@std@@YIPAVCProng@CDefendingCombatantInfo@@PAV12@0VCIsProngUsable@?A0xff009c84@@ABUbidirectional_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2B30, 104 bytes, `ret 8` (/Gr: first, last in ecx/edx; pred, tag on the stack).
// Label correction: catalog "CDefendingCombatantInfo_PartitionProngs" -> std::__partition<CProng*, CIsProngUsable>
//   (the bidirectional overload used by std::partition on the defender's prong vector).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (the prong's occupier), std::swap<CProng> 0x006F15E0.
// Layout: CDefendingCombatantInfo::CProng (Ego_r.pdb, 0x1c): Blocked +0x00, Prong (C3DVector) +0x01, timer +0x10,
//   POccupier (CIntelligentPointer<CThingCreatureBase>) +0x14; the occupier's Dead bit is CThing +0x91 bit 0.
// Shape: STLport's two-loop __partition with `while (true) if (first == last) return first; else if (pred(*first))
//   ++first; else break;`; the anonymous-namespace predicate `(occupier == 0 || occupier->IsDead()) && !prong.Blocked`
//   inlines twice (bl = 1 is its shared `true`).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_COMBAT_PRONG_OCCUPIER_PASS26
#include "engine/CThingCreatureBase.h"
#include "engine/CDefendingCombatantInfo.h"
class CWorldMap;
class CAttackingCombatantInfo;
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#include "engine/CGetBestAttackerForProng.h"

inline bool CIsProngUsable::operator()(const CDefendingCombatantInfo::CProng& prong) const
{
    const CThingCreatureBase* occupier = prong.GetPOccupyingAttacker();
    return (occupier == 0 || occupier->IsDead()) && !prong.Blocked;
}

namespace std {

template<class T> void __fastcall swap(T& a, T& b);   // 0x006F15E0, std::iter_swap expanded down to its swap

template<class BidirectionalIter, class Predicate>
BidirectionalIter __fastcall __partition(BidirectionalIter first, BidirectionalIter last, Predicate pred,
                                         const bidirectional_iterator_tag&)
{
    while (true) {
        while (true)
            if (first == last)
                return first;
            else if (pred(*first))
                ++first;
            else
                break;
        --last;
        while (true)
            if (first == last)
                return first;
            else if (!pred(*last))
                --last;
            else
                break;
        swap(*first, *last);
        ++first;
    }
}

template CDefendingCombatantInfo::CProng* __fastcall __partition(CDefendingCombatantInfo::CProng* first, CDefendingCombatantInfo::CProng* last,
                                                                  CIsProngUsable pred, const bidirectional_iterator_tag&);
}