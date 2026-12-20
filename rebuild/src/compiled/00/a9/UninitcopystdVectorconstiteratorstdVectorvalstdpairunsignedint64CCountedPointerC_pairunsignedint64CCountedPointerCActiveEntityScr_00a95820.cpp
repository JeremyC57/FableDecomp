// std::__uninitialized_copy(CCountedPointer<C3DGroup2>* first, last, result, const __false_type&) -- STLport non-POD uninitialized copy of a group-pointer range: copy-constructs each element in place (bumping its count block), returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A95820, __fastcall (first in ecx, last in edx, result and the tag pushed, `ret 8`).
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VC3DGroup2@@@@PAV1@@std@@YIPAV?$CCountedPointer@VC3DGroup2@@@@PAV1@00ABU__false_type@0@@Z
// Identity: STLport 4.6 _uninitialized.h __uninitialized_copy for CCountedPointer<C3DGroup2> (N3DPrimitive::CDeviceIndependent::Groups'
//   element, Ego_r.pdb). Its callers vector::_M_fill_insert 0x00A97F70 and vector::_M_insert_overflow 0x00A97CE0 bind this spelling,
//   and 0x00A90D60 emits the same pick-any COMDAT.
// Port (B_FILLINSERT_1): the row-local `Uninit_copy(Elem*, Elem*, Elem*, Tag)` stand-in (a global name shared with several other rows)
//   is gone; engine/CCountedPointer.h + stlport/fable_containers.h under the callers' opt-ins (UNINIT_COPY_FALSE_FASTCALL_PASS26 gives
//   the __fastcall form), one explicit instantiation (pick-any; comdat_cmp IDENTICAL to 0x00A97F70's and 0x00A90D60's copies).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DGroup2;

template CCountedPointer<C3DGroup2>* FABLE_FASTCALL std::__uninitialized_copy<CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*>(
    CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, const std::__false_type&);
