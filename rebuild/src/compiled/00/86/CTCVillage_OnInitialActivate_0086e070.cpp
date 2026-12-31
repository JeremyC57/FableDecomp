// CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::Update() -- sorts the entries when one was added
// Leaf: ?Update@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086E070.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::Update();
