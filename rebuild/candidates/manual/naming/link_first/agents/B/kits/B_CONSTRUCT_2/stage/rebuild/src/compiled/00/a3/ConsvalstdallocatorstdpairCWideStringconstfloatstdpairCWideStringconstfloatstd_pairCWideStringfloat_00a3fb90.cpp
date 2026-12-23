// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, CSoundAtmosLH*> -- STLport 4.6 _construct.h: null-tested placement copy of an atmos map entry: name string and the atmos pointer
// Leaf: ??$_Construct@U?$pair@VCCharString@@PAVCSoundAtmosLH@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@PAVCSoundAtmosLH@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3FB90, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same pair (0x00A3FC40, 0x00A3FC80). It was modelled as pair<CWideString, float>; the callee is the copy constructor of CCharString.
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CSoundAtmosLH;
typedef std::pair<CCharString, CSoundAtmosLH*> Value;
template void __fastcall std::_Construct(Value*, const Value&);
