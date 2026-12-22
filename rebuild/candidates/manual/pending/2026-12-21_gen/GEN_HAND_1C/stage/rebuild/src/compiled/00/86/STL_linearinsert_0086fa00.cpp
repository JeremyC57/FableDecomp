// std::__linear_insert(first, last, value, comp) over pair<EExpressionType, CExpressionSet::CEntry> -- one insertion-sort step
// Leaf: ??$__linear_insert@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@0U10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086FA00, 91 bytes, `ret 10h`, /Gr __fastcall.
// Identity: the element is pair<EExpressionType, CExpressionSet::CEntry> (12 bytes, signed key). CExpressionSet::TransferBinaryIn 0x0086F680 and
//   CExpressionSet::Add 0x0086F600 (both PDB names) sort their one member, Expressions (Ego_r.pdb: CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >),
//   through std::sort 0x008701D0, and this body is in that sort's call tree.
// Callees: __copy_backward 0x0086EFF0, __unguarded_linear_insert 0x0086F090. No direct caller: __insertion_sort 0x0086FAC0 has it inlined.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$__linear_insert@PAU?$pair@JVCLongMapValue8@@@std@@U12@V?$CKeyPairCompareLess@JVCLongMapValue8@@@@@std@@YIXPAU?$pair@JVCLongMapValue8@@@0@0U10@V?$CKeyPairCompareLess@JVCLongMapValue8@@@@@Z.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
typedef CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> TExpressionLess;
template void FABLE_FASTCALL std::__linear_insert<TExpressionPair*, TExpressionPair, TExpressionLess>(TExpressionPair*, TExpressionPair*, TExpressionPair, TExpressionLess);
