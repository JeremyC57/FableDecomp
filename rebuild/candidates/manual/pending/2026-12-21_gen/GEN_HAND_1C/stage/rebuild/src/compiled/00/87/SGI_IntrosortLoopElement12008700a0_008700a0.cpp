// std::__introsort_loop(first, last, T*, depth_limit, comp) over pair<EExpressionType, CExpressionSet::CEntry> -- median-of-three quicksort, heap sort at depth 0
// Leaf: ??$__introsort_loop@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@U12@HV?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@00HV?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008700A0, 242 bytes, /Gr __fastcall.
// Flags: /O2 /Oy /Gr
// Identity: the element is pair<EExpressionType, CExpressionSet::CEntry> (12 bytes, signed key). CExpressionSet::TransferBinaryIn 0x0086F680 and
//   CExpressionSet::Add 0x0086F600 (both PDB names) sort their one member, Expressions (Ego_r.pdb: CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >),
//   through std::sort 0x008701D0, and this body is in that sort's call tree.
// Callees: __unguarded_partition 0x0086F820, __partial_sort 0x0086FEB0, itself. Caller: std::sort 0x008701D0.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$IntrosortLoop@UElement_008700a0@@UCompare_008700a0@@@@YIXPAUElement_008700a0@@00HUCompare_008700a0@@@Z.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
typedef std::pair<EExpressionType, CExpressionSet::CEntry> TExpressionPair;
typedef CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> TExpressionLess;
template void __fastcall std::__introsort_loop<TExpressionPair*, TExpressionPair, int, TExpressionLess>(TExpressionPair*, TExpressionPair*, TExpressionPair*, int, TExpressionLess);
