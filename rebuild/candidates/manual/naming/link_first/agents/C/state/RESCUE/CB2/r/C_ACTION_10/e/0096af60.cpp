// CAIStateGroup_WhisperPotionCombat::DisappearJump() -- jump into the sky, hide at the jump-to position for half a second, then land
// Leaf: ?DisappearJump@CAIStateGroup_WhisperPotionCombat@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096AF60; SW2 sweep (advisor/0096af60/probe/n3.cpp).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table 0x012969E4 has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_CTORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_JUMP_HELPER
#define FABLE_RETAIL_CCREATUREACTION_WHISPERJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WHISPERJUMPINTOSKY_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_WhisperJumpIntoSky.h"
#include "engine/CCreatureAction_BalverineDropInFromSky.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_WhisperPotionCombat.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

FABLE_FORCEINLINE bool CAIStateGroup_WhisperPotionCombat::JumpIntoSky()
{
    EAIActionReturn ret;
    do {
        if (PTargetThing.Get() == 0 || PTargetThing.Get()->IsDead())
            return false;
        CCreatureAction_WhisperJumpIntoSky action(PBrain->GetCreature(), *PTargetThing.Get());
        ret = AIAction_PerformActionAndWait(action, false);
    } while (!IsStopping() && ret != AI_ACTION_FINISHED);
    if (IsStopping())
        return false;
    return true;
}

void CAIStateGroup_WhisperPotionCombat::DisappearJump()
{
    if (!JumpIntoSky()) {
        Terminate();
        return;
    }
    PBrain->GetCreature().GetPhysicsTC()->SetPosition(Jump_to_pos);
    PBrain->GetCreature().SetAsDrawable(false);
    PBrain->GetCreature().GetPhysicsTC()->SetInteractionFlags(0x20);
    long start = GetWorld().GetFrame();
    long now;
    do {
        AIAction_DoNothing();
        now = GetWorld().GetFrame();
    } while (!IsStopping() && (float)(now - start) < (float)CMainGameComponent::GetConstantFPS() * 0.5f);
    PBrain->GetCreature().GetPhysicsTC()->ReturnToDefaultInteractionFlags();
    PBrain->GetCreature().SetAsDrawable(true);
    AIAction_PerformActionAndWait(CCreatureAction_BalverineDropInFromSky(PBrain->GetCreature()), false);
}
