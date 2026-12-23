// Leaf: ?_M_fill_insert@?$vector@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$allocator@U?$pair@KVCEntry@CSkeletalMorphs@@@std@@@2@@std@@IAEXPAU?$pair@KVCEntry@CSkeletalMorphs@@@2@IABU32@@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"
template void std::vector<std::pair<unsigned long, CSkeletalMorphs::CEntry>, std::allocator<std::pair<unsigned long, CSkeletalMorphs::CEntry> > >::_M_fill_insert(std::pair<unsigned long, CSkeletalMorphs::CEntry> *, unsigned int, std::pair<unsigned long, CSkeletalMorphs::CEntry> const &);
