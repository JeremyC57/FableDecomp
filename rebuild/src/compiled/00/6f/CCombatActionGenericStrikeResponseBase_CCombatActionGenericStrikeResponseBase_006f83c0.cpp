// CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) -- copy constructor: base CCombatActionBase(other), own vtable, the hitter pointer, the hit point/direction, the dust settings
// Leaf: ??0CCombatAction_GenericStrikeResponseBase@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F83C0, 224 bytes incl. padding (`ret 4`). Own vtable 0x01264734.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0, CBaseIntelligentPointer ctor
//          @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 (the inline CIntelligentPointer copy, vtable 0x01237F1C).
// Layout (retail = Ego_r.pdb - 0x18; CCombatActionBase is 0x114 bytes in retail): PThingThatHit +0x114, PointOfHit
//          +0x11c, DirectionOfHit +0x128, MoveOnHitOverride +0x134, CreateDustEffect +0x135, FrameForDust +0x138,
//          DustTravelDirection +0x13c.
// Shape: memberwise copy in declaration order: the compiler writes this constructor (compiler-generated in the type records of Ego_r.pdb and FableWin.pdb).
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_GENERIC_STRIKE_RESPONSE_PASS29
#include "fable_string.h"
#include "engine/ECombatAnimationHandedness.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponseBase.h"

namespace {
void* DefineConstructor(const CCombatAction_GenericStrikeResponseBase& action) { return new CCombatAction_GenericStrikeResponseBase(action); }      // Fidelity: scaffolding, not retail; unused: the implicit copy constructor gets its body here
#pragma inline_depth(0)
void* ReferenceConstructor(const CCombatAction_GenericStrikeResponseBase& action) { return new CCombatAction_GenericStrikeResponseBase(action); }   // Fidelity: scaffolding, not retail; unused: a call of it, so that the compiler writes it out of line
#pragma inline_depth()
}
