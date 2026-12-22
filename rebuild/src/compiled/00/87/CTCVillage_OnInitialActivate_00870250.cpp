// CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<...> >::Update() -- when Dirty, sort the entries and clear Dirty
// Leaf: ?Update@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00870250, 32 bytes, thiscall, plain `ret`.
// Identity: in the PDB name sets (?Update@?$CVectorMap@W4EExpressionType@@VCEntry@CExpressionSet@@...). The body is engine/CVectorMap.h's Update with
//   Sort expanded; its callee 0x008701D0 is the std::sort of the same map. The earlier CTCVillage::OnInitialActivate label was propagated.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CExpressionSet.h"
template void CVectorMap<EExpressionType, CExpressionSet::CEntry, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry> >::Update();
