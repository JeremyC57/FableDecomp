// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, C3DMeshVolume> -- STLport 4.6 _construct.h: null-tested placement copy of a named mesh volume
// Leaf: ??$_Construct@U?$pair@VCCharString@@VC3DMeshVolume@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DMeshVolume@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6FDC0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: the group's __uninitialized_copy / __uninitialized_fill_n of the same pair stand at 0x00A6FED0 / 0x00A6FF40.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/C3DMeshVolume.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, C3DMeshVolume> Value;
template void __fastcall std::_Construct(Value*, const Value&);
