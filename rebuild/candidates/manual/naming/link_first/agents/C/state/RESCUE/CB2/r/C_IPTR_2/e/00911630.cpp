// CAIStateGroup_Guard::Update() -- take the creature's guard target; look at it, then walk to within 2 units
// Leaf: ?Update@CAIStateGroup_Guard@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// of it, and terminate the group once the walk succeeds.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00911630, length 218 bytes (+ int3 padding).
// Callees: the creature's guard-target getter @ 0x0082FEC0 (manifest label
// CEngineInternalPrimitiveBase::AddChildPrimitive is propagated), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor
// @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10, CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat,
// CIntelligentPointer<const CThing>, long, float) @ 0x0097D6F0, CAIStateGroupBase::AIAction_MoveToThingProximity
// @ 0x0097E380 (ten arguments), CAIStateGroupBase::Terminate @ 0x008FCF40.
// Shape: a named CIntelligentPointer local (vtable 0x0125C29C) built from the getter; both actions take the
// by-value CIntelligentPointer<const CThing> (vtable 0x01237F1C) built in the argument area through the inline
// converting copy constructor; the `bool` out flag is initialised false (its store lands among the pushes, in
// the high byte of the spare frame slot); the local's destructor runs on the single exit.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_PEEKPLOUDESTDETECTABLESOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingGameObject.h"

class CAIStateGroup_Guard : public CAIStateGroupBase {
public:
    virtual void Update();
};

void CAIStateGroup_Guard::Update()
{
    CIntelligentPointer<const CThingGameObject> target(GetCreature().PeekPLoudestDetectableSound());
    if (target.Get()) {
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, target, 0x11, 0.0027777f) == AI_ACTION_FINISHED) {
            bool arrived = false;
            if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, target, 2.0f, arrived,
                    AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == AI_ACTION_FINISHED)
                Terminate();
        }
    }
}
