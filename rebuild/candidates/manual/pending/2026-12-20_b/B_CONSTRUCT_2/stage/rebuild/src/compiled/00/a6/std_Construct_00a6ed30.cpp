// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, C3DHelperPoint> -- STLport 4.6 _construct.h: null-tested placement copy of a named helper point
// Leaf: ??$_Construct@U?$pair@VCCharString@@VC3DHelperPoint@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6ED30, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x00A6ED80, 0x00A6EDE0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/C3DHelperPoint.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, C3DHelperPoint> Value;
template void __fastcall std::_Construct(Value*, const Value&);
