// CWorld::EAControlledCreatureZTarget(const CGameEvent*) -- the z-target event: unless a yes/no question, lightning or z-targeting is
//   running, the hero information screens are open or the subtitles are busy, and the hero is alive: with toggle z-targeting, a current
//   target must be alive and z-targetable; then, if the hero is free to activate a z-target, add the z-target player mode and reset the
//   projectile weapon mode
// Leaf: ?EAControlledCreatureZTarget@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062AE50, 430 bytes, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureZTarget@CWorld@@QAEXPBVCGameEvent@@@Z (tier 1b: bound by landed callers).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::GetCurrentMode 0x00633BE0 (three times) / GetPControlledCreature 0x00487DC0 /
//   AddMode 0x006345C0, CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0, IS_THING_ALIVE<CThingPlayerCreature*> 0x0043DBD0 /
//   <CThing*> 0x0040DCE0, CGamePlayerInterface::IsToggleZTarget 0x00445B80, CVectorMap::LowerBound const 0x004365B0 (PeekTC
//   TCI_TARGETING) / non-const 0x0040F020 (GetTC TCI_TARGETED, TCI_HERO_RANGED_ATTACKS), CTCTargetingBase::GetPTargetedThing (slot 33),
//   CTCTargeted::IsZTargetable 0x007EA290, the CCreatureAction_ActivateZTarget ctor 0x00842460, CThingCreatureBase::IsFreeToPerformAction
//   0x00662210, ~CCreatureActionBase 0x00693EF0 (the temporary's implicit dtor), CTCHeroRangedAttacks::ResetProjectileWeaponMode 0x00789B30.
// Model: the landed EA siblings (0x0062A050 EAChargeUpWillSpell for the screen / subtitle tests, 0x0062D3D0 EAControlledCreatureRoll);
//   every header and opt-in used is existing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_TOGGLE_ZTARGET
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargeted.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateZTarget.h"
#include "engine/CTCHeroRangedAttacks.h"

void CWorld::EAControlledCreatureZTarget(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    if (player->GetCurrentMode() == PLAYER_MODE_YES_NO_QUESTION || player->GetCurrentMode() == PLAYER_MODE_LIGHTNING ||
        player->GetCurrentMode() == PLAYER_MODE_Z_TARGET)
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->IsOpen())
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetSubtitleRenderer().IsDisplayingText()
        || CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetSubtitleRenderer().IsInCutscene())
        return;
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    if (!IS_THING_ALIVE(hero))
        return;
    const CTCTargetingBase* targeting;
    if (player->GetPlayerInterface()->IsToggleZTarget() && hero->PeekTC(TCI_TARGETING, &targeting)) {
        CThing* target = targeting->GetPTargetedThing();
        CTCTargeted* targeted;
        if (!IS_THING_ALIVE(target) || !target->GetTC(TCI_TARGETED, &targeted) || !targeted->IsZTargetable())
            return;
    }
    if (hero->IsFreeToPerformAction(CCreatureAction_ActivateZTarget(*hero))) {
        player->AddMode(PLAYER_MODE_Z_TARGET, false);
        CTCHeroRangedAttacks* ranged;
        if (hero->GetTC(TCI_HERO_RANGED_ATTACKS, &ranged))
            ranged->ResetProjectileWeaponMode();
    }
}