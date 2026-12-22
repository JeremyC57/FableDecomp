// Leaf: ?AddPRegion@CActiveQuest@CQuestManager@@QAEXPBVCRegion@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_ADDPREGION
#define FABLE_RETAIL_CQUESTMANAGER_ISACTIVEQUESTINREGION
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
class CRegion;
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"
void CQuestManager::CActiveQuest::AddPRegion(const CRegion* region)
{
    if (region) {
        if (std::find(Regions.begin(), Regions.end(), region) == Regions.end())
            Regions.push_back(region);
    } else
        Regions.clear();
}
