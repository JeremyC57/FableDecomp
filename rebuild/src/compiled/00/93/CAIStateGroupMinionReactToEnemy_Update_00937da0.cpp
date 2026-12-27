// Leaf: ?Update@CAIStateGroup_MinionReactToEnemy@@UAEXXZ
// CAIStateGroup_MinionReactToEnemy::Update() -- while the enemy is alive and still a target to attack: back off (to 2.4 units beyond the creature, away from the enemy) when the enemy is within 5 units in XY, then keep looking at the enemy; terminate when the enemy dies, stops being a target, or a move or look fails
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00937DA0, length 450 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PEnemy), IsToAttackTarget(CThingAICreature*, CThingCreatureBase*)
// @ 0x00864D00 (__fastcall), CThing::PeekPos @ 0x004C73D0 (the XY distance helper), CThingCreatureBase::PeekPos
// @ 0x006A4D00, C3DVector::AccurateNormalise @ 0x00A14440, AIAction_MoveToPosProximity @ 0x0097E890, CBaseIntelligentPointer ctor
// @ 0x00A01B10 / SetPItem @ 0x00A01B90 (CIntelligentPointer<const CThing> vtable 0x01237F1C, by value),
// AIAction_LookAtThing @ 0x0097D6F0, Terminate @ 0x008FCF40.
// Data: 25.0f @ 0x0123003C, 2.4f @ 0x0129234C.
// Shape: the XY distance is an inline helper on const CThing& (position references taken second-argument first, explicit dx/dy)
// stored to a float local before the `< 25` test (the x87 temporaries are popped first); C3DVector has a user copy
// constructor, so `creature position + away` is built straight into the argument slot; the back-off is `away *= 2.4f`
// in place after the out-of-line Normalise; the look target converts through a template copy constructor.
// Layout: engine/CAIStateGroup_MinionReactToEnemy.h (Ego_r.pdb: PEnemy +0x14, CIntelligentPointer<CThingCreatureBase>).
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
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_NCREATUREAI_WASP_ATTACK_PASS23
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
#include "engine/ThingAlive.h"
#include "engine/NCreatureAI.h"
#include "engine/CAIStateGroup_MinionReactToEnemy.h"

inline float GetDistanceSquaredXY(const CThing& a, const CThing& b)
{
    const C3DVector& posB = b.GetPos();
    const C3DVector& posA = a.GetPos();
    float dx = posA.X - posB.X;
    float dy = posA.Y - posB.Y;
    return dx * dx + dy * dy;
}

void CAIStateGroup_MinionReactToEnemy::Update()
{
    for (;;) {
        if (!IS_THING_ALIVE(PEnemy))
            break;
        if (!NCreatureAI::IsToAttackTarget(&GetCreature(), PEnemy.Get()))
            break;
        float distance_squared = GetDistanceSquaredXY(GetCreature(), *PEnemy.Get());
        if (distance_squared < 25.0f) {
            C3DVector away = GetCreature().PeekPos() - PEnemy.Get()->PeekPos();
            away.AccurateNormalise();
            away *= 2.4f;
            bool arrived;
            if (AIAction_MoveToPosProximity(ACTION_REPEAT_UNTIL_FINISHED, GetCreature().PeekPos() + away, 0.5f, arrived, AI_MOVEMENT_WALKING, true, false, true, 0,
                                            true, 0.0f) != AI_ACTION_FINISHED)
                break;
        }
        if (!IS_THING_ALIVE(PEnemy))
            break;
        EAIActionReturn result = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, PEnemy, 11, 0.0027777f);
        if (result != AI_ACTION_IN_PROGRESS && result != AI_ACTION_FINISHED)
            break;
    }
    Terminate();
}
