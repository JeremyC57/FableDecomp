// std::_Construct<T, T>(T*, const T&), T = CTCInventoryMap::CUIMiniMapMarker -- STLport 4.6 _construct.h: null-tested placement copy of an inventory-map marker: region, def-name string, position, two longs, angle
// Leaf: ??$_Construct@VCUIMiniMapMarker@CTCInventoryMap@@V12@@std@@YIXPAVCUIMiniMapMarker@CTCInventoryMap@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00613D20, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x00613DD0, 0x00613E30).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
#include "stlport/fable_containers.h"
typedef CTCInventoryMap::CUIMiniMapMarker Value;
template void __fastcall std::_Construct(Value*, const Value&);
