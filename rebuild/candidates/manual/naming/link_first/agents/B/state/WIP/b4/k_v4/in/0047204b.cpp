// std::vector<COpinionDeedReactionDef>::_M_allocate_and_copy(size_type n, const COpinionDeedReactionDef* first, const COpinionDeedReactionDef* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBVCOpinionDeedReactionDef@@@?$vector@VCOpinionDeedReactionDef@@V?$allocator@VCOpinionDeedReactionDef@@@std@@@std@@IAEPAVCOpinionDeedReactionDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047204B, 74 bytes (size-optimised TU, odd entry), thiscall (this unused), `ret 0Ch`.
// Identity (proven): its one caller is the operator= of the same vector, 0x00471CC5, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0); the copy constructor of the element, 0x00471F60, out of line.
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/COpinionDeedReactionDef.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/COpinionDeedReactionDef.h"
template COpinionDeedReactionDef* std::vector<COpinionDeedReactionDef>::_M_allocate_and_copy<const COpinionDeedReactionDef*>(unsigned int, const COpinionDeedReactionDef*, const COpinionDeedReactionDef*);
