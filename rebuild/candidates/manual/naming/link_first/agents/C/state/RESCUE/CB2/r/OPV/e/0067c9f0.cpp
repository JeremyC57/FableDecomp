// std::__uninitialized_copy(const CBlurredAttitudesDef* first, const CBlurredAttitudesDef* last, CBlurredAttitudesDef* result, const __false_type&) -- CBlurredAttitudesDef elements: the inline copy-constructor chain of the 0x48-byte def, return the end
// Leaf: ??$__uninitialized_copy@PAVCBlurredAttitudesDef@@PAV1@@std@@YIPAVCBlurredAttitudesDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067C9F0, length 94 bytes, `ret 8`.
// Element: CBlurredAttitudesDef (0x48 bytes, vtable 0x0125B8AC), the element of the landed
// vector<CBlurredAttitudesDef>::_M_insert_overflow 0x0067CB20 (its two calls of 0x0067C9F0) and fill-insert
// 0x0067CC50. The copy-constructor chain is inlined as in the landed __uninitialized_fill_n 0x0067CA70 (same model):
// CDefClassBase's out-of-line copy (0x0046644C), the CParentDefClassBase vtable 0x01230CBC, InstantiationName +0x25,
// the SubDefInfoMap vector copy (0x0046EECF) with its sorted flag +0x36, the derived vtable, then the Attitudes vector
// copy (0x00471F97). The byte-packed layout (CDefClassBase 0x25 bytes) gives the odd offsets.
// Callees: 0x0046644C, 0x0046EECF, 0x00471F97.
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` from a /Gr TU (`__fastcall`: first
// in ecx, last in edx, result and the empty tag reference on the stack, `ret 8`): `for (; first != last; ++first,
// ++cur) _Construct(&*cur, *first);` -- a bottom-tested loop behind the `first == last` test, the placement new
// null-tests the destination, the advanced result is returned in eax.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 8`, the element stride and the placement null test name this body.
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
template void std::vector<CBlurredAttitudesDef >::_M_insert_overflow(CBlurredAttitudesDef*, const CBlurredAttitudesDef&, const std::__false_type&, unsigned int, bool);
namespace {
// Fidelity: scaffolding, not retail: with a local object destroyed in this TU, VC7.1 expands ~CBlurredAttitudesDef in the pick-any
// `??_G` copy that the vtable pulls in, as the home 0x0067C520 has it. Internal to this TU; never called.
void CopyLocal(const CBlurredAttitudesDef& other) { CBlurredAttitudesDef local(other); }
}
