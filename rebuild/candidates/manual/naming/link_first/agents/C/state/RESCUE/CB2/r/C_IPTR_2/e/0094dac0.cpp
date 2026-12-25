// Leaf: ?IsRunnable@CAIStateGroup_RockTroll@@MAE_NXZ
// CAIStateGroup_RockTroll::IsRunnable() -- runnable when the creature's current enemy is alive and within the
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// maximum throwing distance (XY, physics positions); latch the enemy and stamp the frame.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094DAC0, length 243 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface, type 8 `test ch,1` on +0x20, ternary form:
// the component straight into ecx for its virtual slot 29 +0x74 GetEnemy), the physics-position accessor
// @ 0x006A4D00 (x2), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0123E7D8),
// CAIStateGroupBase::GetWorld @ 0x008FCFC0 (result unused: the frame getter @ 0x0049D870 ignores `this`).
// Shape: the XY delta assigned member by member (x first) and its length kept on the FPU (`fld st(0) ; fmul st(1)`,
// fsqrt) against TROLL_MAX_THROWING_DISTANCE (+0x24). CAIStateGroup_TrollBase members are the PDB names
// (rebuild/include/engine/CAIStateGroup_TrollBase.h; flattened base, so modelled locally).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// Shape: the CIntelligentPointer operator= names the GetPItem() CALL result (`item = other.GetPItem(); SetPItem(item);`), which
//   keeps the member's address (this of SetPItem) after the source's GetPItem call and colours the registers as retail; the
//   inline `SetPItem(other.GetPItem())` form evaluates the inlined member's `this` first.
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
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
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
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "math.h"
#include "engine/C2DVector.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_RockTroll.h"

bool CAIStateGroup_RockTroll::IsRunnable()
{
    CTCTargetingBase* targeting;
    GetCreature().GetTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    if (enemy && !enemy->IsDead()) {
        const CThingAICreature& creature = GetCreature();
        const C3DVector& enemyPos = enemy->PeekPos();
        const C3DVector& creaturePos = creature.PeekPos();
        C2DVector delta(creaturePos.X - enemyPos.X, creaturePos.Y - enemyPos.Y);
        if ((float)sqrt(delta.X * delta.X + delta.Y * delta.Y) < TROLL_MAX_THROWING_DISTANCE) {
            PEnemy = CIntelligentPointer<CThingCreatureBase>(enemy);
            EnemyKnockDownFrame = GetWorld().GetFrame();
            return true;
        }
    }
    return false;
}
