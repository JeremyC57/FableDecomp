// CQuestManager::IsQuestActive(const CCharString& quest_name) const -- walk the active-quest list and report whether one of the active quests carries the given quest name
// Leaf: ?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AF610, 85 bytes (96 with padding), `ret 4` (__fastcall).
// Identity: Ego_r.pdb `?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z`; the landed callers CQuestManager::Update
//   0x004B4490 and DeactivateQuest 0x004B3A20 declare 0x004AF610 as IsQuestActive (labels chunk 322).
// Callees: CBasicString<char>::Compare 0x00411570 (the inlined CCharString equality; its body stands in fable_string.h, see Shape).
// Layout (retail): CQuestManager ActiveQuests (STLport list<CCountedPointer<CActiveQuest> >, head-node pointer) +0x38
//   (as the landed Update 0x004B4490); list node {_M_next, _M_prev, _M_data}, the counted pointer's Data at node +8;
//   CActiveQuest QuestName +0x30 (Ego_r.pdb +0x34: ID, PScriptInfo, PScript (8), Regions (12 in STLport),
//   MarkerPosition, Persistent, LoadedResources, PScriptData (8)). The classes are the ones of engine/CQuestManager.h, CCharString the one of fable_string.h.
// Shape: STLport list walk with the end iterator cached before the loop (the head node stays in ebx) and the searched
//   name's data pointer hoisted out of the loop (VC7.1 does that only when it can see Compare's body only reads memory:
//   the declared-only callee reloads it every pass); the quest name read through the counted pointer's `operator->` (`add eax,30h ; mov
//   eax,[eax]`); the inline CCharString::operator== (same pointer -> true; both non-null and equal length -> Compare
//   == 0) as the landed CThingSwitch::OnThingWithScriptNameApplied 0x0083CC10.
// Label correction: catalogued as `CQuest_Array_FindByName`; CQuestManager::IsQuestActive (as labels chunk 322).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
#include "fable_string.h"
#include "engine/CQuestManager.h"

bool CQuestManager::IsQuestActive(const CCharString& quest_name) const
{
    std::list<CCountedPointer<CActiveQuest> >::const_iterator end = ActiveQuests.end();
    for (std::list<CCountedPointer<CActiveQuest> >::const_iterator it = ActiveQuests.begin(); it != end; ++it)
        if ((*it)->QuestName == quest_name)
            return true;
    return false;
}
