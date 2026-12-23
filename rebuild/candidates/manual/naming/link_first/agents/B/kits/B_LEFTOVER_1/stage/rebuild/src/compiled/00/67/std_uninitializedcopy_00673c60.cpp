// std::__uninitialized_copy for std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00673C60, length 53 bytes, `ret 8`.
// Callers: 0x006741E0 (vector assign).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>* __fastcall std::__uninitialized_copy(const std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>*, const std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>*, std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>*, const std::__false_type&);
