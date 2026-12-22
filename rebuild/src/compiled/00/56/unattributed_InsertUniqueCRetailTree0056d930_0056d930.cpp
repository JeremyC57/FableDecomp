// std::_Rb_tree<NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> >::insert_unique(value_type const&) -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ?insert_unique@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@2@@std@@_N@2@ABU?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056D930, 180 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x0056AD40 (CTCBoastUI::Activate) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?InsertUnique_CRetailTree_0056d930@CRetailTree_0056d930@@QAE?AUSPairIB@@ABUSValue@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"
namespace NUISystem { class CMenuEntry; }

template std::pair<std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> > >, bool> std::_Rb_tree<NUISystem::CMenuEntry*, std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>, std::_Select1st<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> >, std::less<NUISystem::CMenuEntry*>, std::allocator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> > >::insert_unique(std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> const&);
