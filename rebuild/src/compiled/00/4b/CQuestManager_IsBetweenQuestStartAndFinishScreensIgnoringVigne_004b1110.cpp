// CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const -- whether a quest that is no vignette is between its start and finish screens
// Leaf: ?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QBE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004B1110, 133 bytes.
// Callees: GetActiveQuestCardFromScriptName 0x004B0C80, the const LowerBound of the component map 0x004365B0, CTCQuestCard::IsVignette 0x007022E0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_CARDFROMSCRIPTNAME
#define FABLE_RETAIL_CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCQuestCard.h"
#include "engine/CQuestManager.h"

bool CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const
{
    for (unsigned long i = 0; i < BetweenStartAndEndScreenQuests.size(); ++i) {
        const CThing* card = GetActiveQuestCardFromScriptName(BetweenStartAndEndScreenQuests[i]);
        const CTCQuestCard* quest_card;
        if (card && !card->IsDead() && card->PeekTC(&quest_card) && !quest_card->IsVignette())
            return true;
    }
    return false;
}
