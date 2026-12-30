// std::_List_base<CCountedPointer<CVillageTaskPickCrops> >::clear() -- STLport 4.6: destroy every node's counted pointer, free the node, link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FECB, 49 bytes; size TU. The cursor steps on before the node is destroyed; the head is read again per pass.
// Callees: CCountedPointer<CVillageTaskPickCrops>::ReleaseData 0x0065D533 (the element's inline destructor), free 0x00BFEA14.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskPickCrops;
#pragma optimize("s", on)
template void std::_List_base<CCountedPointer<CVillageTaskPickCrops>, std::allocator<CCountedPointer<CVillageTaskPickCrops> > >::clear();
