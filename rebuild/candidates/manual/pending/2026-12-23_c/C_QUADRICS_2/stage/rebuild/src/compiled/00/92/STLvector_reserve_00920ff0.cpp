// std::vector<C3DVector>::reserve(size_type) -- STLport 4.6 _vector.c: larger storage for a list of vectors
// Leaf: ?reserve@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00920FF0, 147 bytes, thiscall, `ret 4`; six calls, one of them at 0x00AC8CCB in COptimisedPrimitive::ComputeVertexCost 0x00AC8C80.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: _M_allocate_and_copy 0x00920F90, free 0x00BFEA14 (from _M_clear), malloc 0x00BFEA0E (when the vector is empty).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"

template void std::vector<C3DVector>::reserve(unsigned int);
