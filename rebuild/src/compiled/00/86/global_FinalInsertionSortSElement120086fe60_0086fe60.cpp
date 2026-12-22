// std::__final_insertion_sort(first, last, comp) over pair<EExpressionType, CExpressionSet::CEntry> -- insertion sort of the first 16, unguarded pass over the rest
// Leaf: ??$__final_insertion_sort@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086FE60, 80 bytes, `ret 4`, /Gr __fastcall.
// Identity: the element is pair<EExpressionType, CExpressionSet::CEntry> (12 bytes, signed key). CExpressionSet::TransferBinaryIn 0x0086F680 and
//   CExpressionSet::Add 0x0086F600 (both PDB names) sort their one member, Expressions (Ego_r.pdb: CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >),
//   through std::sort 0x008701D0, and this body is in that sort's call tree.
// Callees: __insertion_sort 0x0086FAC0, __unguarded_insertion_sort_aux 0x0086F3E0. Caller: std::sort 0x008701D0.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?FinalInsertionSort_SElement12_0086fe60@@YIXPAUSElement12@@0USCompare@@@Z.
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
typedef CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> TExpressionLess;
template void __fastcall std::__final_insertion_sort<TExpressionPair*, TExpressionLess>(TExpressionPair*, TExpressionPair*, TExpressionLess);
