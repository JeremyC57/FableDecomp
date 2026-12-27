// CAIStateGroup_GameMaster::Update() -- takes the work building as the pub, walks to the seat, joins the game of the table, then runs the table until this creature
//   follows the hero or an action fails
// Leaf: ?Update@CAIStateGroup_GameMaster@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094D020, 1035 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Slot 12 of the class table 0x0128BFC4.
// Callees: CAIStateGroup_GoToPub::WalktoSeatAndSit 0x00949580, CTCTavernGame::RegisterGameMaster 0x0094D430, CTCVillageMember::GetPVillage 0x007EE540,
//   CTCFollowed::IsFollower 0x006D4D70, CTCRegionFollower::IsRegionFollower 0x006AEB60, CTCCreatureModeManager::AddMode 0x0073AE10 and RemoveMode 0x0073ABA0,
//   OfferPlayerAGame 0x0094CE60.
// GetSeat and ChooseAction are virtual (slots 14 and 15). CVectorMap::LowerBound is the const one 0x004365B0 for the village member, the followers and the region
//   followers, else 0x0040F020.
// Class table in the object: CIntelligentPointer<CThingBuilding> 0x01244344, of the pointer value that an assignment makes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_WALKTOSEATANDSIT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_REGISTERGAMEMASTER
#define FABLE_RETAIL_GOTOPUB_DRINK_PASS27
#define FABLE_RETAIL_CTCTAVERNGAMEMASTER_SETGAME
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameMaster.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCFollowed.h"
#include "engine/CTCRegionFollower.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_GameMaster.h"

inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }

void CAIStateGroup_GameMaster::Update()
{
    PPub = GetCreature().GetWorkBuilding();
    if (!IS_THING_ALIVE(PPub)) {
        Terminate();
        return;
    }
    if (ActionPointIndex == -1 && !GetSeat()) {
        AIAction_DoNothing();
        Terminate();
        return;
    }
    if (!Sitting) {
        if (!WalktoSeatAndSit(false)) {
            Terminate();
            return;
        }
        if (!IS_THING_ALIVE(PTable)) {
            Terminate();
            return;
        }
        CTCTavernGame* game;
        PTable->GetTC(TCI_TAVERN_GAME, &game);
        game->RegisterGameMaster(&GetCreature());
        CTCTavernGameMaster* master;
        GetCreature().GetTC(TCI_TAVERN_GAME_MASTER, &master);
        master->SetGame(game);
    }
    const CTCVillageMember* member;
    if (!GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &member)) {
        Terminate();
        return;
    }
    if (!member->GetPVillage()) {
        Terminate();
        return;
    }
    bool result;
    do {
        CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (hero) {
            const CTCFollowed* followed;
            if (hero->PeekTC(&followed) && followed->IsFollower(&GetCreature()))
                break;
            const CTCRegionFollower* region_follower;
            if (hero->PeekTC(&region_follower) && region_follower->IsRegionFollower(&GetCreature()))
                break;
        }
        CTCTavernGame* game = 0;
        if (!IS_THING_ALIVE(PTable))
            break;
        if (PTable->GetTC(TCI_TAVERN_GAME, &game) && game && game->IsGameBeingPlayed()) {
            if (!HandsOffMode) {
                HandsOffMode = true;
                CTCCreatureModeManager* mode_manager;
                GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager);
                mode_manager->AddMode(0x2d);
            }
        } else if (HandsOffMode) {
            HandsOffMode = false;
            CTCCreatureModeManager* mode_manager;
            GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager);
            mode_manager->RemoveMode(0x2d);
        }
        if (!game->IsGameBeingPlayed() && CWorld::GetFrame() > TimeNextReactToPlayer) {
            CThing* player = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (!player)
                break;
            CTCTargetingBase* targeting;
            player->GetTC(TCI_TARGETING, &targeting);
            CThing* target = targeting->GetPTargetedThing();
            if (target == &GetCreature()) {
                result = OfferPlayerAGame();
                continue;
            }
        }
        result = ChooseAction();
    } while (result);
    Terminate();
}
