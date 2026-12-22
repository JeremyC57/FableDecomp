// Leaf: ??$__uninitialized_copy@PBU?$pair@KVC3DVector@@@std@@PAU12@@std@@YIPAU?$pair@KVC3DVector@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::pair<unsigned long, C3DVector> CPair;
template CPair* __fastcall std::__uninitialized_copy<const CPair*, CPair*>(const CPair*, const CPair*, CPair*, const std::__false_type&);
