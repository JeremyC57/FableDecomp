// std::__copy_backward<CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, int> -- STLport 4.6 _algobase.h random-access copy_backward: assign [first, last) backwards onto the range ending at result (inline counted-pointer operator=), return result.
// Leaf: ??$__copy_backward@PAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@H@std@@YIPAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B0E0, 88 bytes, __fastcall (first ecx, last edx), ret 0Ch. MATCH; __fastcall through the header's existing
//   FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL opt-in (no per-row flag); the element assignment is the shared FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN operator=.
// Identity: spelt as its caller vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert 0x00A6BCD0 binds it (reloc_bindings); the old comment's
//   CLocalDetailPlacementGrid pointee was the catalog label's guess. Every shared COMDAT comdat_cmp IDENTICAL to the ported 0x00A6BCD0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
class CManagedTextureData;
template CIVCountedPointer<CManagedTextureData>* std::__copy_backward<CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, int>(CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, const std::random_access_iterator_tag&, int*);
