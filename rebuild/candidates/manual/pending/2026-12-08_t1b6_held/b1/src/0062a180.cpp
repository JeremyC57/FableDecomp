// CWorld::EAControlledCreaturePlayerInteraction(const CGameEvent* event) -- the player-interaction event: ignored in view-hero mode, for a dead
//   or busy controlled creature (performing an action or mid ranged-fire cycle), or when the targeted thing is not talkable and in range. A
//   live tavern game master with a game, for a hero not in melee and not a crime enemy of the master's village, starts the tavern-game
//   interaction if the hero has money (else the "no money" subtitle); otherwise a live target gives the hero its tutorials (demon door, or
//   interacting / flirting / charity shop / expression), and the event's byte picks greet, insult, threaten, bribe or flirt (0..4)
// Leaf: ?EAControlledCreaturePlayerInteraction@CWorld@@QAEXPBVCGameEvent@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062A180, 1492 bytes, `ret 4`, /GS cookie (0x0139C8A8 into the top of the 0x3B4 frame), jump table
//   0x0062A740 (5 cases). No EH frame (the CWorld EA TU).
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreaturePlayerInteraction@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS; tier 1b,
//   bound by landed callers).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::HasMode 0x00634160 / GetPControlledCreature 0x00487DC0, the inline IsDead (+0x91 bit 0),
//   CGameEvent::GetDataPackage 0x009F17A0, CGameEventDataPackage::GetData 0x009F18F0 (inline GetUBYTE), CVectorMap::LowerBound const 0x004365B0
//   (PeekTC: TCI_HERO_RANGED_ATTACKS, TCI_WIFE, TCI_INVENTORY) / non-const 0x0040F020 (GetTC: TCI_TARGETING, TCI_TAVERN_GAME_MASTER,
//   TCI_VILLAGE_MEMBER, TCI_HERO_STATS, TCI_HERO), CTCHeroRangedAttacks::IsInProcessOfFiringRangedWeapon (inline +0x14; the pointer is read
//   unset when the component is absent, as retail), CThingCreatureBase::IsPerformingAnyAction 0x006622A0 / IsInMelee 0x00661E80 /
//   SetCurrentAction 0x006644F0, CTCTargetingBase::IsTargetedThingOfType 0x007F5A70 (TARGETING_TALKABLE) and slots 38 IsTargetedThingInRange(2)
//   / 33 GetPTargetedThing, IS_THING_ALIVE<CThing*> 0x0040DCE0, CTCTavernGameMaster::GetGame (inline +0xC), CTCVillageMember::GetPVillage
//   0x007EE540, CTCVillage::IsHeroEnemyBecauseOfCrime (inline +0x7C), CTCHeroStats::GetMoney (inline +0x3C), CCharString(const char*, long)
//   0x0099EBF0 / ~CCharString 0x0099EAE0, CSubtitleRenderer::SetText (4-caption char overload) 0x00492FB4 on the CPlayerGui singleton's renderer
//   (+0x18) with CMainGameComponent::PeekCutSceneMainFont (inline, +0x1614C), CThing::GetDefName 0x004C7CC0, CDefString::operator== 0x005B3440,
//   CTCHero::GiveTutorialForCategory 0x006C9FA0, CTCWife::IsAttractedToHero 0x006CFE80, CUserProfileManager::Get 0x0040D2A0 /
//   IsTutorialCategoryGiven 0x00407330, CTCInventory::IsContextSensitiveOpinionExpressionAvailable 0x00581D8E (const in both PDBs; NAME_FIXES),
//   and the six actions: ctors 0x0062DAD0 Greet / 0x0062DBC0 Insult / 0x0062DCA0 Threaten / 0x0062DD80 Bribe / 0x0062DE60 Flirt /
//   0x0062DF40 TavernGameMaster (Ego_r + FableWin ??0CCreatureAction_<Name>@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z) and their
//   compiler-generated destructors, out of line at 0x00628F10 / F30 / F50 / F70 / F90 / FB0 (FableWin ??1CCreatureAction_<Name>@@UAE@XZ;
//   run p62a180).
// Headers: engine/CCreatureAction_<Name>.h _VIRTUAL_MODEL + _CTOR (run p62a180). The siblings' form: EAControlledCreatureUnsheatheMeleeWeapon
//   0x0062B8E0 (the view-player reference), EAControlledCreatureTalk 0x0062A920 (the null-initialised GetTC targeting).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_TYPED_READERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CTCTAVERNGAMEMASTER_GETGAME
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGEMEMBER
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_GETMONEY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_TUTORIAL_GIVE_PASS29
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR4
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_CTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_CTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_CTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONBRIBE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONBRIBE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONFLIRT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONFLIRT_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TAVERNGAMEMASTERINTERACTION_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TAVERNGAMEMASTERINTERACTION_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/ETutorialCategory.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CDefString.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CGameEventDataPackage.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/ETargetingType.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CTCTavernGameMaster.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHero.h"
#include "engine/CTCWife.h"
#include "engine/CTCInventory.h"
#include "fable_user_profile.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayerInteractionGreet.h"
#include "engine/CCreatureAction_PlayerInteractionInsult.h"
#include "engine/CCreatureAction_PlayerInteractionThreaten.h"
#include "engine/CCreatureAction_PlayerInteractionBribe.h"
#include "engine/CCreatureAction_PlayerInteractionFlirt.h"
#include "engine/CCreatureAction_TavernGameMasterInteraction.h"

