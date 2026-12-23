// std::_Construct<T, T>(T*, const T&), T = std::pair<const CCharString, CCountedPointer<CConsoleInputBase> > -- STLport 4.6 _construct.h: null-tested placement copy of the console input map node value: name string and counted pointer
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EEE50, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: stands behind the _M_find and the destructor of map<CCharString, CCountedPointer<CConsoleInputBase> > (0x009EED20, 0x009EEDC0). It was modelled as CMeshBankManager::CMeshDataBankInfo (same bytes).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CConsoleInputBase;
typedef std::pair<const CCharString, CCountedPointer<CConsoleInputBase> > Value;
template void __fastcall std::_Construct(Value*, const Value&);
