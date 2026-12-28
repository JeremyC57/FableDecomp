// std::_Construct(CQuestManager::CObjective*, const CQuestManager::CObjective&) -- STLport 4.6 _construct.h: null-tested placement copy
// Leaf: ??$_Construct@VCObjective@CQuestManager@@V12@@std@@YIXPAVCObjective@CQuestManager@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B8330, 31 bytes, __fastcall; nothing in Fable.exe refers to it.
// Name: descriptive by its place, among the functions of CQuestManager (its list of CObjective: 0x004B8AC0 makes the node). The record is in Ego_r.pdb and FableWin.pdb.
// Callee: CWideString::CWideString(const CWideString&) 0x0099B720.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
class CScriptInfo;
class CScriptDataBase;
class CScriptInfoManager;
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(CQuestManager::CObjective*, const CQuestManager::CObjective&);
