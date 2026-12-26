// CThingCreatureBase::ForceAnim(long, bool) -- start an animation as the main animation unless it is already the unfinished main animation
// Leaf: ?ForceAnim@CThingCreatureBase@@UAEXJ_N@Z
// Retail: Fable.exe @ 0x00663E90, 175 bytes, `ret 8`: slot 68 of the class tables 0x0125AC0C, 0x0127293C and 0x012457FC. Both PDBs.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020, CTCAnimationComplex::GetAnimation 0x0070B460, CAnimInit::Init 0x0070C050,
//   CAnimateThing::SetMainAnim 0x0070D580.
// Shape: the component pointer starts at null and is set by GetTC (FableWin.exe calls GetTC<CTCAnimationComplex>); the main animation index is read
//   before the test for an empty list; the animator is made interruptable for the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_MAINANIMINDEX_PASS26
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
namespace NCreatureMode { class CModeStrafe; }   // named as a friend under the next switch
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#pragma optimize("s", on)   // the constructor of CAnimInit 0x005B33F4 is size code
#include "engine/CAnimInit.h"
#pragma optimize("", on)
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CAnimateThingUpdate.h"
#include "engine/CTCAnimationComplex.h"

void CThingCreatureBase::ForceAnim(long anim, bool looping)
{
    CTCAnimationComplex* animation_tc = 0;
    GetTC(&animation_tc);
    CAnimateThing& animation = animation_tc->GetAnimation();
    if (animation.GetMainAnimIndex() == anim && !animation.IsMainAnimFinished())
        return;
    animation.SetInterruptable(true);
    animation.SetMainAnim(CAnimInit(1, 0, anim, (EAnimUpdateMode)1, looping, 0, 100), 1, 0);
    animation.SetInterruptable(false);
}
