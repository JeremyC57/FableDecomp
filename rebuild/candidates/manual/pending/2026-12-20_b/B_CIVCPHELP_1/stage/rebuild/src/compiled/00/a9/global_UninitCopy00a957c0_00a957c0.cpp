// std::__uninitialized_copy<CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*> -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (AddRef each pointee), return the end.
// Leaf: ??$__uninitialized_copy@PAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@@std@@YIPAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A957C0, 45 bytes, __fastcall (first ecx, last edx), ret 8. MATCH; __fastcall through the header's existing
//   FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 opt-in (no per-row flag). Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its caller vector<CIVCountedPointer<N3DPrimitive::CTriangleList> >::_M_insert_overflow 0x00A97BE0 binds it (reloc_bindings); 5 / 5 shared
//   COMDATs comdat_cmp IDENTICAL to 0x00A97BE0. FableWin.pdb names CArray<CIVCountedPointer<N3DPrimitive::CTriangleList> > (CDeviceIndependent::AddTriangleList).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
namespace N3DPrimitive { class CTriangleList; }
template CIVCountedPointer<N3DPrimitive::CTriangleList>* FABLE_FASTCALL std::__uninitialized_copy<CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>* >(CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, const std::__false_type&);
