// std::sort(first, last, comp) over pair<EExpressionType, CExpressionSet::CEntry> -- introsort to depth 2*lg(n), then the final insertion sort
// Leaf: ??$sort@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008701D0, 82 bytes, `ret 4`, /Gr __fastcall.
// Identity: CExpressionSet::TransferBinaryIn 0x0086F680 and CExpressionSet::Add 0x0086F600 (both PDB names) sort their one member, Expressions
//   (Ego_r.pdb: CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >), with it, as do that map's Sort 0x00870230 and Update 0x00870250.
// Callees: __introsort_loop 0x008700A0, __final_insertion_sort 0x0086FE60.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?Sort_SElement12_008701d0@@YIXPAUSElement12@@0USCompare@@@Z.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
typedef CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> TExpressionLess;
template void __fastcall std::sort<TExpressionPair*, TExpressionLess>(TExpressionPair*, TExpressionPair*, TExpressionLess);
