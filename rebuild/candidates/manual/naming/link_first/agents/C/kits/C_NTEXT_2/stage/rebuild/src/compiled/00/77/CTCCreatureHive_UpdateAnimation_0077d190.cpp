// CTCCreatureHive::UpdateAnimation() -- moves the animation of the hive on by one frame and stops when it has ended
// Leaf: ?UpdateAnimation@CTCCreatureHive@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077D190.
// Callees: the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCAnimationComplex::GetAnimation 0x0070B460, CAnimateThing::Update 0x0070E8B0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CTCCREATUREHIVE_VSLOTS2
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCAnimationComplex.h"
namespace NCreatureMode { class CModeStrafe; }
#include "engine/CAnimateThing.h"
#include "engine/CAnimateThingUpdate.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureHive.h"

void CTCCreatureHive::UpdateAnimation()
{
    if (Animating) {
        CTCAnimationComplex* animation;
        ParentThing->GetTC(TCI_ANIMATION, &animation);
        CAnimateThing& anim = animation->GetAnimation();
        anim.Update(CAnimateThingUpdate(1.0f / CMainGameComponent::GetConstantFPS(), 0.0f));
        if (anim.IsMainAnimFinished())
            Animating = false;
    }
}
