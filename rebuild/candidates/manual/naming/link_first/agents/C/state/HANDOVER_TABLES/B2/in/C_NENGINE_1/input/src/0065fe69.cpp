// std::_List_base<CCountedPointer<CVillageTaskHorn> >::clear() -- STLport 4.6: destroy every node's counted pointer, free the node, link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FE69, 49 bytes; size TU. The cursor steps on before the node is destroyed; the head is read again per pass.
// Callees: CCountedPointer<CVillageTaskHorn>::ReleaseData 0x0065D5A0 (the element's inline destructor), free 0x00BFEA14.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskHorn;
#pragma optimize("s", on)
template void std::_List_base<CCountedPointer<CVillageTaskHorn>, std::allocator<CCountedPointer<CVillageTaskHorn> > >::clear();
