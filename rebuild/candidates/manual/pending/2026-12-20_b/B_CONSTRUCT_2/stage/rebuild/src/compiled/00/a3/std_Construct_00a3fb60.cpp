// std::_Construct<T, T>(T*, const T&), T = std::pair<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> -- STLport 4.6 _construct.h: null-tested placement copy of a channel map entry: two name strings and the channel pointer
// Leaf: ??$_Construct@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@U12@@std@@YIXPAU?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3FB60, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x00A3FBC0, 0x00A3FC00). It was modelled as CSymbolMap::CSymbolInfo (same bytes, that one is 0x009E5F60).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CSoundAtmosChannelLH;
typedef std::pair<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> Value;
template void __fastcall std::_Construct(Value*, const Value&);
