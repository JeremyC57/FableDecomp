// Leaf: ?PayAtBar@CAIStateGroup_GoToPub@@IAE_NXZ
// CAIStateGroup_GoToPub::PayAtBar() -- walk to the pay point and pay; terminate the group on any failure.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094AAC0, length 60 bytes.
// Callees: CAIStateGroup_GoToPub::GetPayPoint @ 0x009492A0, WalkToPoint(const C3DVector&, const CRightHandedSet&) @
// 0x0094A6D0, PayMoney @ 0x0094A840, CAIStateGroupBase::Terminate @ 0x008FCF40 (`Terminated = true`,
// manifest label "CXMVPlaybackInfo" is propagated).
//
// Shape: three guarded steps, each with its OWN `{ Terminate(); return false; }` block; VC's tail merging
// folds the three blocks into one epilogue, and the `mov ecx,esi` hoisted ahead of the second branch (so
// the WalkToPoint miss jumps past it) is the fingerprint of that form -- an `&&` chain or nested ifs with
// one Terminate make all three misses jump to the same label. The pay point is a C3DVector at +0x78 and its
// orientation set follows at +0x84. The class comes from engine/CAIStateGroup_GoToPub.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_BARPOINT_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_UPDATE_PASS24
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_GoToPub::PayAtBar()
{
    if (!GetPayPoint()) {
        Terminate();
        return false;
    }
    if (!WalkToPoint(BarPos, BarRHSet)) {
        Terminate();
        return false;
    }
    if (!PayMoney()) {
        Terminate();
        return false;
    }
    return true;
}
