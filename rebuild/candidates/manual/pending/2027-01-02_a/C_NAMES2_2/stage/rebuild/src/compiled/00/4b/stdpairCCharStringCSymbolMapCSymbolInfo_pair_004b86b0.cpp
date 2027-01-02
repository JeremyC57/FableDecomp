// std::_Destroy<pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> >(pair*) -- STLport stl/_construct.h: the destructor of the pair, expanded
// Leaf: ??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B86B0, 31 bytes, fastcall; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, quest_manager.obj, which has the pair too. The destructor of the pair is 0x004B6A80, with the same bytes; this one stands behind it, among the STLport helpers of
//   quest_manager.obj, where VC7.1 writes std::_Destroy. It was named as the destructor of pair<CCharString, CSymbolMap::CSymbolInfo> before, a pair that quest_manager.obj does not have.
// Callee: CCharString::~CCharString 0x0099EAE0, the third time by `jmp`.
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"

typedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TPersistEntry;

template void __fastcall std::_Destroy<TPersistEntry>(TPersistEntry*);
