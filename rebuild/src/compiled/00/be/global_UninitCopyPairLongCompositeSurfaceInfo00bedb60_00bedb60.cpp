// Leaf: ??$__uninitialized_copy@PAU?$pair@JVCCompositeSurfaceInfo@@@std@@PAU12@@std@@YIPAU?$pair@JVCCompositeSurfaceInfo@@@0@PAU10@00ABU__false_type@0@@Z
// std::__uninitialized_copy(std::pair<long, CCompositeSurfaceInfo>*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEDB60, length 66 bytes (+ int3 padding), `ret 8`.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "stlport/fable_containers.h"
#include "engine/CCompositeSurfaceInfo.h"
typedef std::pair<long, CCompositeSurfaceInfo> Element;
template Element* __fastcall std::__uninitialized_copy(Element*, Element*, Element*, const std::__false_type&);
