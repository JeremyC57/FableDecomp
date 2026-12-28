// std::vector<COptimisedVertex::CGroup>::reserve(size_type) -- STLport 4.6 _vector.c: larger storage for the bone groups of a vertex
// Leaf: ?reserve@?$vector@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD4010, 114 bytes, thiscall, `ret 4`; one call, at 0x00ACA616 in COptimisedVertex::LimitGroupCount 0x00ACA5F0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: _M_allocate_and_copy 0x00AD04E0, free 0x00BFEA14 (from _M_clear), malloc 0x00BFEA0E (when the vector is empty).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"

template void std::vector<QuadricOptimiserInternals::COptimisedVertex::CGroup>::reserve(unsigned int);
