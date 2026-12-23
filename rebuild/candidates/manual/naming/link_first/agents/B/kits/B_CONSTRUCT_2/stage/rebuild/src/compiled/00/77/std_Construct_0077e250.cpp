// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, C3DVector> -- STLport 4.6 _construct.h: null-tested placement copy of a named vector
// Leaf: ??$_Construct@U?$pair@VCCharString@@VC3DVector@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DVector@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077E250, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x0077E280, 0x0077E2E0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, C3DVector> Value;
template void __fastcall std::_Construct(Value*, const Value&);
