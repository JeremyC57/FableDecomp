// CBlurredAttitudesDef::CBlurredAttitudesDef(const CBlurredAttitudesDef&) -- copy constructor: the CParentDefClassBase copy (CDefClassBase(other), InstantiationName, SubDefInfoMap) inlined, own vtable, then the Attitudes vector by its copy constructor
// Leaf: ??0CBlurredAttitudesDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067C6D0, length 75 bytes.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C,
//          vector<pair<unsigned long, CDefClassBase::CSubDefInfo> > copy constructor @ 0x0046EECF,
//          vector<EOpinionAttitudeType> copy constructor @ 0x00471F97.
// Identity: the manifest label "CParentDefClassBase::CParentDefClassBase" is propagated. The body
// stores vtable 0x01230CBC (CParentDefClassBase) and then 0x0125B8AC = CBlurredAttitudesDef
// (rtti-vtables.tsv), and its five callers (0x0067C9C5, 0x0067CBA3, ...) are the placement-copy
// loops of vector<CBlurredAttitudesDef> stepping 0x48 bytes = 0x3c base + the 12-byte retail
// vector Attitudes at +0x3c (PDB CBlurredAttitudesDef: base 0x40 + 16-byte vector Attitudes).
// Shape: in this TU the CParentDefClassBase copy constructor is inline (out of line it is
// 0x0046EE98): its base call, its vtable store, the InstantiationName word, the inline CVectorMap
// copy (vector copy constructor + Dirty byte through the map pointers ebx/ebp), then this class's
// vtable store (scheduled between the argument push and the call) and the member vector copy.
// Layout: pack(1) def classes (InstantiationName unaligned at +0x25, SubDefInfoMap at +0x29); the
// derived member starts at the aligned +0x3c. The generated header engine/CParentDefClassBase.h is
// the Ego layout (opaque 0x14-byte map), so the classes are modelled locally.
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
