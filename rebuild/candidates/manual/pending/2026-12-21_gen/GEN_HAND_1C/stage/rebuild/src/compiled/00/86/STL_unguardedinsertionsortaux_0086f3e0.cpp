// std::__unguarded_insertion_sort_aux(first, last, T*, comp) over pair<EExpressionType, CExpressionSet::CEntry> -- insertion-sort pass with no lower-bound test
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@00V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086F3E0, 103 bytes, `ret 8`, /Gr __fastcall.
// Identity: the element is pair<EExpressionType, CExpressionSet::CEntry> (12 bytes, signed key). CExpressionSet::TransferBinaryIn 0x0086F680 and
//   CExpressionSet::Add 0x0086F600 (both PDB names) sort their one member, Expressions (Ego_r.pdb: CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >),
//   through std::sort 0x008701D0, and this body is in that sort's call tree.
// Callees: none. Callers: __final_insertion_sort 0x0086FE60 and __unguarded_insertion_sort 0x0086F8A0.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$__unguarded_insertion_sort_aux@PAU?$pair@JVCLongMapValue8@@@std@@U12@V?$CKeyPairCompareLess@JVCLongMapValue8@@@@@std@@YIXPAU?$pair@JVCLongMapValue8@@@0@00V?$CKeyPairCompareLess@JVCLongMapValue8@@@@@Z.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
typedef CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> TExpressionLess;
template void __fastcall std::__unguarded_insertion_sort_aux<TExpressionPair*, TExpressionPair, TExpressionLess>(TExpressionPair*, TExpressionPair*, TExpressionPair*, TExpressionLess);
