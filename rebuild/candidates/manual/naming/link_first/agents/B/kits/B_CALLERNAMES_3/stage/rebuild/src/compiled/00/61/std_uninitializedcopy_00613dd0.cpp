// std::__uninitialized_copy for CTCInventoryMap::CUIMiniMapMarker -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAVCUIMiniMapMarker@CTCInventoryMap@@PAV12@@std@@YIPAVCUIMiniMapMarker@CTCInventoryMap@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00613DD0, 84 bytes (+12 int3), `ret 8` (/Gr TU: first in ecx -> esi, last in
// Callers: the CUIMiniMapMarker vector growth / insert helpers 0x006182F0, 0x00618860 (four call sites) of
// Callee: CCharString::CCharString(const CCharString&) 0x0099EC30 (the UIDefName member).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
template CTCInventoryMap::CUIMiniMapMarker* __fastcall std::__uninitialized_copy<CTCInventoryMap::CUIMiniMapMarker*, CTCInventoryMap::CUIMiniMapMarker*>(CTCInventoryMap::CUIMiniMapMarker*, CTCInventoryMap::CUIMiniMapMarker*, CTCInventoryMap::CUIMiniMapMarker*, const std::__false_type&);
