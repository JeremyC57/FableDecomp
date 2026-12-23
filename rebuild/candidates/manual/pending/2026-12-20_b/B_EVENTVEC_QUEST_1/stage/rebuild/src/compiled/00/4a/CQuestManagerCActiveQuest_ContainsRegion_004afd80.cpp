// CQuestManager::CActiveQuest::ContainsRegion(const CRegion&) const -- true when the region is in the active quest's region list
// Leaf: ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z
// Model: the row-local std / CQuestManager models replaced by the shared headers with the opt-ins of 0x004AFDD0,
//   whose object already holds this body as a pick-any copy IDENTICAL to the landed row; the file-local address helper keeps it out of line.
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

namespace {
bool (CQuestManager::CActiveQuest::*AddressOfContainsRegion())(const CRegion&) const
{
    return &CQuestManager::CActiveQuest::ContainsRegion;
}
}
