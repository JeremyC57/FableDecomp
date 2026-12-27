// std::__uninitialized_fill_n(CBlurredAttitudesDef* first, unsigned int n, const CBlurredAttitudesDef& x, const __false_type&) -- STLport: placement-copy n defs (0x48 bytes) from one value, return the advanced pointer
// Leaf: ??$__uninitialized_fill_n@PAVCBlurredAttitudesDef@@IV1@@std@@YIPAVCBlurredAttitudesDef@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067CA70, length 96 bytes.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C, the CVectorMap vector copy constructor @ 0x0046EECF
// (SubDefInfoMap +0x29), the vector<EOpinionAttitudeType> copy constructor @ 0x00471F97 (Attitudes +0x3c). Vtables 0x01230CBC =
// CParentDefClassBase, 0x0125B8AC = CBlurredAttitudesDef (rtti-vtables.tsv). /Gr `__fastcall`: first in ecx, count in edx,
// the value reference and the tag reference on the stack (`ret 8`).
// PDB: CDefClassBase is 0x25 bytes (packed), CParentDefClassBase 0x3d (InstantiationName CDefString +0x25, SubDefInfoMap
// CVectorMap +0x29: a 12-byte retail vector, the empty comparator at +0x35 and the sorted flag at +0x36), CBlurredAttitudesDef 0x48 (Attitudes vector +0x3c).
// Shape: the inlined copy constructors under the placement-new null test.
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
