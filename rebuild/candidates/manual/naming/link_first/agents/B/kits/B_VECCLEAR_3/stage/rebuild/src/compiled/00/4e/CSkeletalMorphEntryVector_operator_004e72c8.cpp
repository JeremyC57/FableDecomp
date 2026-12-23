// std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$allocator@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E72C8, 325 bytes, thiscall, `ret 4`; size TU
// Identity: CHeroMorphDef::operator= 0x004E6F0B calls it at +0x38, SkeletalMorphs (Ego_r.pdb), whose element of 12 bytes is copied as a word and two words.
// Callees: _M_allocate_and_copy 0x004E741D and _M_clear 0x004E740F, both out of line.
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
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSkeletalMorphs.h"
template std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >& std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::operator=(const std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >&);
