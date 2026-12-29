// CModeStandBase::UpdateIdleAnim(CAnimateThing& anim) -- idle animation picker while the creature stands still: retarget the
//   queued transition animations (mode 4 -> 2), choose the pose idle (ST_IDLE_MELEE for a player character whose combat
//   component uses the unarmed combat idle, else ST_IDLE_SUBTLE), then a special idle: STANDARD_WAVE_INFO for a creature
//   with information to wave about once it has idled long enough and the living hero is at least 3 units away, else ST_IDLE
//   once it has idled long enough; unless it is performing an action, reset the idle counter for a special idle, play the
//   special idle (type 0x19) over a subtle pose when it is not already looping, else (re)start the pose idle (type 6) when
//   it changed or nothing loops; remember the pose idle name
// Leaf: ?UpdateIdleAnim@CModeStandBase@@AAEXAAVCAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00862780, 798 bytes (`ret 4`). Name: Ego_r.pdb and FableWin.pdb.
// Callees: CAnimateThing::ResetTransistionAnimationModes 0x0070C0A0 / SetMainAnim 0x0070D580; CCharString() 0x0099E4B0,
//   (const char*, long) 0x0099EBF0, ~ 0x0099EAE0, operator=(const char*) 0x0099EFE0, operator=(const CCharString&) 0x0099EFB0,
//   operator!=(const char*) 0x0099E960, operator!=(const CCharString&) 0x0099E900, CBasicString<char>::operator==(const char*)
//   0x004115A0 (the inline null-block arm is the repe cmpsb); CThing's slot 77 IsPlayerCharacter (+0x134), the const
//   LowerBound 0x004365B0 (TC 0x30), CTCCombat::IsUsingUnarmedCombatIdle 0x00733100, CThingAICreature +0x1c8 getters 0x008300D0
//   (has information) / 0x008300F0 (wave with information), CModeBase::GetNoFramesBeforePlayingWaveAnims 0x0073A7D0 /
//   GetNoFramesBeforePlayingIdleAnims 0x0073A760, CPlayerManager::GetMainPlayer 0x00449970 (CMainGameComponent::Get() 0x013B86A0 +0x1c), GetPItem 0x00A01B50
//   (in the inline CPlayer::GetPPlayerCharacter, FableWin.pdb; FableWin.exe calls it at this place), CThing::GetPos 0x004C73D0 (hero and creature),
//   CThingCreatureBase::IsPerformingAnyAction 0x006622A0 / GetRandomLoadedAnimFromName 0x00662FA0, CAnimationEntry
//   GetDelayTime 0x005DC1F0 / GetTimeToBlendIn 0x005DC230 / GetAnimateThingFlags 0x005DC390, the out-of-line
//   CAnimInit(7 args) constructor 0x005B33F4 and CAnimInit::Init 0x0070C050.
// Data: "ST_IDLE_MELEE" 0x01276DE0, "ST_IDLE_SUBTLE" 0x01276DBC, "STANDARD_WAVE_INFO" 0x01276DCC, "ST_IDLE" 0x0127138C,
//   "" 0x0122D70E, 9.0f 0x0125EF98.
// Layout: all classes come from their shared headers. The tests of the main animation are the inline members that FableWin.exe calls here:
//   CAnimateThing::IsMainAnimFinished (no animation, or the Finished bit +0x51 & 2), GetMainAnimType (+0x50), IsMainAnimLooping (+0x51 & 1).
// Shape: `!(d2 < 9.0f)` is `test ah,5 ; jnp`; the distance sums dy*dy first; the reset flag is set before the name store;
//   ST_IDLE is a named CCharString assigned through operator=(const CCharString&); the special idle goes through the
//   out-of-line CAnimInit constructor as a temporary argument, the pose idle reads its flags into a local and then builds a
//   default CAnimInit and calls Init (the zero stores land after the pushes), so both share the SetMainAnim tail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_GETHASINFORMATION_DECL
#define FABLE_RETAIL_CTHINGAICREATURE_GETWAVEWITHINFORMATION_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_OUTOFLINE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ANIMUPDATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISUSINGUNARMEDCOMBATIDLE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_ISLOOPING
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32            // FableWin.pdb's inline IsMainAnimFinished: no animation, or the Finished bit
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_RESETTRANSISTIONANIMATIONMODES
#define FABLE_RETAIL_CANIMATETHING_ISMAINANIMLOOPING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/NCreatureMode.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
namespace NCreatureMode { class CModeStrafe; }                // a friend in engine/CAnimSet.h
#include "engine/CAnimationEntry.h"
#include "engine/CAnimInit.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"                     // after CPlayer.h: the inline CPlayer::GetPPlayerCharacter
#include "engine/CPlayerManager.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCombat.h"
#include "engine/CAnimateThing.h"
void CModeStandBase::UpdateIdleAnim(CAnimateThing& anim)
{
    CThingAICreature* creature = static_cast<CThingAICreature*>(&ParentThing);
    anim.ResetTransistionAnimationModes(ANIM_UPDATE_LOCKED_TO_MAIN, ANIM_UPDATE_FROM_DIST);
    bool subtle = false;
    CCharString poseName;
    const CTCCombat* combat;
    if (creature->IsPlayerCharacter() && creature->PeekTC(TCI_COMBAT, &combat)
        && combat->IsUsingUnarmedCombatIdle())
        poseName = "ST_IDLE_MELEE";
    else {
        subtle = true;
        poseName = "ST_IDLE_SUBTLE";
    }
    CCharString specialName;
    bool resetIdleCounter = false;
    if ((creature->GetTypeFlags() & 0x10)                // the type bit of CThingAICreature
        && creature->GetHasInformation() && creature->GetWaveWithInformation()
        && IdleCounter > GetNoFramesBeforePlayingWaveAnims((NCreatureMode::EMode)GetType())) {
        CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPPlayerCharacter();
        if (hero && !hero->IsDead()) {
            const C3DVector& heroPos = hero->GetPos();
            const C3DVector& pos = creature->GetPos();
            float dx = pos.X - heroPos.X;
            float dy = pos.Y - heroPos.Y;
            if (!(dy * dy + dx * dx < 9.0f)) {
                resetIdleCounter = true;
                specialName = "STANDARD_WAVE_INFO";
            }
        }
    }
    if (specialName == "" && IdleCounter > GetNoFramesBeforePlayingIdleAnims((NCreatureMode::EMode)GetType())) {
        resetIdleCounter = true;
        CCharString idle("ST_IDLE");
        specialName = idle;
    }
    if (!creature->IsPerformingAnyAction()) {
        if (resetIdleCounter)
            IdleCounter = 0;
        if (subtle && specialName != ""
            && (anim.IsMainAnimFinished() || anim.GetMainAnimType() != 0x19 || anim.IsMainAnimLooping() || ForceAddNewAnims)) {
            const CAnimationEntry* entry = creature->GetRandomLoadedAnimFromName(specialName, false);
            if (entry) {
                CThing* thing = &ParentThing;
                anim.SetMainAnim(CAnimInit(0x19, 0, entry->BankIndex, ANIM_UPDATE_FROM_SPEED, false, entry->GetAnimateThingFlags(), 100),
                                 entry->GetTimeToBlendIn(*thing), entry->GetDelayTime());
            }
        } else if (poseName != ""
                   && (poseName != PoseAnimName || anim.IsMainAnimFinished() || anim.IsMainAnimLooping() || ForceAddNewAnims)) {
            const CAnimationEntry* entry = creature->GetRandomLoadedAnimFromName(poseName, false);
            if (entry) {
                CThing* thing = &ParentThing;
                unsigned long flags = entry->GetAnimateThingFlags();
                CAnimInit init;
                init.Init(6, 0, entry->BankIndex, ANIM_UPDATE_FROM_SPEED, false, flags, 100);
                anim.SetMainAnim(init, entry->GetTimeToBlendIn(*thing), entry->GetDelayTime());
            }
        }
    }
    PoseAnimName = poseName;
}
