// Leaf: ?IsRunnable@CAIStateGroup_RockTroll@@MAE_NXZ
// CAIStateGroup_RockTroll::IsRunnable() -- runnable when the creature's current enemy is alive and within the
// maximum throwing distance (XY, physics positions); latch the enemy and stamp the frame.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094DAC0, length 243 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface, type 8 `test ch,1` on +0x20, ternary form:
// the component straight into ecx for its virtual slot 29 +0x74 GetPBestEnemyCreatureForAttack), the physics-position accessor
// @ 0x006A4D00 (x2), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0123E7D8),
// CAIStateGroupBase::GetWorld @ 0x008FCFC0 (result unused: the frame getter @ 0x0049D870 ignores `this`).
// Shape: the XY delta is a C2DVector and its length is kept on the FPU (`fld st(0) ; fmul st(1)`, fsqrt) against
// TROLL_MAX_THROWING_DISTANCE (+0x24).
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
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#define FABLE_RETAIL_CAISTATEGROUP_ROCKTROLL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "math.h"
#include "engine/C2DVector.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_RockTroll.h"

bool CAIStateGroup_RockTroll::IsRunnable()
{
    const CTCTargetingBase* targeting;
    GetCreature().PeekTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    if (enemy && !enemy->IsDead()) {
        const CThingAICreature& creature = GetCreature();
        const C3DVector& enemyPos = enemy->PeekPos();
        const C3DVector& creaturePos = creature.PeekPos();
        C2DVector delta(creaturePos.X - enemyPos.X, creaturePos.Y - enemyPos.Y);
        if ((float)sqrt(delta.X * delta.X + delta.Y * delta.Y) < TROLL_MAX_THROWING_DISTANCE) {
            PEnemy = enemy;
            EnemyKnockDownFrame = GetWorld().GetFrame();
            return true;
        }
    }
    return false;
}
