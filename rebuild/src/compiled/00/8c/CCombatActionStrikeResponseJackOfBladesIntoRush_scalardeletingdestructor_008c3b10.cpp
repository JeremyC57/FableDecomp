// Leaf: ?CCombatAction_StrikeResponseJackOfBladesIntoRush_scalar_deleting_destructor@@YIPAXPAVCCombatAction_StrikeResponseJackOfBladesIntoRush@@HI@Z
// Class (account C, 2026-12-25): the shared headers in place of the local copy; the call goes to the destructor of the base class (0x0066A4F0) under its own name.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_RECOVER
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_STRIKERESPONSEJACKOFBLADESINTORUSH
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatAction_StrikeResponseJackOfBladesIntoRush.h"

void operator delete(void*);

void* __fastcall CCombatAction_StrikeResponseJackOfBladesIntoRush_scalar_deleting_destructor(CCombatAction_StrikeResponseJackOfBladesIntoRush* action, int edx_unused, unsigned int flags)
{
    action->CCombatAction_GenericStrikeResponseBase::~CCombatAction_GenericStrikeResponseBase();
    if (flags & 1)
        operator delete(action);
    return action;
}