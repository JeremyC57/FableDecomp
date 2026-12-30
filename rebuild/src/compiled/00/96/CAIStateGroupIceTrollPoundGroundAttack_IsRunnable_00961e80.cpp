// Leaf: ?IsRunnable@CAIStateGroup_IceTrollPoundGroundAttack@@MAE_NXZ
// CAIStateGroup_IceTrollPoundGroundAttack::IsRunnable() -- runnable when the troll's combat enemy is alive,
// has its +0x6c bit 3 set and is in range of the ground pound; the enemy then becomes the pound target.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00961E80, length 177 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 8 = bit 8 of +0x20), the component's
// virtual slot 29 (+0x74) GetPBestEnemyCreatureForAttack, GetPredictedTargetPosForThing(const CThing&, const CThing&) @ 0x00961AB0 (__fastcall,
// C3DVector by hidden pointer in ecx; the result is discarded), IsThingInRangeOfPound(const CThing&, const CThing&)
// @ 0x00961B90 (__fastcall), CIntelligentPointer<CThing>(CThing*) @ 0x004A96F0 (out of line),
// CBaseIntelligentPointer GetPItem/SetPItem/dtor.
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
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_IMPLICIT_CTOR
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
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_IceTrollPoundGroundAttack.h"

// Both helpers are file-local in retail (Ego_r.pdb ?GetPredictedTargetPosForThing@?A0x9e6dcc01@@YI?AVC3DVector@@ABVCThing@@0@Z,
// ?IsThingInRangeOfPound@?A0x9e6dcc01@@YI_NABVCThing@@0@Z: anonymous namespace), as rows 0x00961AB0 / 0x00961B90 define them.
namespace {
C3DVector __fastcall GetPredictedTargetPosForThing(const CThing& creature, const CThing& target);   // 0x00961AB0
bool __fastcall IsThingInRangeOfPound(const CThing& creature, const CThing& target);                // 0x00961B90
}

bool CAIStateGroup_IceTrollPoundGroundAttack::IsRunnable()
{
    CTCTargetingBase* targeting;
    if (GetCreature().GetTC(&targeting)) {
        CThing* enemy = targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(enemy) && (enemy->GetTypeFlags() & 8)) {
            GetPredictedTargetPosForThing(GetCreature(), *enemy);
            if (IsThingInRangeOfPound(GetCreature(), *enemy)) {
                PTarget = enemy;
                return true;
            }
        }
    }
    return false;
}
