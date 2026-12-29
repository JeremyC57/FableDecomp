// std::vector::_M_fill_insert(CIVCountedPointer<CManagedTextureData>* position, unsigned int n, const CIVCountedPointer<CManagedTextureData>& x) -- (vector<CIVCountedPointer<CManagedTextureData> >) STLport insert of n copies of an intrusive counted texture pointer: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@V?$CIVCountedPointer@VCManagedTextureData@@@@V?$allocator@V?$CIVCountedPointer@VCManagedTextureData@@@@@std@@@std@@QAEXPAV?$CIVCountedPointer@VCManagedTextureData@@@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6BCD0, 276 bytes, thiscall `ret 0Ch`.
// Identity: reloc_bindings spells it `?_M_fill_insert@?$vector@V?$CIVCountedPointer@VCManagedTextureData@@@@V?$allocator@..`
//   from the landed (proven) resize 0x00A6C020 (CPreallocTexturePool::Textures, Ego_r.pdb CArray<CIVCountedPointer<
//   CManagedTextureData> >); 4-byte element (`sar 2`). Catalog label "Vector_InsertN_DetailPlacementGrid" is propagated.
// Callees (the /Gr TU's `__fastcall` STLport helpers): __uninitialized_copy(.., const __false_type&) 0x00A6AFD0 (twice),
//   __copy_backward(.., const random_access_iterator_tag&, int*) 0x00A6B0E0, uninitialized_fill_n 0x00A6B340 (`ret 4`),
//   fill 0x00A6B000 (`ret 4`, shared tail), _M_insert_overflow 0x00A6BA60 (thiscall, `push 0` atend); the pointee's
//   slot-1 virtual (the release when the last reference goes) from the inline ~CIVCountedPointer of `__x_copy`.
// Body: the STLport 4.6 _vector.c template of the shared stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR, _M_insert_overflow declaration only) over
//   the shared engine/CIVCountedPointer.h (counted copy, operator=, release-and-zero dtor; FABLE_RETAIL_DEF_CLASS_BASE accessors). The helpers stay out of line
//   as __fastcall COMDATs through the existing opt-ins of the NF68 _M_fill_insert row 0x00AD85D0 (COPY_BACKWARD_NOINLINE, FILL_NOINLINE,
//   UNINITIALIZED_FILL_N_NOINLINE, FABLE_STLP_OUTOFLINE_UNINIT_COPY). Each pick-any COMDAT is comdat_cmp IDENTICAL to its home / sibling rows
//   (0x00A6AFD0, 0x00A6B0E0, 0x00A6B340, 0x00A6BA60, 0x00A6BE40, 0x00A6C020). Replaces the row-local CIVCountedPointer / std models.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
class CManagedTextureData;
template void std::vector<CIVCountedPointer<CManagedTextureData>, std::allocator<CIVCountedPointer<CManagedTextureData> > >::_M_fill_insert(CIVCountedPointer<CManagedTextureData> *, unsigned int, CIVCountedPointer<CManagedTextureData> const &);
