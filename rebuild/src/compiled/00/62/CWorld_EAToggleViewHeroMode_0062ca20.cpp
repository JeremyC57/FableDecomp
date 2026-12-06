// CWorld::EAToggleViewHeroMode(const CGameEvent*) -- game-event action: for a living hero that is not locked by a special ability, not
// berserk, not performing an action, with no hero-information screen, subtitle or cutscene text up and the player in none of the
// text / question / cut-scene modes: leave view-hero mode if it is on; else enter it, sheathe a carried weapon and stop blocking.
// Leaf: ?EAToggleViewHeroMode@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe @ 0x0062CA20, 397 bytes. Identity: Ego_r.pdb + FableWin.pdb ?EAToggleViewHeroMode@CWorld@@QAEXPBVCGameEvent@@@Z
//   (reloc_bindings witness: the CWorld event-action table 0x0121B9B0).
// Callees: ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z 0x0049D850, ?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ 0x00487DC0,
//   CInterfaceMap::LowerBound 0x004365B0 (const) / 0x0040F020, ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ 0x006622A0,
//   ?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ 0x00437CD0 (singleton 0x013B8790),
//   ?HasMode@CPlayer@@QBE_NW4EPlayerMode@@@Z 0x00634160, ?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z 0x00634190,
//   ?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z 0x006345C0, ?IsThingCarryingWeapon@CTCCarrying@@SI_NABVCThing@@@Z 0x006A1540,
//   ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z 0x0069FFD0,
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z 0x006644F0, ??1CCreatureAction_SheatheItemToInventory@@UAE@XZ
//   0x0048C950 (compiler-generated: R1, the IMPLICIT_DTOR opt-in), ?UnsetBlocking@CTCCombat@@QAEXXZ 0x007338A0.
// Inline in retail: IS_THING_ALIVE, CTCSpecialAbilities::GetAbilityMutexLock (+0x0C), HasTC(TCI_BERSERK) (+0x30 bit 4),
//   NHeroInformationScreens::CManager::IsOpen (+0x34), CSubtitleRenderer::IsDisplayingText / IsInCutscene (singleton +0xFD / +0xF6).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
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
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCOMBAT_FLAT_UNSETBLOCKING
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CTCBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCombat.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCBerserk.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CGameEvent.h"
#include "engine/CWorld.h"

void CWorld::EAToggleViewHeroMode(const CGameEvent* event)
{
    CPlayer* pplayer = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* phero = pplayer->GetPControlledCreature();
    if (!IS_THING_ALIVE(phero))
        return;
    {
        const CTCSpecialAbilities* ptc_special_abilities;
        if (phero->PeekTC(&ptc_special_abilities) && ptc_special_abilities->GetAbilityMutexLock())
            return;
    }
    if (phero->HasTC(TCI_BERSERK) || phero->IsPerformingAnyAction())
        return;
    if (CPlayerGui::Get().GetPHeroInfoScreensManager()->IsOpen() || CPlayerGui::Get().GetSubtitleRenderer().IsDisplayingText()
        || CPlayerGui::Get().GetSubtitleRenderer().IsInCutscene())
        return;
    if (pplayer->HasMode(PLAYER_MODE_CLICK_PAST_TEXT) || pplayer->HasMode(PLAYER_MODE_YES_NO_QUESTION) || pplayer->HasMode(PLAYER_MODE_CUT_SCENE))
        return;
    if (pplayer->HasMode(PLAYER_MODE_VIEW_HERO)) {
        pplayer->RemoveMode(PLAYER_MODE_VIEW_HERO);
        return;
    }
    pplayer->AddMode(PLAYER_MODE_VIEW_HERO, false);
    if (CTCCarrying::IsThingCarryingWeapon(*phero))
        phero->SetCurrentAction(CCreatureAction_SheatheItemToInventory(*phero, 0, 100));
    CTCCombat* ptc_combat;
    if (phero->GetTC(TCI_COMBAT, &ptc_combat))
        ptc_combat->UnsetBlocking();
}