void CWorld::EAControlledCreaturePlayerInteraction(const CGameEvent* event)
{
    CPlayer& view_player = *GetPlayer(event->GetPlayerNumber());
    if (view_player.HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    CThingPlayerCreature* creature = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (!creature || creature->IsDead())
        return;
    CGameEventDataPackage package;
    event->GetDataPackage(&package);
    const CTCHeroRangedAttacks* ranged_attacks;
    creature->PeekTC(TCI_HERO_RANGED_ATTACKS, &ranged_attacks);
    bool firing = false;
    if (ranged_attacks->IsInProcessOfFiringRangedWeapon())
        firing = true;
    if (creature->IsDead() || creature->IsPerformingAnyAction() || firing)
        return;
    unsigned char interaction = package.GetUBYTE();
    CTCTargetingBase* targeting = 0;
    creature->GetTC(TCI_TARGETING, &targeting);
    if (!targeting->IsTargetedThingOfType(TARGETING_TALKABLE) || !targeting->IsTargetedThingInRange(2))
        return;
    CThing* target = targeting->GetPTargetedThing();
    CTCTavernGameMaster* game_master;
    CTCVillageMember* village_member;
    if (IS_THING_ALIVE(target) && target->GetTC(TCI_TAVERN_GAME_MASTER, &game_master) && game_master->GetGame() &&
        !creature->IsInMelee() && target->GetTC(TCI_VILLAGE_MEMBER, &village_member) &&
        !village_member->GetPVillage()->IsHeroEnemyBecauseOfCrime()) {
        CTCHeroStats* hero_stats;
        if (creature->GetTC(TCI_HERO_STATS, &hero_stats) && hero_stats) {
            if (hero_stats->GetMoney() > 0)
                creature->SetCurrentAction(CCreatureAction_TavernGameMasterInteraction(*creature, target));
            else
                CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(),
                    "TEXT_GUI_TAVERNGAMES_GENERIC_NO_MONEY", "", "", "", 0x20a, 0.0f, false, true);
        }
        return;
    }
    if (IS_THING_ALIVE(target)) {
        CTCHero* hero = 0;
        creature->GetTC(TCI_HERO, &hero);
        if (target->GetDefName() == "CREATURE_DEMON_DOOR_FACE_01" || target->GetDefName() == "CREATURE_NW_DEMON_DOOR_FACE_01") {
            if (hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_DEMON_DOOR, false);
        } else {
            if (hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_INTERACTING, false);
            const CTCWife* wife;
            if (target->PeekTC(TCI_WIFE, &wife) && wife->IsAttractedToHero() && hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_FLIRTING, false);
            if (target->GetDefName() == "CREATURE_SS_CHARITY_WORKER" && hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_CHARITY_SHOP, false);
            const CTCInventory* inventory;
            if (!CUserProfileManager::Get().IsTutorialCategoryGiven(TUTORIAL_CATEGORY_EXPRESSION) &&
                creature->PeekTC(TCI_INVENTORY, &inventory) && inventory->IsContextSensitiveOpinionExpressionAvailable() && hero)
                hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_EXPRESSION, false);
        }
    }
    switch (interaction) {
    case 0: creature->SetCurrentAction(CCreatureAction_PlayerInteractionGreet(*creature, target)); break;
    case 1: creature->SetCurrentAction(CCreatureAction_PlayerInteractionInsult(*creature, target)); break;
    case 2: creature->SetCurrentAction(CCreatureAction_PlayerInteractionThreaten(*creature, target)); break;
    case 3: creature->SetCurrentAction(CCreatureAction_PlayerInteractionBribe(*creature, target)); break;
    case 4: creature->SetCurrentAction(CCreatureAction_PlayerInteractionFlirt(*creature, target)); break;
    }
}
