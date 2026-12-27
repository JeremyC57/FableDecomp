// CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(CThingCreatureBase&, const CThing*, const C3DVector&, const C3DVector&) -- constructor
// Leaf: ??0CCombatAction_GenericStrikeResponseBase@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008678B0, 160 bytes. The manifest labels this body
// CCombatAction_GenericResponseToExplosion, but the vtable it stores (0x01264734) is
// CCombatAction_GenericStrikeResponseBase's (rtti-vtables.tsv), and the members match that class's PDB layout.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
//          CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: base constructor with action code 250 and a zeroed CSoundPair temporary (register-zeroed, inline
// constructor); this class's vtable; PThingThatHit (CIntelligentPointer<const CThing>, vtable 0x01237F1C)
// built inline with SetPItem(thing); PointOfHit / DirectionOfHit copied word by word from the references;
// MoveOnHitOverride and CreateDustEffect both set from one `mov al,1`. FrameForDust / DustTravelDirection
// are left alone. Retail offsets = PDB offsets - 0x18 (retail CCombatActionBase is 0x114 bytes).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has Fable.exe's whole list of functions.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(CThingCreatureBase& creature, const CThing* thingThatHit, const C3DVector& pointOfHit, const C3DVector& directionOfHit)
    : CCombatActionBase(creature, 250, CSoundPair())
    , PThingThatHit(thingThatHit)
    , PointOfHit(pointOfHit)
    , DirectionOfHit(directionOfHit)
    , MoveOnHitOverride(true)
    , CreateDustEffect(true)
{
}
