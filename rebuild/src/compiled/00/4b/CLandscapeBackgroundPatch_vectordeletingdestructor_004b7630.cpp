// CQuestManager::CObjective::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCObjective@CQuestManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B7630, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: descriptive by its place, among the functions of CQuestManager (its list of CObjective: 0x004B8AC0 makes the node). The record is in Ego_r.pdb and FableWin.pdb.
// Callee: CWideString::~CWideString 0x0099B510 on Name (+0). ??_GCWideString has the same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
class CScriptInfo;
class CScriptDataBase;
class CScriptInfoManager;
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(CQuestManager::CObjective* object) { delete object; }
}
