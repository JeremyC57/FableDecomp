// std::_Construct<T, T>(T*, const T&), T = CGenericVar -- STLport 4.6 _construct.h: null-tested placement copy of a generic variable: vftable, type, string and the values
// Leaf: ??$_Construct@VCGenericVar@@V1@@std@@YIXPAVCGenericVar@@ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EDFE0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x009EE0A0, 0x009EE100).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
typedef CGenericVar Value;
template void __fastcall std::_Construct(Value*, const Value&);
