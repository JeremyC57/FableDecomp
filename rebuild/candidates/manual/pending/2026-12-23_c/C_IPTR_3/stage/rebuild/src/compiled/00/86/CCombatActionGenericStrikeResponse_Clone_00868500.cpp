// CCombatAction_GenericStrikeResponse::Clone() -- new CCombatAction_GenericStrikeResponse(*this) with the implicit copy constructor inlined
// Leaf: ?Clone@CCombatAction_GenericStrikeResponse@@EBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00868500, oracle length 47 bytes.
// Callees: operator new @ 0x00BFEA1A (0x148 bytes, null-checked), CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) @ 0x006F83C0.
// Shape: the implicit copy constructor is inlined: the base copy, this class's vtable store (0x012771FC); the class adds no data. sizeof = 0x148.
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
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_GenericStrikeResponse.h"

CCreatureActionBase* CCombatAction_GenericStrikeResponse::Clone() const
{
    return new CCombatAction_GenericStrikeResponse(*this);
}
