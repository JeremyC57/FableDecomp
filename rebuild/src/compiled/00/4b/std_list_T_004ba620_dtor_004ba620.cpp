// std::list<CQuestManager::CObjective>::~list() -- STLport 4.6 _list.h: clears the list, then frees the sentinel node (the base destructor, expanded)
// Leaf: ??1?$list@VCObjective@CQuestManager@@V?$allocator@VCObjective@CQuestManager@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BA620
// Identity: it calls clear 0x004B8C50, the member of _List_base<CQuestManager::CObjective>; Fable.exe has the two base destructors (0x004B9AF0, 0x004B9B60)
//   before the two list destructors (0x004BA590, 0x004BA620), in the order CBoast, CObjective of the two clear functions.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#include "engine/CQuestManager.h"
extern template void std::_List_base<CQuestManager::CObjective, std::allocator<CQuestManager::CObjective> >::clear();   // 0x004B8C50
template std::list<CQuestManager::CObjective, std::allocator<CQuestManager::CObjective> >::~list();
