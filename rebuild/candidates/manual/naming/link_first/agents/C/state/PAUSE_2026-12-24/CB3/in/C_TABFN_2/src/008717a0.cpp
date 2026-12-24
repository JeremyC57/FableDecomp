// NCreatureAction::CActionEventExplosion::Dispatch(CCreatureActionBase&) -- makes the explosion at the event's helper point and exempts the acting creature from it
// Leaf: ?Dispatch@CActionEventExplosion@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008717A0, 262 bytes, thiscall; slot 1 of the class table 0x0125C154.
// Name: Ego_r.pdb and FableWin.pdb. The row had a const argument and no namespace.
// Callees: CCreatureActionBase::GetStrikeEventHelperName (slot 23), CTCGraphicAppearance::GetHelperPoint @ 0x004C0560 and GetDummyObject @ 0x004C08C0,
// CTCDExplosion::Create @ 0x0080C460 and SetThingAsImmune @ 0x0080CBF0.
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCDExplosion.h"

void NCreatureAction::CActionEventExplosion::Dispatch(CCreatureActionBase& action)
{
    C3DVector position = GetThing().GetPos();
    NGraphicAppearance::CTCGraphicAppearance* appearance = GetThing().GetTCGraphicAppearance();
    if (UseActionHelper) {
        CCharString helper_name = action.GetStrikeEventHelperName();
        appearance->GetHelperPoint(helper_name, 0, 0, position, 1.0f);
    } else if (Dummy) {
        CRightHandedSet orientation;
        appearance->GetDummyObject(AttachmentObject, 0, 0, position, orientation, 1.0f);
    } else {
        appearance->GetHelperPoint(AttachmentObject, 0, 0, position, 1.0f);
    }
    CThing* pexplosion = CTCDExplosion::Create(ExplosionDefIndex, position);
    if (pexplosion) {
        CTCDExplosion* ptc_explosion;
        pexplosion->GetTC(&ptc_explosion);
        ptc_explosion->SetThingAsImmune(GetThing());
    }
}
