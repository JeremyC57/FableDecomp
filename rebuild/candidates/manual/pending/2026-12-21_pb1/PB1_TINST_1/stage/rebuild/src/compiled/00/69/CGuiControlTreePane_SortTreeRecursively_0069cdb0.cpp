// Leaf: ??1?$_List_base@U?$pair@VC3DVector@@VCRGBColour@@@std@@V?$allocator@U?$pair@VC3DVector@@VCRGBColour@@@std@@@2@@std@@QAE@XZ
// Name fix (PB1, kit PB1_TINST_1): self respelt from ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z to
//   ??1?$_List_base@U?$pair@VC3DVector@@VCRGBColour@@@std@@V?$allocator@U?$pair@VC3DVector@@VCRGBColour@@@std@@@2@@std@@QAE@XZ, the
//   STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names
//   line), which the landed caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit
//   instantiation (grade RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x0069CDB0 is.
template std::_List_base<std::pair<C3DVector, CRGBColour>, std::allocator<std::pair<C3DVector, CRGBColour> > >::~_List_base();
