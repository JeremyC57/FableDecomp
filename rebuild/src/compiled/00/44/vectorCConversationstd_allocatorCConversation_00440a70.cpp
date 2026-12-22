// Leaf: ?_M_clear@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@IAEXXZ
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?Destroy@Vec@@QAEXXZ to
//   ?_M_clear@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@IAEXXZ, the STLport 4.6.2 member
//   spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed
//   caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
// ~vector<T>: destroy every element through its vtable slot 0 (flag arg 0, stride 8),
// then release the block. __fastcall this=ecx, no args.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00440A70 is.
template void std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >::_M_clear();
