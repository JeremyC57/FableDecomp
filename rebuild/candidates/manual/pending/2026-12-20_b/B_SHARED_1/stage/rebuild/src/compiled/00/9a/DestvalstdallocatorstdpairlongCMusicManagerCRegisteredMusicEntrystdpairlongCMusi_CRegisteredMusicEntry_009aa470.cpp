// std::_Destroy(std::pair<const CCharString, CCharString>*) -- STLport 4.6 _construct.h: p->~T() expanded
// Leaf: ??$_Destroy@U?$pair@$$CBVCCharString@@V1@@std@@@std@@YIXPAU?$pair@$$CBVCCharString@@V1@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AA470; unreferenced in retail (no call, no data).
// Identity: same body as the pair destructor 0x009A9010; the higher one of the two is _Destroy, as in the other objects (FableWin.pdb has the name).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<const CCharString, CCharString> Value;
template void __fastcall std::_Destroy(Value*);
