// CCombatAction_GenericStrikeResponse::CCombatAction_GenericStrikeResponse(CThingCreatureBase& creature, const CThing* striker, const C3DVector& strikePos, const C3DVector& strikeDir) -- construct the CCombatAction_GenericStrikeResponseBase base with the same four arguments, then install this class's vtable
// Leaf: ??0CCombatAction_GenericStrikeResponse@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00867990, 42 bytes, thiscall, returns this, `ret 10h`.
// Identity (proven): it stores vtable 0x012771FC (RTTI .?AVCCombatAction_GenericStrikeResponse@@, direct base CCombatAction_GenericStrikeResponseBase) after calling the base constructor 0x008678B0 with its four arguments; Ego_r.pdb ??0CCombatAction_GenericStrikeResponse@@QAE@AAVCThingCreatureBase@@PBVCThing@@ABVC3DVector@@2@Z; caller CThingCreatureBase::ReactToGenericStrike 0x00667450.
// Callee: CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase 0x008678B0.
// Shape (family L037): the four stack arguments re-pushed in reverse, base ctor call, `mov [esi], vtable`.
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
#include "engine/CCombatAction_GenericStrikeResponse.h"

CCombatAction_GenericStrikeResponse::CCombatAction_GenericStrikeResponse(CThingCreatureBase& creature, const CThing* striker, const C3DVector& strikePos, const C3DVector& strikeDir)
    : CCombatAction_GenericStrikeResponseBase(creature, striker, strikePos, strikeDir)
{
}