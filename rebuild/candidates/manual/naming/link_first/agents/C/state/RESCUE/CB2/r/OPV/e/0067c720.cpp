// std::fill(CBlurredAttitudesDef* first, CBlurredAttitudesDef* last, const CBlurredAttitudesDef& val) -- assign val to every blurred-attitudes def of [first, last)
// Leaf: ??$fill@PAVCBlurredAttitudesDef@@V1@@std@@YIXPAVCBlurredAttitudesDef@@0ABV1@@Z
// Retail: Fable.exe @ 0x0067C720, 192 bytes, `ret 4`: __fastcall (first ecx -> esi, last edx -- spilled to the `push ecx`
// frame word -- and the value reference on the stack -> edi). Only call site 0x0067CD45 in the landed
// CBlurredAttitudesDefVector::_M_fill_insert 0x0067CC50, which names this body as its `fill` callee.
// Identity: the catalog's pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> is propagated;
// the element is CBlurredAttitudesDef (0x48 bytes, vtable 0x0125B8AC) as in the landed 0x0067CC50 model.
// Layout (Ego_r.pdb names, retail offsets): the CResource root (vptr; count word, ResourceList, PrevResource,
//   NextResource, ResourceSize, LastUsedFrame +4..+0x18); CDefClassBase, pack(1) and 0x25 bytes as in the PDB:
//   PDefManager +0x1C, GlobalIndex +0x20, the Setup / Template / DefaultValsApplied bits at +0x24; CParentDefClassBase,
//   pack(1): InstantiationName CDefString +0x25 (unaligned), SubDefInfoMap CVectorMap +0x29 (retail 16 bytes: the
//   12-byte vector, the empty comparator +0x35, Dirty +0x36, two pad bytes) -> sizeof 0x39; CBlurredAttitudesDef is
//   not packed, so Attitudes (vector<EOpinionAttitudeType>) lands on the next 4-byte boundary, +0x3C (PDB +0x40 with
//   its 16-byte vectors). The generated engine headers CResource.h / CDefClassBase.h / CParentDefClassBase.h are
//   flattened non-polymorphic PDB layouts (vptr as a plain word the assignment would copy; 20-byte CVectorMap), so the
//   hierarchy is modelled locally.
// Callees: the SubDefInfoMap vector's operator= @ 0x00431F90, the Attitudes vector's operator= @ 0x00471E44.
// Shape: the def's implicit copy assignment never copies the vptr: the six root words, PDefManager, GlobalIndex, each of
// the three flag bits by read-modify-write, the unaligned InstantiationName word, the map's vector assignment call
// (source address hoisted into ebx), nothing for the empty comparator, the Dirty byte, then the Attitudes assignment
// call (source address hoisted into ebp).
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
