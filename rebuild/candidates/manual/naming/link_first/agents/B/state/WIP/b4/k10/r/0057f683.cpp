// Leaf: ??$__uninitialized_fill_n@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template std::pair<const CRegion*, C3DVector>* __fastcall std::__uninitialized_fill_n(std::pair<const CRegion*, C3DVector>*, unsigned int, const std::pair<const CRegion*, C3DVector>&, const std::__false_type&);
