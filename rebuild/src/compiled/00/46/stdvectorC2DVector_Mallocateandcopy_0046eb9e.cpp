// std::vector<C2DVector>::_M_allocate_and_copy(n, first, last) -- STLport 4.6 _vector.h: allocate n elements (none for zero), copy-construct [first, last) into them, return the block
// Leaf: ??$_M_allocate_and_copy@PBVC2DVector@@@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@IAEPAVC2DVector@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046EB9E, 70 bytes, thiscall `ret 0Ch`; size TU.
// Identity (proven): its one caller is vector<C2DVector>::operator= 0x0046EABD, which CPlayerGuiDef::operator= 0x0046CE2D calls for the three vector<C2DVector> members Ego_r.pdb gives that class.
// Callees: malloc 0x00BFEA0E.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/C2DVector.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
template C2DVector * std::vector<C2DVector, std::allocator<C2DVector> >::_M_allocate_and_copy<C2DVector const *>(unsigned int, C2DVector const *, C2DVector const *);
