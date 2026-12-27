// std::__copy(CBlurredAttitudesDef* first, CBlurredAttitudesDef* last, CBlurredAttitudesDef* result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of blurred-attitudes defs through the def's implicit assignment, returns the end of the output
// Leaf: ??$__copy@PAVCBlurredAttitudesDef@@PAV1@H@std@@YIPAVCBlurredAttitudesDef@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
//
// Retail 0x0067C7E0, 194 bytes (+ int3 padding to 208), `ret 0Ch` (/Gr: first in ecx, last in edx; result, the tag
//   reference and the _Distance* tag on the stack).
// Callers: vector<CBlurredAttitudesDef>::erase(first, last) 0x0067CAD0 (call 0x0067CAE9: copy the tail down, then the
//   virtual dtor over the leftovers) and the copy() front end 0x0067C9D0 -- the element of the landed
//   CBlurredAttitudesDefVector::_M_fill_insert 0x0067CC50.  The catalog's "_Copy_impl<..>" is the Dinkumware spelling.
// Layout (Ego_r.pdb names, retail offsets; the hierarchy of the landed std::fill 0x0067C720 over the same element):
//   CResource root (vptr; six words +4..+0x18); CDefClassBase, pack(1), 0x25 bytes: PDefManager +0x1C, GlobalIndex
//   +0x20, the Setup / Template / DefaultValsApplied bits at +0x24; CParentDefClassBase, pack(1): InstantiationName
//   +0x25 (unaligned), SubDefInfoMap CVectorMap +0x29 (vector, empty comparator +0x35, Dirty +0x36); CBlurredAttitudesDef
//   (0x48, vtable 0x0125B8AC) adds Attitudes vector<EOpinionAttitudeType> at +0x3C.  The generated engine headers are
//   flattened non-polymorphic PDB layouts (the vptr a plain word the assignment would copy), so the model is local.
// Callees: the SubDefInfoMap vector's operator= @ 0x00431F90, the Attitudes vector's operator= @ 0x00471E44.
// Shape: STLport _algobase.h `for (_Distance n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }
//   return result;` (n = byte span / 0x48 via the 0x38E38E39 multiply) with the implicit def assignment inline: the
//   vptr is not copied, the root words, PDefManager, GlobalIndex, each flag bit by read-modify-write, the unaligned
//   InstantiationName, the map's vector call, the Dirty byte, then the Attitudes call.  /Gr TU written as __fastcall.
// B_SH_SORT_SKELMORPH (2026-12-22): the row-local models the notes above mention are replaced by the shared headers. Bytes unchanged.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33
#define FABLE_RETAIL_CPARENTDEFCLASSBASE_SUBDEF_MAP_COPY_PASS33
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;
#pragma optimize("s", on)
#pragma inline_depth(0)
template<> inline std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector() { }
#pragma inline_depth()
#pragma optimize("", on)
#include "engine/CBlurredAttitudesDef.h"
template void std::vector<CBlurredAttitudesDef>::resize(unsigned int);
template void std::vector<CBlurredAttitudesDef >::_M_insert_overflow(CBlurredAttitudesDef*, const CBlurredAttitudesDef&, const std::__false_type&, unsigned int, bool);
