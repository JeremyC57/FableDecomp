// std::__uninitialized_copy for std::pair<const CRegion*, C3DVector> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@PBVCRegion@@VC3DVector@@@std@@PAU12@@std@@YIPAU?$pair@PBVCRegion@@VC3DVector@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F658, oracle length 43 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template std::pair<const CRegion*, C3DVector>* __fastcall std::__uninitialized_copy(std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, const std::__false_type&);
