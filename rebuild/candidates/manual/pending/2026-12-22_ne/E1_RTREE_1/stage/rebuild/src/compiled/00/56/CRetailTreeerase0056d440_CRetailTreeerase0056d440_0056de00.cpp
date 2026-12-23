// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x0056D440 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@U?$less@PAVCMenuEntry@NUISystem@@@std@@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@6@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DE00, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast, std::less<NUISystem::CMenuEntry*>, std::allocator<std::pair<NUISystem::CMenuEntry*
//   const, CQuestManager::CBoast> > >, the type of the landed callee 0x0056D440 (_M_erase).
// Name: FableWin.pdb, tc_boast_ui.obj. Order: this body directly follows the container's constructor 0x0056DDC0; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase0056d440@@QAE@XZ, shared with 0x0056DD20.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_MAP
namespace NUISystem { class CMenuEntry; }
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"

template std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast, std::less<NUISystem::CMenuEntry* >, std::allocator<std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast > > >::~map();
