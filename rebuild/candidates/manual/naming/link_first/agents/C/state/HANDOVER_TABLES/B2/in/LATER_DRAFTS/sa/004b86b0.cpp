// std::_Destroy<pair<CCharString, CPersistInfo> >(pair*) -- STLport 4.6 _construct.h `_Destroy(_Tp* __pointer) { __pointer->~_Tp(); }` with the implicit
//   destructor of the element of the two persist-script maps (NQuestManager::CRuntimeQuestPersistence) expanded in place
// Leaf: ??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B86B0, the pointer in ecx (the /Gr TU's __fastcall); unreferenced in retail (no call, no data).
// Identity: three CCharString at +0, +4 and +8, destroyed from the last: pair<CCharString, CPersistInfo>, whose destructor 0x004B6A80, copy constructor
//   0x004B7490 and operator= 0x004B7650 are landed in this unit. It stands among the unit's _Construct / _Destroy functions (0x004B82F0 _Construct and
//   0x004B83B0 _Destroy of CQuestCard). Was named ~pair<CCharString, CSymbolMap::CSymbolInfo>, which is 0x006FB460; retail holds one body per name.
//   Ego_r.pdb and FableWin.pdb list ~pair of this instance as compiler-generated (tpi_flags.py).
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL         // the /Gr TU's _construct.h _Destroy as a __fastcall COMDAT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TPersistEntry;

template void __fastcall std::_Destroy<TPersistEntry>(TPersistEntry*);
