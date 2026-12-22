// Leaf: ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER_CONTAINSREGION_BOOL_ARMS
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
bool CQuestManager::IsActiveQuestInRegion(const CRegion& region) const
{
    for (std::list<CCountedPointer<CActiveQuest> >::const_iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        if (it->Data->ContainsRegion(region))
            return true;
    }
    return false;
}
