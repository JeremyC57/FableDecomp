// std::vector<C3DVector>::_M_allocate_and_copy(size_type, C3DVector*, C3DVector*) -- STLport 4.6 _vector.h: room for n vectors, then a copy of the range
// Leaf: ??$_M_allocate_and_copy@PAVC3DVector@@@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEPAVC3DVector@@IPAV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00920F90, 88 bytes, thiscall, `ret 0Ch`; one call, at 0x00921035 in reserve 0x00920FF0, which passes _M_start and _M_finish, so the iterators are not const. The instance with const iterators is 0x0075B800.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"

template C3DVector* std::vector<C3DVector>::_M_allocate_and_copy(unsigned int, C3DVector*, C3DVector*);
