#include "rebuild_abi.h"
#include <cstdio>
struct CQuestCardList;
static void *g_sub_4afdb0=0;
extern "C" void FABLE_FASTCALL ClearQuestCards_4b8bb0(CQuestCardList *sub){ g_sub_4afdb0=sub; }
class CQuestManager { public: char pad00[0x58]; char AvailableQuestCardTypes[0x8f-0x58]; unsigned char QuestCardsNeedUpdating; void RemoveAllAvailableQuestCards(); };
void CQuestManager::RemoveAllAvailableQuestCards(){ ClearQuestCards_4b8bb0((CQuestCardList*)&AvailableQuestCardTypes[0]); QuestCardsNeedUpdating=1; }
int main(){
    CQuestManager e; e.QuestCardsNeedUpdating=0; e.RemoveAllAvailableQuestCards();
    if(e.QuestCardsNeedUpdating!=1||g_sub_4afdb0!=(void*)&e.AvailableQuestCardTypes[0]){std::printf("BAD\n");return 1;}
    std::printf("CAMANGLE_OK\n"); return 0;
}