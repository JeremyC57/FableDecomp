// Leaf: ??1?$_List_base@U?$pair@VC2DVector@@J@std@@V?$allocator@U?$pair@VC2DVector@@J@std@@@2@@std@@QAE@XZ
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z to
//   ??1?$_List_base@U?$pair@VC2DVector@@J@std@@V?$allocator@U?$pair@VC2DVector@@J@std@@@2@@std@@QAE@XZ, the STLport 4.6.2 member
//   spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed
//   caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0048CA00 is.
template std::_List_base<std::pair<C2DVector, long>, std::allocator<std::pair<C2DVector, long> > >::~_List_base();
