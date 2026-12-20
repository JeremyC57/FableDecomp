// std::vector<CCountedPointer<C3DGroup2> >::_M_fill_insert(iterator pos, size_type n, const value_type& x) -- STLport insert of n copies of x at pos: in place through __uninitialized_copy / __copy_backward / fill / __uninitialized_fill_n when capacity allows, else _M_insert_overflow
// Flags: /O2 /Oy /W3
// Leaf: ?_M_fill_insert@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DGroup2@@@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A97F70, oracle length 300 bytes, thiscall, `ret 0Ch`.
// Identity: STLport 4.6 stl/_vector.c _M_fill_insert for CCountedPointer<C3DGroup2> (N3DPrimitive::CDeviceIndependent::Groups' element,
//   Ego_r.pdb). Callers N3DPrimitive::CDeviceIndependent::RemapBoneIndices 0x00A90D60 (emits the same pick-any COMDAT) and
//   vector::resize 0x00A985A0 (calls it) bind the protected (IAE) spelling, the access Ego_r / FableWin give _M_fill_insert.
// Port (B_FILLINSERT_1): the row-local N00a97f70 vector / counted-pointer model is gone; engine/CCountedPointer.h + stlport/fable_containers.h
//   under the caller 0x00A90D60's STLport opt-ins (GROUP_REMAP_PASS29: protected _M_fill_insert and the __fastcall uninitialized
//   helpers; the fastcall copy_backward / fill / destroy_aux opt-ins), one explicit instantiation (pick-any; every COMDAT it shares
//   with 0x00A90D60 comdat_cmp IDENTICAL).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DGroup2;

template void std::vector<CCountedPointer<C3DGroup2> >::_M_fill_insert(CCountedPointer<C3DGroup2>*, unsigned int, const CCountedPointer<C3DGroup2>&);
