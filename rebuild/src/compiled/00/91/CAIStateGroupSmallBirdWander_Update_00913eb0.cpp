// CAIStateGroup_SmallBirdWander::Update() -- pick a random flight position near the bird, fly there, and finish
// Leaf: ?Update@CAIStateGroup_SmallBirdWander@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00913EB0, length 65 bytes (+ int3 padding).
// Callees: CThingPhysical::GetPos @ 0x004C73D0 (on PBrain->Creature),
// CAIStateGroup_FlyingThingBase::GetRandomFlightPos(const C3DVector&, float, C3DVector*, bool)
// @ 0x00912700, CAIStateGroup_FlyingThingBase::ExecuteFlyingPath(const C3DVector&) @ 0x009130D0,
// CAIStateGroupBase::Terminate @ 0x008FCF40 (sets Terminated at +0x10).
// Shape: a 12-byte C3DVector local is the out-parameter (frame 0xc); the arguments go right to
// left (`push 1`, the out pointer, 15.0f, then the position reference); the creature is a named
// local so retail's `mov eax,[esi+4] ; mov ecx,[eax+18h]` pair survives. The `mov ecx,esi` that
// retail hoists ABOVE the `je` (and repeats after ExecuteFlyingPath) is the early-return form
// `if (!ok) { Terminate(); return; }` with the duplicated Terminate tail merged -- the plain
// `if (ok) Execute(); Terminate();` schedules the ecx load after the argument push.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_SmallBirdWander.h"

void CAIStateGroup_SmallBirdWander::Update()
{
    C3DVector target;
    if (!GetRandomFlightPos(GetCreature().GetPos(), 15.0f, target, true)) {
        Terminate();
        return;
    }
    AIAction_RandomFlyToPos(target);
    Terminate();
}
