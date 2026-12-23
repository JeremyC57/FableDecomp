// std::__uninitialized_fill_n for CTCInventoryMap::CUIMiniMapMarker -- STLport 4.6
// Leaf: ??$__uninitialized_fill_n@PAVCUIMiniMapMarker@CTCInventoryMap@@IV12@@std@@YIPAVCUIMiniMapMarker@CTCInventoryMap@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00613E30, 80 bytes, `ret 8`: __fastcall (first ecx, n edx; x and the empty tag by reference on
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
template CTCInventoryMap::CUIMiniMapMarker* __fastcall std::__uninitialized_fill_n<CTCInventoryMap::CUIMiniMapMarker*, unsigned int, CTCInventoryMap::CUIMiniMapMarker>(CTCInventoryMap::CUIMiniMapMarker*, unsigned int, const CTCInventoryMap::CUIMiniMapMarker&, const std::__false_type&);
