// std::vector<COpinionDeedReactionDef>::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail or destroy the surplus
// Leaf: ??4?$vector@VCOpinionDeedReactionDef@@V?$allocator@VCOpinionDeedReactionDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471CC5, 303 bytes, thiscall, `ret 4`; size TU
// Identity: COpinionDeedEffectsDef::operator= 0x00471A77 calls it for Reaction (Ego_r.pdb).
// Callees: the element's operator= 0x00471E17 and copy constructor 0x00471F60, __destroy_aux 0x00450AEA, _M_allocate_and_copy 0x0047204B and _M_clear 0x00471DF4, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was the operator= of a made-up class.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/COpinionDeedReactionDef.h"
template std::vector<COpinionDeedReactionDef>& std::vector<COpinionDeedReactionDef>::operator=(const std::vector<COpinionDeedReactionDef>&);
