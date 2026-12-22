// CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph>::Sort() -- sort the entries with the stored Compare, then clear Dirty (+0x0D)
// Leaf: ?Sort@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086DE90, thiscall. Callee: std::sort 0x0086DD80 over the same element.
// Name: FableWin.pdb ?Sort@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@..@@QAEXXZ. Twin of the landed 0x009B89B0.
// B_SH_SORT_SKELMORPH (2026-12-22): was landed on a made-up class. Bytes unchanged.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
template void CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph>::Sort();
