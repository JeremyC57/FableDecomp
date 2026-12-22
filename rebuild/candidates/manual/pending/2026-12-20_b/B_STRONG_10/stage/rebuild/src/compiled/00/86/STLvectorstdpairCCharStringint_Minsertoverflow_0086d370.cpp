// std::vector<CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@V?$allocator@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@@std@@@std@@IAEXPAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@ABV345@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Layout: vector3 pointers; pair stride8 and CCharString at+0 from ctor99ec30 indexed access.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CRandomAppearanceMorph.h"
#include "stlport/fable_containers.h"
template void std::vector<CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph >::_M_insert_overflow(CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph*, const CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph&, const std::__false_type&, unsigned int, bool);
