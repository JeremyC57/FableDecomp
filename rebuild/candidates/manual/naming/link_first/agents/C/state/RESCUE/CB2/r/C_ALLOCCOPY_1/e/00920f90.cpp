// std::vector::_M_allocate_and_copy(size_type n, const_pointer first, const_pointer last) -- STLport vector<C3DVector> helper: allocate n elements and copy-construct [first, last) into them; returns the new block
// Leaf: ?_M_allocate_and_copy@?$vector@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00920F90, 88 bytes (96 with padding), __fastcall `ret 0Ch` (this unused).
// Identity: STLport 4.6 vector<_Tp>::_M_allocate_and_copy, called only by reserve 0x00920FF0 (same TU). The catalog label
//   "Vector_Reserve_3ints" is an autoname.
// Callees: malloc 0x00BFEA0E (allocator::allocate).
// Element: C3DVector (12 bytes, memberwise copy through ebx). The body is COMDAT-folded: every STLport vector of a
//   12-byte trivially-copied element shares it (callers CAIStateGroup_CreatureSeekEnemyUnderground::Update 0x00920CAE,
//   CPhysicsMesh GetMeshDataFromFileData 0x00A6CD0F, CArray<pair<..>>::DeallocateUnusedMemory 0x00A7261A,
//   COptimisedPrimitive 0x00AC8CCB, the particle CPSCAttractor/CPSCLight copies 0x00B180C8 / 0x00B1A826).
// Layout (STLport 4.6 vector, 12 bytes): _M_start +0, _M_finish +4, _M_end_of_storage (_STLP_alloc_proxy) +8.
// Shape: allocator::allocate's `n != 0 ? malloc(n*12) : 0`, then __uninitialized_copy(first, last, result, __false_type())
//   inlined: _Construct's placement new keeps its null test on each destination (`test ebx,ebx`), the memberwise C3DVector
//   copy moves the three dwords through ebx; the function returns the block start, not the copy end.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
template C3DVector* std::vector<C3DVector >::_M_allocate_and_copy<const C3DVector*>(unsigned int, const C3DVector*, const C3DVector*);
