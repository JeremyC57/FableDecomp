// Circular doubly-linked list clear (mislabelled `SortTreeRecursively` in the manifest).
// Leaf: ?clear@?$_List_base@U?$pair@VC3DVector@@M@std@@V?$allocator@U?$pair@VC3DVector@@M@std@@@2@@std@@QAEXXZ
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?Clear@List@@QAEXXZ to
//   ?clear@?$_List_base@U?$pair@VC3DVector@@M@std@@V?$allocator@U?$pair@VC3DVector@@M@std@@@2@@std@@QAEXXZ, the STLport 4.6.2 member
//   spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed
//   caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
// __fastcall this=ecx. this+0 = sentinel node; node[0]=next, node[4]=prev.
// The head re-reads are faithful: the free helper may alias, so the loop test reloads it.
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0056CAD0 is.
template void std::_List_base<std::pair<C3DVector, float>, std::allocator<std::pair<C3DVector, float> > >::clear();
