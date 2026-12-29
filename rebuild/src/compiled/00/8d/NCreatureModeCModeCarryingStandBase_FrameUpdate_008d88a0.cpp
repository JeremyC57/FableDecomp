// NCreatureMode::CModeCarryingStandBase::FrameUpdate() -- base frame update, then keep the carrying pose as a combination anim (type 0x18): drop it while the main anim is of type 1, otherwise add the derived mode's carrying animation when it is not already playing
// Leaf: ?FrameUpdate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D88A0, 181 bytes (`ret`; vtable 0x01267400 slot 3).
// Name: FableWin.pdb ?FrameUpdate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
// The home of the CAnimInit constructor, 0x005B33F4, is a size-mode copy.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CAnimInit.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode { class CModeStrafe; }
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"

#include "engine/NCreatureMode_CModeCarryingWeaponStand.h"

void NCreatureMode::CModeCarryingStandBase::FrameUpdate()
{
    CModeStandBase::FrameUpdate();
    CTCAnimationComplex* ptc_animation;
    ParentThing.GetTC(TCI_ANIMATION, &ptc_animation);
    CAnimateThing& animation = ptc_animation->GetAnimation();
    if (animation.GetMainAnimType() != 1) {
        long index = GetHoldingAnimIndex();
        if (index != -1 && animation.GetFirstCombinationAnimFromType(0x18) == 0) {
            CAnimInit init(0x18, 0, index, ANIM_UPDATE_FROM_SPEED, true, 0, 100);
            animation.AddCombinationAnim(init, 0, 0, false, false);
        }
    }
    else
        animation.RemoveCombinationAnimsOfType(0x18);
}
