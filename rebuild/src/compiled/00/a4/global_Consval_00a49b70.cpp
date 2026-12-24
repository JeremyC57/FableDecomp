// std::_Construct<T, T>(T*, const T&), T = CLipSyncPhonemeSample -- STLport 4.6 _construct.h: null-tested placement copy of a lip-sync phoneme sample: symbol, id, counted speech frame
// Leaf: ??$_Construct@VCLipSyncPhonemeSample@@V1@@std@@YIXPAVCLipSyncPhonemeSample@@ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A49B70, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy of the same class (0x00A49BC0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

template void __fastcall std::_Construct(CLipSyncPhonemeSample*, const CLipSyncPhonemeSample&);
