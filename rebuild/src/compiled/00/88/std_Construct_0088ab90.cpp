// std::_Construct<T, T>(T*, const T&), T = C3DSkeletalBoneMorph -- STLport 4.6 _construct.h: null-tested placement copy of a bone morph: name string, name CRC, scaling
// Leaf: ??$_Construct@VC3DSkeletalBoneMorph@@V1@@std@@YIXPAVC3DSkeletalBoneMorph@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088AB90, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x0088ABC0, 0x0088AC20). It was modelled as pair<CCharString, C3DHelperPoint> (same bytes, that one is 0x00A6ED30).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
#include "stlport/fable_containers.h"
typedef C3DSkeletalBoneMorph Value;
template void __fastcall std::_Construct(Value*, const Value&);
