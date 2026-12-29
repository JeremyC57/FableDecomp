// NCreatureMode::CModeRockTrollVulnerable::FrameUpdate() -- count the recovery frames down; once they are spent and the troll's animation list is empty or its current animation may be replaced, recover; then the base frame update
// Leaf: ?FrameUpdate@CModeRockTrollVulnerable@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E0990, 118 bytes (+ int3 padding), `ret`; vtable 0x01285774 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeRockTrollVulnerable@NCreatureMode@@UAEXXZ.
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
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode { class CModeStrafe; }
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"

class CThingCreatureBase;
namespace NCreatureMode {
// No shared header has this class. Members: Ego_r.pdb, sizeof 0x34 as in retail.
class CModeRockTrollVulnerable : public CTCCreatureModeManager::CModeBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008E0990
private:
    void Recover();                               // 0x008DE700
    long RecoveryCount;                           // +0x1c
    CAnimFilterOfGroup Filter;                    // +0x20
    CThingCreatureBase* PCreature;                // +0x2c
    bool bRecovering;                             // +0x30
};
}

void NCreatureMode::CModeRockTrollVulnerable::FrameUpdate()
{
    CTCAnimationComplex* ptc_animation;
    ParentThing.GetTC(TCI_ANIMATION, &ptc_animation);
    CAnimateThing& animation = ptc_animation->GetAnimation();
    if (RecoveryCount)
        --RecoveryCount;
    if (RecoveryCount <= 0 && animation.IsMainAnimFinished())
        Recover();
    CModeBase::FrameUpdate();
}
