// std::_Construct<T, T>(T*, const T&), T = C3DGeneratorObject -- STLport 4.6 _construct.h: null-tested placement copy of a mesh generator object: dummy-object base, name string, bank index, flag
// Leaf: ??$_Construct@VC3DGeneratorObject@@V1@@std@@YIXPAVC3DGeneratorObject@@ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A31E70, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x00A31EC0, 0x00A31F20).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/C3DGeneratorObject.h"
#include "stlport/fable_containers.h"
typedef C3DGeneratorObject Value;
template void __fastcall std::_Construct(Value*, const Value&);
