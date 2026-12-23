// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$allocator@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@@2@@std@@IAEXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CRandomAppearanceMorph.h"
template void std::vector<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, std::allocator<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> > >::_M_insert_overflow(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> const &, std::__false_type const &, unsigned int, bool);
