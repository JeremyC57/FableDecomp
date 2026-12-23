// __thiscall std::_Rb_tree<class NUISystem::CMenuEntry *, struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>, struct std::_Select1st<struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>>, struct std::less<class NUISystem::CMenuEntry *>, class std::allocator<struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>>>::~_Rb_tree<class NUISystem::CMenuEntry *, struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>, struct std::_Select1st<struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>>, struct std::less<class NUISystem::CMenuEntry *>, class std::allocator<struct std::pair<class NUISystem::CMenuEntry *const, class CQuestManager::CBoast>>>(void)
// Leaf: ??1?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DD20
// Name: calls the landed _M_erase of this tree at 0056d440.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0056D440 + pair order. Was ??1CRetailTree_erase0056d440@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0056D440 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_MAP
namespace NUISystem { class CMenuEntry; }
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"

template std::_Rb_tree<NUISystem::CMenuEntry*, std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast >, std::_Select1st<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast > >, std::less<NUISystem::CMenuEntry* >, std::allocator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast > > >::~_Rb_tree();
