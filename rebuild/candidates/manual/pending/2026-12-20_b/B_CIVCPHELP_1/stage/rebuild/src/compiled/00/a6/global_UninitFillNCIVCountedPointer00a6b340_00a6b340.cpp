// std::uninitialized_fill_n<CIVCountedPointer<CManagedTextureData>*, unsigned int, CIVCountedPointer<CManagedTextureData> > -- STLport 4.6 _uninitialized.h: copy-construct n intrusive texture-data pointers at first (AddRef each pointee), return the end.
// Leaf: ??$uninitialized_fill_n@PAV?$CIVCountedPointer@VCManagedTextureData@@@@IV1@@std@@YIPAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B340, 41 bytes, __fastcall (first ecx, n edx), ret 4. MATCH; out of line and __fastcall through the header's existing
//   FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE opt-in (no per-row flag). Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its caller vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert 0x00A6BCD0 binds it (reloc_bindings); every shared COMDAT
//   comdat_cmp IDENTICAL to 0x00A6BCD0 (HEAD and ported). Element type as the sibling landed __uninitialized_copy 0x00A6AFD0 (CPreallocTexturePool::Textures).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
class CManagedTextureData;
template CIVCountedPointer<CManagedTextureData>* FABLE_FASTCALL std::uninitialized_fill_n<CIVCountedPointer<CManagedTextureData>*, unsigned int, CIVCountedPointer<CManagedTextureData> >(CIVCountedPointer<CManagedTextureData>*, unsigned int, const CIVCountedPointer<CManagedTextureData>&);
