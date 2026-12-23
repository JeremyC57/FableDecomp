// std::__uninitialized_copy for std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00673CA0, length 65 bytes, `ret 8`.
// Callers: 0x00673F90 (vector allocate-and-copy) and 0x00674300 (vector assign); same TU as 0x00673C60.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>* __fastcall std::__uninitialized_copy(const std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, const std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, const std::__false_type&);
