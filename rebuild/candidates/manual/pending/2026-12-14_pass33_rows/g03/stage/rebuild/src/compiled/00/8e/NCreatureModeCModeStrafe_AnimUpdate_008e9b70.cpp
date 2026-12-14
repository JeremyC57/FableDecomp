// NCreatureMode::CModeStrafe::AnimUpdate refreshes main, upper-body and ranged-weapon animation layers.
// Leaf: ?AnimUpdate@CModeStrafe@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E9B70, 1705 bytes, CModeStrafe vtable 0x01268588 slot 2 (virtual, `ret 4`), frame 0x44, no EH frame.

// Selects the shared full-layout StatGetInterfaceType used by the typed component query.
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CANIMENTRYLITE_INLINE_ACCESSORS
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GETCURRENTABILITYSTRAFEANIM
#define FABLE_RETAIL_CTCSPECIALABILITIES_ISCHARGINGUPABILITY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_MANUAL_FRAME_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
// Inline-budget: use the size-optimized animation constructor owner.
#pragma optimize("s", on)
#include "engine/CAnimInit.h"
#pragma optimize("", on)
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
namespace NCreatureMode { class CModeStrafe; }
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCCreatureModeManager.h"

extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C

#include "engine/NCreatureMode_CModeStrafe.h"
#include "engine/CAnimateThing.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCAnimatingObject.h"

#include "engine/ThingAlive.h"
namespace NCreatureMode {
inline void CModeStrafe::SetUpStrafingAnimation(const CCharString& anim_name)
{
    const CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (const CThingCreatureBase*)0);
    StrafeAnimName = anim_name;
    GetAnimDistanceAndIndexFromAnimName(creature, anim_name, AnimIndex, AnimMovementDistance);
}

