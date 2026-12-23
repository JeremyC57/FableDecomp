// std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_allocate_and_copy(size_type n, const std::pair<unsigned long, CSkeletalMorphs::CEntry>* first, const std::pair<unsigned long, CSkeletalMorphs::CEntry>* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@KVCEntry@CSkeletalMorphs@@@std@@@?$vector@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$allocator@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@@2@@std@@IAEPAU?$pair@KVCEntry@CSkeletalMorphs@@@1@IPBU21@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E741D, 80 bytes, `ret 0Ch` (size-optimised TU: unaligned entry,
//   `pop ecx` after malloc). `this` (the vector) is never read: the allocator is empty.
// Identity (proven): its one caller is the operator= of the same vector, 0x004E72C8, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0).
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CSkeletalMorphs.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CSkeletalMorphs.h"
template std::pair<unsigned long, CSkeletalMorphs::CEntry>* std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_allocate_and_copy<const std::pair<unsigned long, CSkeletalMorphs::CEntry>*>(unsigned int, const std::pair<unsigned long, CSkeletalMorphs::CEntry>*, const std::pair<unsigned long, CSkeletalMorphs::CEntry>*);
