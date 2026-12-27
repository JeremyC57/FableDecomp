// std::vector<CBlurredAttitudesDef>::_M_insert_overflow(CBlurredAttitudesDef*, const CBlurredAttitudesDef&, const __false_type&, unsigned long, bool) -- STLport vector<CBlurredAttitudesDef> regrowth: allocate max(size, n) more, copy the head, construct the n new elements, copy the tail unless appending, destroy (virtually) and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@IAEXPAVCBlurredAttitudesDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067CB20, 257 bytes, `ret 14h`.
// Identity: the manifest row "CVectorBase::resize_realloc" is descriptive; the body is the STLport
//   vector<CBlurredAttitudesDef>::_M_insert_overflow (0x48-byte elements, `imul 38E38E39h ; sar 4`; its single-element
//   copy is the CBlurredAttitudesDef copy ctor 0x0067C6D0 and its fill helper the landed __uninitialized_fill_n<CBlurredAttitudesDef*>
//   0x0067CA70; GOTCHAS chunk 177 lists 0x0067D610 as this vector's resize(n)).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the node allocator), __fastcall __uninitialized_copy 0x0067C9F0 (x2),
//   CBlurredAttitudesDef(const CBlurredAttitudesDef&) 0x0067C6D0, __fastcall __uninitialized_fill_n 0x0067CA70, the
//   element's virtual destructor (slot 0, flag 0) in the inline _Destroy loop.
// Shape: the landed vector<SEntityScriptEntry>::_M_insert_overflow (0x00CBC850) idiom: `(max)(old_size, fill_len)` through
//   const references (old size in the push-ecx word), allocate `n != 0 ? malloc(n * 0x48) : 0` homed in the dead
//   fill_len slot, the tags in the atend slot; the two fastcall helpers must be visible in this TU to keep the frame.
//   The shared STLport header keeps them out of line with their real bodies (0x0067C9F0 / 0x0067CA70).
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
