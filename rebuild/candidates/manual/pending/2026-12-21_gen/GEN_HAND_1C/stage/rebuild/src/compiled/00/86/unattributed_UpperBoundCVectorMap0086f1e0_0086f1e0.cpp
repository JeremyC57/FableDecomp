// CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >::UpperBound(const EExpressionType& key) const -- first entry whose key is above `key`
// Leaf: ?UpperBound@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QBEPBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@ABW4EExpressionType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086F1E0, 82 bytes, thiscall `ret 4`.
// Identity: its only caller is CExpressionSet::GetRandomExpression 0x0086F510 (Ego_r.pdb, a const member), right after the const LowerBound 0x0086F180
//   (landed) of the same map, Expressions. The spelling is the landed LowerBound's with UpperBound.
// Body: engine/CVectorMap.h's UpperBound body opt-in.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?UpperBound_CVectorMap_0086f1e0@CVectorMap_0086f1e0@@QAEPAUSEntry@@ABJ@Z.
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
template CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> >::const_iterator
    CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> >::UpperBound(const EExpressionType&) const;
