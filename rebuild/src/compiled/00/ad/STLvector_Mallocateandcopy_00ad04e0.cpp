// std::vector<COptimisedVertex::CGroup>::_M_allocate_and_copy(size_type, CGroup*, CGroup*) -- STLport 4.6 _vector.h: room for n bone groups, then a copy of the range
// Leaf: ??$_M_allocate_and_copy@PAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@@?$vector@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@IAEPAVCGroup@COptimisedVertex@QuadricOptimiserInternals@@IPAV234@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD04E0, 78 bytes, thiscall, `ret 0Ch`; one call, at 0x00AD403B in reserve 0x00AD4010, which passes _M_start and _M_finish, so the iterators are not const.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"

typedef QuadricOptimiserInternals::COptimisedVertex::CGroup CGroup;
template CGroup* std::vector<CGroup>::_M_allocate_and_copy(unsigned int, CGroup*, CGroup*);
