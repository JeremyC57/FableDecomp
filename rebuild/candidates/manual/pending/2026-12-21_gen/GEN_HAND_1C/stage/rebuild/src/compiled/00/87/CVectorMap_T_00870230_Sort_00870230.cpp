// CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >::Sort() -- std::sort over the entries with the stored Compare, then Dirty cleared
// Leaf: ?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870230, 25 bytes, thiscall, plain `ret`.
// Identity: in the PDB name sets (?Sort@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@...). The body is engine/CVectorMap.h's Sort; its callee
//   0x008701D0 is the std::sort that CExpressionSet::TransferBinaryIn 0x0086F680 and CExpressionSet::Add 0x0086F600 use for the same map.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?Sort@CVectorMap_T_00870230@@QAEXXZ.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
template void CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> >::Sort();
