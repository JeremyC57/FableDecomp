// std::_Construct<T, T>(T*, const T&), T = CDataMarkerOutput::CElement -- STLport 4.6 _construct.h: null-tested placement copy of a data-marker element: two strings and a word
// Leaf: ??$_Construct@VCElement@CDataMarkerOutput@@V12@@std@@YIXPAVCElement@CDataMarkerOutput@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD4E30, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x00CD4E60, 0x00CD4EA0). It was modelled as CSymbolMap::CSymbolInfo (same bytes, that one is 0x009E5F60).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CDataMarkerOutput.h"
#include "stlport/fable_containers.h"
typedef CDataMarkerOutput::CElement Value;
template void __fastcall std::_Construct(Value*, const Value&);
