// std::__destroy_aux<CIVCountedPointer<CManagedTextureData>*> -- STLport 4.6 _construct.h: destroy [first, last), each CIVCountedPointer destructor inlined (release the pointee, null the field).
// Leaf: ??$__destroy_aux@PAV?$CIVCountedPointer@VCManagedTextureData@@@@@std@@YIXPAV?$CIVCountedPointer@VCManagedTextureData@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B700, 50 bytes, __fastcall (first ecx, last edx), ret 4. MATCH; __fastcall through the header's existing
//   FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL opt-in (no per-row flag). Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its callers vector<CIVCountedPointer<CManagedTextureData> >::_M_insert_overflow 0x00A6BA60, CArray<..>::DeallocateMemory 0x00A6BE40
//   and resize 0x00A6C020 bind it (reloc_bindings; none emits a copy). ~CPreallocTexturePool 0x00A6BFC0 binds it as `V__false_type` from its row-local std model.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
class CManagedTextureData;
template void FABLE_FASTCALL std::__destroy_aux<CIVCountedPointer<CManagedTextureData>*>(CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, const std::__false_type&);
