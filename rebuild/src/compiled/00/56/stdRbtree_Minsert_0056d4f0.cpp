// std::_Rb_tree<..>::_M_insert(x, y, v, w) of std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast> -- a new node beside y
// Leaf: ?_M_insert@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@2@0@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0056D4F0, 202 bytes.
// operator[] 0x0056D930 of the map is called by CTCBoastUI::Activate 0x0056AD40. Callees: malloc, the copy constructor of CBoast 0x004B73A0,
// std::_Rb_global<bool>::_Rebalance 0x0042971D.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"

namespace NUISystem { class CMenuEntry; }
typedef std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> BoastEntry;
typedef std::_Rb_tree<NUISystem::CMenuEntry*, BoastEntry, std::_Select1st<BoastEntry>, std::less<NUISystem::CMenuEntry*>, std::allocator<BoastEntry> > BoastTree;
template BoastTree::iterator BoastTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const BoastEntry&, std::_Rb_tree_node_base*);
