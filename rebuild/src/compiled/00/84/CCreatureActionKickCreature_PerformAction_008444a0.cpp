// CCreatureAction_KickCreature::PerformAction() -- if the target creature is alive and within reach (both radii + 1.5m), notify it and, when it accepts, fetch the kicker's fire position/orientation
// Leaf: ?PerformAction@CCreatureAction_KickCreature@@UAEXXZ
// Retry 10b (getsw sweep, FIXES B-15): the placement is read through an inline getter `GetPlacement()`; the plain member read gives the parked register/scheduling difference.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008444A0, 242 bytes (256 with padding), virtual PerformAction.
//   0x006A4D00, C3DVector::GetLength 0x00A14480 (manifest "GetScaled" is propagated: the body is sqrt(x*x+y*y+z*z)),
// Layout: the landed sibling CCreatureAction_KillCreature::PerformAction 0x008445A0 (same TU): retail CCreatureActionBase is
//   0xa8 bytes, PTargetCreature +0xa8; CThing +0x60 the placement block (GetPosition is its +0xc), whose +0x34 is the radius.
// Shape: the target is a named local fetched first, so its position is the left operand of an inline C3DVector `-`
//   (the creature's position is fetched first, the components computed z,y,x and stored x,y,z); the two radii are named
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PTarget +0xA8, PCreature +0x08), CThingPhysical::PeekPos 0x006A4D00,
//   C3DVector::GetMagnitudeAndNormalise 0x00A14480, CThingCreatureBase::GetDamageEffect 0x00661EE0 (result unused),
//   CThingGameObject::IsVulnerableToMelee 0x00838A30, NThingShot::GetCreatureFirePosAndOrientation 0x007BF000. Float 1.5f at 0x0125AADC.
// LF1 (link-first, 2026-12-19): on the shared headers (engine/CCreatureAction_KickCreature.h: PTarget is CIntelligentPointer<CThingCreatureBase>);
//   0x00661EE0 / 0x00838A30 are Ego_r.pdb + FableWin.pdb ?GetDamageEffect@CThingCreatureBase@@QBEKXZ / ?IsVulnerableToMelee@CThingGameObject@@QBE_NXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ISVULNERABLETOMELEE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEEFFECT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_GETMAGNITUDEANDNORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_KickCreature.h"

void CCreatureAction_KickCreature::PerformAction()
{
    if (IS_THING_ALIVE(PTarget)) {
        CThingCreatureBase* target = PTarget.Get();
        C3DVector delta = target->PeekPos() - PCreature.Get()->PeekPos();
        float creatureRadius = PCreature.Get()->GetPhysicsTC()->Radius;
        float targetRadius = PTarget.Get()->GetPhysicsTC()->Radius;
        if (delta.GetMagnitudeAndNormalise() < creatureRadius + targetRadius + 1.5f) {
            PTarget.Get()->GetDamageEffect();
            if (PTarget.Get()->IsVulnerableToMelee()) {
                C3DVector position;
                CRightHandedSet orientation;
                NThingShot::GetCreatureFirePosAndOrientation(*PCreature.Get(), position, orientation);
            }
        }
    }
}
