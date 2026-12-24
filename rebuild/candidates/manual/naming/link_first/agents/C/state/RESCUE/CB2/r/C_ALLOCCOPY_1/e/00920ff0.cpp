// std::vector::reserve(size_type n) -- STLport vector<C3DVector>::reserve: when the capacity is below n, reallocate n elements (copying and freeing the old block when there is one) and keep the size
// Leaf: ?reserve@?$vector@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00920FF0, 147 bytes, __fastcall `ret 4`.
// Identity: STLport 4.6 vector<_Tp>::reserve (Ego_r.pdb ?reserve@?$vector@VC3DVector@@...@std@@QAEXI@Z family). The catalog
//   label "vector_reserve" is right in spirit.
// Callees: _M_allocate_and_copy 0x00920F90 (this TU's out-of-line member), free 0x00BFEA14 (_M_clear's deallocate),
//   malloc 0x00BFEA0E (the empty-vector allocate).
// Element: C3DVector (12 bytes, memberwise copy through ebx). The body is COMDAT-folded: every STLport vector of a
//   12-byte trivially-copied element shares it (callers CAIStateGroup_CreatureSeekEnemyUnderground::Update 0x00920CAE,
//   CPhysicsMesh GetMeshDataFromFileData 0x00A6CD0F, CArray<pair<..>>::DeallocateUnusedMemory 0x00A7261A,
//   COptimisedPrimitive 0x00AC8CCB, the particle CPSCAttractor/CPSCLight copies 0x00B180C8 / 0x00B1A826).
// Layout (STLport 4.6 vector, 12 bytes): _M_start +0, _M_finish +4, _M_end_of_storage (_STLP_alloc_proxy) +8.
// Shape: STLport verbatim -- capacity()/size() as pointer differences divided by 12 (the 0x2AAAAAAB imul), the
//   `if (_M_start)` split between _M_allocate_and_copy + _M_clear (a null-tested free) and a bare allocate
//   (`n != 0 ? malloc(n*12) : 0`), then _M_set(tmp, tmp + old_size, tmp + n).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
template void std::vector<C3DVector >::reserve(unsigned int);
