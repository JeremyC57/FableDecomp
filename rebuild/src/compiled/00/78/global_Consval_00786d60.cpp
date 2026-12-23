// std::_Construct<T, T>(T*, const T&), T = CTCSkeletalMorph::CSkeletalMorph -- STLport 4.6 _construct.h: null-tested placement copy of a skeletal morph entry: id, name string, strength
// Leaf: ??$_Construct@VCSkeletalMorph@CTCSkeletalMorph@@V12@@std@@YIXPAVCSkeletalMorph@CTCSkeletalMorph@@ABV12@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00786D60, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x00786DA0, 0x00786DE0). It was modelled as a nameless record.
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CTCSkeletalMorph.h"
#include "stlport/fable_containers.h"
typedef CTCSkeletalMorph::CSkeletalMorph Value;
template void __fastcall std::_Construct(Value*, const Value&);
