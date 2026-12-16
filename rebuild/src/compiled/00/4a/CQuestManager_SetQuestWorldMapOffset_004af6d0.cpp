// CQuestManager::SetQuestWorldMapOffset(const CCharString& questName, const C2DCoordI& offset) -- set the world-map marker position of the active quest with this script name (nothing when it is not active)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AF6D0, length 98 bytes (padded to 112), `ret 8`.
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`) inside the inlined CCharString equality.
// Layout: retail CQuestManager ActiveQuests (STLport list of CCountedPointer<CActiveQuest>) at +0x38, CActiveQuest
// MarkerPosition +0x1c and QuestName +0x30 (the landed GetActiveQuestFromScriptName 0x004AF5B0 model).
// Shape: the inlined GetActiveQuestFromScriptName walk (head in ebp, the name's block in esi read once after the empty
// test) written as a __forceinline bool finder with an out-pointer so esi/ebx are pushed only on the non-empty path and
// the hit goes straight to the two-dword marker copy.
// Leaf: ?SetQuestWorldMapOffset@CQuestManager@@QAEXABVCCharString@@ABVC2DCoordI@@@Z
// S1_QM2 (N3 S1 round 5, the CQuestManager header round): Ego_r.pdb + FableWin.pdb ?SetQuestWorldMapOffset@CQuestManager@@QAEXABVCCharString@@ABVC2DCoordI@@@Z
//   on engine/CQuestManager.h (the add-only opt-in FABLE_RETAIL_CQUESTMANAGER_SETQUESTWORLDMAPOFFSET; the typed ActiveQuests list and the
//   nested CActiveQuest of FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE / _ACTIVEQUEST, whose friend line gives MarkerPosition +0x1c and
//   QuestName +0x30), was the stand-in ?SetQuestWorldMapOffset@CQuestManagerRetail@@... with a global CActiveQuest, a hand-made list node,
//   local CCharString / C2DCoordI models and the stand-in finder CQuestManagerRetail::FindActiveQuest.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_SETQUESTWORLDMAPOFFSET
#include "fable_string.h"
#include "engine/CQuestManager.h"

void CQuestManager::SetQuestWorldMapOffset(const CCharString& quest_name, const C2DCoordI& offset)
{
    for (std::list<CCountedPointer<CActiveQuest> >::iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        CActiveQuest* quest = it->Data;
        if (quest->QuestName == quest_name) {
            quest->MarkerPosition = offset;
            return;
        }
    }
}
