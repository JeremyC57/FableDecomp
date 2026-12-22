// std::__uninitialized_fill_n for std::pair<const CRegion*, C3DVector> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@PBVCRegion@@VC3DVector@@@std@@IU12@@std@@YIPAU?$pair@PBVCRegion@@VC3DVector@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F683, oracle length 38 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template std::pair<const CRegion*, C3DVector>* __fastcall std::__uninitialized_fill_n(std::pair<const CRegion*, C3DVector>*, unsigned int, const std::pair<const CRegion*, C3DVector>&, const std::__false_type&);
