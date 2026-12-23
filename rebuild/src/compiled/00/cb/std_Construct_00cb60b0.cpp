// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, CScriptInfo> -- STLport 4.6 _construct.h: null-tested placement copy of a named script registration
// Leaf: ??$_Construct@U?$pair@VCCharString@@VCScriptInfo@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB60B0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x00CB60F0, 0x00CB6160).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTINFO_CTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "rebuild_abi.h"
#include "engine/CScriptInfo.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, CScriptInfo> Value;
template void __fastcall std::_Construct(Value*, const Value&);
