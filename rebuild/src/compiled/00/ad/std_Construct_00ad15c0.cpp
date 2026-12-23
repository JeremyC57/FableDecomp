// std::_Construct<T, T>(T*, const T&), T = QuadricOptimiserInternals::COptimisedBone -- STLport 4.6 _construct.h: null-tested placement copy of an optimiser bone: name string, parent, remap flag, new index
// Leaf: ??$_Construct@VCOptimisedBone@QuadricOptimiserInternals@@V12@@std@@YIXPAVCOptimisedBone@QuadricOptimiserInternals@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD15C0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: the group's __uninitialized_copy / __uninitialized_fill_n of the same class stand at 0x00AD16C0 / 0x00AD1700.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/COptimisedBone.h"
#include "stlport/fable_containers.h"
typedef QuadricOptimiserInternals::COptimisedBone Value;
template void __fastcall std::_Construct(Value*, const Value&);
