// CQuestManager::RemoveAllAvailableQuestCards() -- empty the list of quest cards on offer and mark the cards for an update
// Leaf: ?RemoveAllAvailableQuestCards@CQuestManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AFDB0, 20 bytes.
// Name: Ego_r.pdb (0x004B6380, 20 bytes) and FableWin.pdb. The callee 0x004B8BB0 clears a list of CQuestManager::CQuestCard; +0x58 is AvailableQuestCardTypes and
//   +0x8F QuestCardsNeedUpdating; the only caller is CGameScriptInterface::RemoveAllAvailableQuestCardsFromGuild 0x00891510, on the quest manager.
//   The old name CEngine::ChangeCameraAngle came from another function with the same bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CQUESTMANAGER_REMOVEALLAVAILABLEQUESTCARDS
#include "engine/CQuestManager.h"

void CQuestManager::RemoveAllAvailableQuestCards()
{
    ((std::_List_base<CQuestCard, std::allocator<CQuestCard> >*)AvailableQuestCardTypes)->clear();   // 0x004B8BB0
    QuestCardsNeedUpdating = true;
}
