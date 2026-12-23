// std::_Construct<T, T>(T*, const T&), T = ParticleAndEndPoints -- STLport 4.6 _construct.h: null-tested placement copy of an object-augmentation particle record: two dummy names, three longs
// Leaf: ??$_Construct@UParticleAndEndPoints@@U1@@std@@YIXPAUParticleAndEndPoints@@ABU1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x007696A0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: the group's __uninitialized_copy / __uninitialized_fill_n of the same struct stand at 0x007697C0 / 0x00769810.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/ParticleAndEndPoints.h"
#include "stlport/fable_containers.h"
typedef ParticleAndEndPoints Value;
template void __fastcall std::_Construct(Value*, const Value&);
