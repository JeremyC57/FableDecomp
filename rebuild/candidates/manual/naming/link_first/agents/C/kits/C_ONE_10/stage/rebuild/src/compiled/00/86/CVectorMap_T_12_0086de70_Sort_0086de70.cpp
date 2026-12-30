// CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::Sort() -- sorts the entries and clears Dirty
// Leaf: ?Sort@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086DE70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::Sort();
