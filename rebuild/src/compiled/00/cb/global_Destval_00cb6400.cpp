// std::_Destroy<std::pair<CCharString, CScriptInfo>>(std::pair<CCharString, CScriptInfo>*) -- destroy a pair in place (STLport stl/_construct.h)
// Leaf: ??$_Destroy@U?$pair@VCCharString@@VCScriptInfo@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB6400; no vftable store.
// Name: _Destroy of the pair whose destructor is 0x00CB6000 and deleting destructor 0x00CB6200.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CScriptInfo.h"

template void __fastcall std::_Destroy<std::pair<CCharString, CScriptInfo> >(std::pair<CCharString, CScriptInfo>*);
