// std::list<CQuestManager::CQuestCard>::insert(iterator, const CQuestCard&) (STLport 4.6 _list.h; the list is CQuestManager::AvailableQuestCardTypes, Ego_r.pdb). Called by CQuestManager::AddFeatCard 0x004B14F0 and AddAvailableQuestCardType 0x004B1670.
// Leaf: ?insert@?$list@VCQuestCard@CQuestManager@@V?$allocator@VCQuestCard@CQuestManager@@@std@@@std@@QAE?AU?$_List_iterator@VCQuestCard@CQuestManager@@U?$_Nonconst_traits@VCQuestCard@CQuestManager@@@std@@@2@U32@ABVCQuestCard@CQuestManager@@@Z
// Naming (R1, 2026-12-24): the self was ?Insert@CRetailList_004b99e0@@QAE?AUSIterator_004b99e0@@U2@ABUSValue_004b99e0@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B99E0, length 96 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#include "engine/CQuestManager.h"
template std::list<CQuestManager::CQuestCard>::iterator std::list<CQuestManager::CQuestCard>::insert(std::list<CQuestManager::CQuestCard>::iterator, const CQuestManager::CQuestCard&);
