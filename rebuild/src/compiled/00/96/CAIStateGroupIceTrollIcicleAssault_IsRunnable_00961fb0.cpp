// Leaf: ?IsRunnable@CAIStateGroup_IceTrollIcicleAssault@@MAE_NXZ
// CAIStateGroup_IceTrollIcicleAssault::IsRunnable() -- runnable against the targeting AI's living target when the boss is ready for a phase change, or when the target is beyond the snow troll def's ice-trail distance limit in XY; caches the target
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00961FB0, length 451 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined lookups: 8 = CTCTargetingBase, 0xAD = CTCBoss), CTCTargetingBase virtual
// slot 29 (+0x74, the current target), CTCBoss::IsReadyForPhaseChange @ 0x007AEE90, CIntelligentPointer<CThing>(CThing*) @
// 0x004A96F0 (twice), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CDefClassBase::GetSubDef<CSnowTrollDef> @ 0x008C7A70, the def class's and the def's virtual slot 1 (count release),
// CThing::GetPos @ 0x004C73D0 (twice).
// Globals: 0.0f @ 0x0122DEDC.
// Layout: all classes come from the shared headers (CSnowTrollDef::IceTrailDistanceLimit +0x5C).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCTARGETINGAI
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCBOSS_ISREADYFORPHASECHANGE
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CSnowTrollDef.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_IceTrollIcicleAssault.h"

bool CAIStateGroup_IceTrollIcicleAssault::IsRunnable()
{
    CTCTargetingBase* targeting = 0;
    if (GetCreature().GetTC(&targeting)) {
        CThing* target = targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(target)) {
            CTCBoss* boss;
            if (GetCreature().GetTC(&boss) && boss->IsReadyForPhaseChange()) {
                PTarget = target;
                return true;
            }
            CDefPointer<const CSnowTrollDef> def;
            if (GetCreature().GetPBaseDef()->GetSubDef(&def) && def->IceTrailDistanceLimit > 0.0f) {
                const C3DVector& pos = GetCreature().GetPos();
                const C3DVector& target_pos = target->GetPos();
                float dx = target_pos.X - pos.X;
                float dy = target_pos.Y - pos.Y;
                float limit = def->IceTrailDistanceLimit;
                if (dx * dx + dy * dy > limit * limit) {
                    PTarget = target;
                    return true;
                }
            }
        }
    }
    return false;
}
