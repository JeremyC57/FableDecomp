// CGameScriptInterface::SetQuestCardObjective(const CCharString&, const CCharString&, const CCharString&, const CCharString&) const -- a new objective on a quest card; the hero hears it unless the card is a vignette
// Leaf: ?SetQuestCardObjective@CGameScriptInterface@@UBEXABVCCharString@@000@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00896A30, slot 296 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
#define FABLE_RETAIL_CQUESTMANAGER_CARDFROMSCRIPTNAME
#define FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CBASEOBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_ISVIGNETTE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CQuestManager.h"
#include "engine/CTCQuestCard.h"
#include "engine/CTCSoundPlayer.h"

void CGameScriptInterface::SetQuestCardObjective(const CCharString& quest_name, const CCharString& objective, const CCharString& region_1,
                                                 const CCharString& region_2) const
{
    if (CQuestManager::Get().SetQuestCardObjective(quest_name, objective, region_1, region_2) && CQuestManager::Get().IsQuestActive(quest_name)) {
        CThing* card = CQuestManager::Get().GetActiveQuestCardFromScriptName(quest_name);
        if (card && !card->IsDead()) {
            CTCQuestCard* quest_card;
            if (card->GetTC(&quest_card) && !quest_card->IsVignette()) {
                CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
                if (IS_THING_ALIVE(hero)) {
                    CTCSoundPlayer* sound_player;
                    if (hero->GetTC(&sound_player))
                        sound_player->PlayAttachedCriteria("LOG_ENTRY", false, true, false, -1);
                }
            }
        }
    }
}
