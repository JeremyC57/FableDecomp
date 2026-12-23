// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x0056D440 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DD20, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<NUISystem::CMenuEntry*, std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>,
//   std::_Select1st<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> >, std::less<NUISystem::CMenuEntry*>,
//   std::allocator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast> > >, the type of the landed callee 0x0056D440 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x0056DE00, directly follows the container's constructor 0x0056DDC0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase0056d440@@QAE@XZ, shared with 0x0056DE00.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_MAP
namespace NUISystem { class CMenuEntry; }
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"

template std::_Rb_tree<NUISystem::CMenuEntry*, std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast >, std::_Select1st<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast > >, std::less<NUISystem::CMenuEntry* >, std::allocator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast > > >::~_Rb_tree();
