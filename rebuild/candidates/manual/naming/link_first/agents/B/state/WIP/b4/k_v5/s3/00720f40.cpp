// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@V?$allocator@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@@2@@std@@IAEXPAU?$pair@VCEntry@CSkeletalMorphs@@M@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"
template void std::vector<std::pair<CSkeletalMorphs::CEntry, float>, std::allocator<std::pair<CSkeletalMorphs::CEntry, float> > >::_M_insert_overflow(std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> const &, std::__false_type const &, unsigned int, bool);
