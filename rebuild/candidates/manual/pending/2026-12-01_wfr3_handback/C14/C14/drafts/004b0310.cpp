// CQuestManager::CActiveQuest::CActiveQuest(long id, const CCharString& quest_name, const CScriptInfo& script_info, CScriptBase* script,
// CScriptDataBase* script_data, bool loaded_resources) -- constructor: id and script info, the script and its data
// adopted by counted pointers, no regions, persistent, the resources flag and the quest name.
// Leaf: ??0CActiveQuest@CQuestManager@@QAE@JABVCCharString@@ABVCScriptInfo@@PAVCScriptBase@@PAVCScriptDataBase@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B0310, length 213 bytes, `ret 18h`.
// Callees: operator new @ 0x00BFEA1A (two 12-byte count blocks with the per-type deleters 0x004B6AD0
// ?DeleteData@?$CCountedPointer@VCScriptBase@@@@SIXPAX@Z and 0x004B6AE0 ?DeleteData@?$CCountedPointer@VCScriptDataBase@@@@SIXPAX@Z),
// CCharString copy ctor @ 0x0099EC30.
// Layout: Ego_r.pdb CActiveQuest with the retail 12-byte vector (members after Regions sit 4 lower): ID +0x00,
// PScriptInfo +0x04, PScript +0x08, Regions +0x10, MarkerPosition +0x1c (not initialised), Persistent +0x24,
// LoadedResources +0x25, PScriptData +0x28, QuestName +0x30.
// Shape: the CCountedPointer(T*) constructor inlined twice: object stored, then for a non-null object a null-checked block
// {1, DeleteData, object re-read through this}; the name copy is duplicated into all three tails of the second pointer's branches.
// Port (wfr3 C14, u7): the row-local CActiveQuest / CCountedPointer<T, Destroy> / SCountBlock / CRegionVector / C2DCoordI / CCharString
//   views and the made-up deleters DestroyScript / DestroyScriptData become the nested CQuestManager::CActiveQuest of
//   engine/CQuestManager.h (FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST + _ACTIVATEMULTIPLEQUESTS declare this ctor, the landed 0x004B3CE0 set)
//   on engine/CCountedPointer.h, fable_string.h and engine/C2DCoordI.h. Self: the Ego_r / FableWin spelling (the script info by
//   const reference, nested in CQuestManager), the one landed caller 0x004B3CE0 already binds.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "fable_string.h"
#include "engine/CScriptBase.h"
#include "engine/CScriptDataBase.h"
#include "engine/CQuestManager.h"

CQuestManager::CActiveQuest::CActiveQuest(long id, const CCharString& quest_name, const CScriptInfo& script_info, CScriptBase* script,
                                          CScriptDataBase* script_data, bool loaded_resources)
    : ID(id)
    , PScriptInfo(&script_info)
    , PScript(script)
    , Persistent(true)
    , LoadedResources(loaded_resources)
    , PScriptData(script_data)
    , QuestName(quest_name)
{
}
