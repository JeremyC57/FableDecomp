// std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>::pair(const std::pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>&) -- the pair copy that builds the value of a map from a make_pair result
// Leaf: ??$?0PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@QAE@ABU?$pair@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056CB60, 29 bytes. Caller: CTCBoastUI::Activate 0x0056AD40 (`BoastGroups.insert(std::make_pair(menuEntry, boast))`),
//   which binds this name; make_pair is 0x0056CB40.
// Callee: CQuestManager::CBoast::CBoast(const CBoast&) 0x004B73A0.
// Form: explicit instantiation of the shared header's member template.
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CQuestManager.h"
namespace NUISystem { class CMenuEntry; }

template std::pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>::pair(const std::pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>&);