void CModeStrafe::AnimUpdate(CAnimateThing& anim)
{
    const CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (const CThingCreatureBase*)0);
    CCharString anim_name = GetStrafingAnimationName(GetParentThing(), AI_MOVEMENT_NULL);
    if (anim_name != StrafeAnimName || anim.IsMainAnimFinished() || anim.GetMainAnimType() != 0x1b) {
        SetUpStrafingAnimation(anim_name);
        const CAnimationEntry& anim_entry = creature.GetAnimFromName(anim_name, 0);
        anim.SetMainAnim(CAnimInit(0x1b, 0, AnimIndex, ANIM_UPDATE_FROM_SPEED, true, anim_entry.GetAnimateThingFlags(), 0x5a),
            ForceAnimNoBlendIn ? 0 : anim_entry.GetTimeToBlendIn(GetParentThing()), ForceAnimNoBlendIn ? 0 : anim_entry.GetDelayTime());
    }
    bool add_bow_anims = false;
    CThing* pcarried = 0;
    const CTCWeapon* ptc_weapon = 0;
    const CTCCarrying* ptc_carrying;
    if (creature.PeekTC(&ptc_carrying)) {
        pcarried = ptc_carrying->GetThingInPrimarySlot();
        if (pcarried && pcarried->PeekTC(&ptc_weapon) && ptc_weapon->IsProjectileWeapon())
            add_bow_anims = true;
    }
    bool add_charging_anims = false;
    const CTCSpecialAbilities* ptc_spec_abils;
    if (creature.PeekTC(&ptc_spec_abils) && ptc_spec_abils->IsChargingUpAbility()) {
        add_charging_anims = true;
        add_bow_anims = false;
    }
    if (add_bow_anims) {
        anim.RemoveCombinationAnimsOfType(0x23);
        if (!PAnimProjectileAim.IsNull()) {
            float aiming_frame;
            if (!GetBestFrameInAimingAnim(aiming_frame))
                aiming_frame = -1.0f;
            CAnimSet* panim_set = anim.GetFirstCombinationAnimFromType(0x24);
            if (!panim_set) {
                const NAnimationEntryBodge::CAnimEntryLite& anim_entry = *PAnimProjectileAim;
                CAnimInit anim_init(0x24, 0, anim_entry.BankIndex, ANIM_UPDATE_NONE, true, anim_entry.GetAnimateThingFlags(), 0x5f);
                anim.AddCombinationAnim(anim_init, ForceAnimNoBlendIn ? 0 : anim_entry.GetTimeToBlendIn(GetParentThing()), 0, false, false);
                panim_set = anim.GetFirstCombinationAnimFromType(0x24);
                if (panim_set) {
                    float frame_to_use = aiming_frame > -DELTA_NOTIONAL_ZERO ? aiming_frame : 0.5f;
                    panim_set->SetFrame(CAnimFrameInfo(frame_to_use, frame_to_use));
                }
            }
            if (panim_set) {
                float last_frame = panim_set->GetFrame().Current;
                float cur_frame = last_frame;
                if (aiming_frame > -DELTA_NOTIONAL_ZERO)
                    cur_frame = aiming_frame;
                panim_set->SetAsUpdated(true);
                panim_set->SetFrame(CAnimFrameInfo(cur_frame, last_frame));
            }
        }
        if (!PAnimProjectileBuildUp.IsNull()) {
            CAnimSet* panim_set = anim.GetFirstCombinationAnimFromType(0x25);
            if (!panim_set || panim_set->Finished) {
                if (panim_set)
                    anim.RemoveCombinationAnim(panim_set);
                const NAnimationEntryBodge::CAnimEntryLite& anim_entry = *PAnimProjectileBuildUp;
                CAnimInit anim_init(0x25, 0, anim_entry.BankIndex, ANIM_UPDATE_FROM_SPEED, true, anim_entry.GetAnimateThingFlags(), 0x69);
                anim.AddCombinationAnim(anim_init, ForceAnimNoBlendIn ? 0 : anim_entry.GetTimeToBlendIn(GetParentThing()), 0, false, false);
                panim_set = anim.GetFirstCombinationAnimFromType(0x25);
                if (panim_set) {
                    panim_set->SetAlpha(RumbleParam);
                    panim_set->SetChangeAlphaBy(0.0f);
                }
            }
            panim_set->SetAlpha(RumbleParam);
            panim_set->SetInternalAlpha(0, RumbleParam, false);
        }
        if (!PAnimProjectilePullBack.IsNull() && IS_THING_ALIVE(pcarried) && ptc_weapon && ptc_weapon->IsAnalogueLoading()) {
            CAnimSet* panim_load = anim.GetFirstCombinationAnimFromType(0x1f);
            const CCreatureActionBase* paction = creature.PeekPCurrentAction();
            if (paction && !paction->IsFinished() && paction->GetInterruptionGroupID() == 100 && paction->GetInterruptionPriority() > 150) {
                if (panim_load)
                    anim.RemoveCombinationAnim(panim_load);
            } else if (ptc_weapon->IsProjectileWeaponLoaded()) {
                CTCAnimatingObject* ptc_anim_obj;
                if (!pcarried->GetTC(&ptc_anim_obj))
                    ptc_anim_obj = 0;
                if (!panim_load) {
                    const NAnimationEntryBodge::CAnimEntryLite& load_anim_entry = *PAnimProjectilePullBack;
                    CAnimInit load_anim_init(0x1f, 0, load_anim_entry.BankIndex, ANIM_UPDATE_NONE, false, load_anim_entry.GetAnimateThingFlags(), 0x6e);
                    anim.AddCombinationAnim(load_anim_init, 0, 0, false, false);
                    panim_load = anim.GetFirstCombinationAnimFromType(0x1f);
                    if (panim_load)
                        panim_load->SetFrame(CAnimFrameInfo(PullBackAmount, PullBackAmount));
                    if (ptc_anim_obj)
                        ptc_anim_obj->SetCurrentAnimAsManualUpdate();
                }
                const CAnimFrameInfo& frame_info = panim_load->GetFrame();
                float last_frame = frame_info.Current;
                float cur_frame = PullBackAmount;
                panim_load->SetAsUpdated(true);
                panim_load->SetFrame(CAnimFrameInfo(cur_frame, last_frame));
                if (ptc_anim_obj)
                    ptc_anim_obj->SetFractionComplete(cur_frame);
            } else if (panim_load) {
                anim.RemoveCombinationAnim(panim_load);
            }
        }
    } else {
        anim.RemoveCombinationAnimsOfType(0x24);
        anim.RemoveCombinationAnimsOfType(0x25);
        anim.RemoveCombinationAnimsOfType(0x1f);
        CAnimSet* panim_set = anim.GetFirstCombinationAnimFromType(0x23);
        if (add_charging_anims && ptc_spec_abils->GetCurrentAbilityStrafeAnim() != "") {
            CCharString spec_abil_animname = ptc_spec_abils->GetCurrentAbilityStrafeAnim();
            const CAnimationEntry& anim_entry = creature.GetAnimFromName(spec_abil_animname, 0);
            if (!panim_set || panim_set->GetAnimIndex() != anim_entry.BankIndex) {
                anim.RemoveCombinationAnimsOfType(0x23);
                CAnimInit anim_init(0x23, 0, anim_entry.BankIndex, ANIM_UPDATE_FROM_SPEED, true, anim_entry.GetAnimateThingFlags(), 0x5f);
                anim.AddCombinationAnim(anim_init, ForceAnimNoBlendIn ? 0 : anim_entry.GetTimeToBlendIn(creature), 0, false, false);
            }
        } else if (!PAnimStrafeUpperBody.IsNull()) {
            const NAnimationEntryBodge::CAnimEntryLite& anim_entry = *PAnimStrafeUpperBody;
            if (!panim_set || panim_set->GetAnimIndex() != anim_entry.BankIndex) {
                anim.RemoveCombinationAnimsOfType(0x23);
                CAnimInit anim_init(0x23, 0, anim_entry.BankIndex, ANIM_UPDATE_FROM_SPEED, true, anim_entry.GetAnimateThingFlags(), 0x5f);
                anim.AddCombinationAnim(anim_init, ForceAnimNoBlendIn ? 0 : anim_entry.GetTimeToBlendIn(creature), 0, false, false);
            }
        } else
            anim.RemoveCombinationAnimsOfType(0x23);
    }
    ForceAnimNoBlendIn = false;
}

}
