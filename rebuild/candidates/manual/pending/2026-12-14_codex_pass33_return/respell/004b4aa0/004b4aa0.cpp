// Leaf: ?ActivateQuestCard@CQuestManager@@QAE_NPAVCThing@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTCARDS
#define FABLE_RETAIL_CQUESTMANAGER_QUESTCARDTYPES
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTCQUESTCARD_FEATACCESSORS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CARD_ACTIVATION_PASS33
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GUILDSEALRECALLPOS
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"
#include "engine/CPlayerGui.h"
#include "engine/CQuestManager.h"
#include "engine/CWorld.h"

bool CQuestManager::ActivateQuestCard(CThing* card, bool loadResources)
{
    Objectives.clear();
    if (card && !card->IsDead()) {
        // A live argument must be a quest card. The retail call requires its component.
        CTCQuestCard* quest;
        card->GetTC(&quest);
        if (quest->IsActivatable()) {
            CDefPointer<const CQuestCardDef> def = quest->GetPDef();
            if (!def.IsNull()) {
                if (!IsActiveQuestBetweenQuestStartAndFinishScreensInRegion(quest->GetRegionName())) {
                    if (ActivateQuest(quest->GetScriptQuestName(), true, loadResources)) {
                        ActiveQuestCards.push_back(card);
                        card->SetInLimbo(true);
                        card->SetAsGameStatePersisted(true);
                        World.GuildSealRecallPos = C3DVector(0.0f, 0.0f, 0.0f);
                        World.GuildSealRecallAngleXY = 0.0f;
                        {
                            const CCharString& name = card->GetDefName();
                            RemoveAvailableQuestCardType(name);
                        }
                        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
