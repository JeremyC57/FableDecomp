// public: void __thiscall std::_List_base<class CCountedPointer<class CVillageTaskPickCrops>, class std::allocator<class CCountedPointer<class CVillageTaskPickCrops>>>::clear(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FECB.
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXXZ
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskPickCrops;
#pragma optimize("s", on)
template void std::_List_base<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops> > >::clear();
