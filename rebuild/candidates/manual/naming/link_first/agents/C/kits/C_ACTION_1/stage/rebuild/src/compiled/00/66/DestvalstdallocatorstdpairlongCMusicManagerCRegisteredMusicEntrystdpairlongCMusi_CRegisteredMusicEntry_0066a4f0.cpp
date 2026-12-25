// CCombatAction_GenericStrikeResponseBase::~CCombatAction_GenericStrikeResponseBase() -- compiler-generated: the destructor of PThingThatHit (+0x114), then the one of CCombatActionBase
// Leaf: ??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066A4F0, 22 bytes, thiscall. Seven functions call it, all deleting destructors of classes whose RTTI has CCombatAction_GenericStrikeResponseBase as direct base
//   (0x006F7EC0 0x006F7F00 0x006F80F0 0x006F8160 0x006F8180 0x00868330 0x008C3B10). Name: FableWin.pdb (thing_creature_base.obj).
// Class (account C, 2026-12-25): the shared headers in place of the local copies. The object of 0x00667450 writes this function too; it is not the parent of this row because its copy of
//   ?Release@?$CDefPointer@$$CBVCExplosionDef@@@@QAEXXZ (0x004D6AD8) has other bytes than Fable.exe. 0x0066A510 is a thin row of this file.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_RECOVER
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED
#define FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_IMPLICIT_DTOR
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatAction_GenericStrikeResponse.h"
namespace {
void ReferenceDestructor(CCombatAction_GenericStrikeResponseBase& base, CCombatAction_GenericStrikeResponse& action)   // Fidelity: scaffolding, not retail. Unused: with it the compiler writes the two implicit destructors
{
    base.CCombatAction_GenericStrikeResponseBase::~CCombatAction_GenericStrikeResponseBase();
    action.CCombatAction_GenericStrikeResponse::~CCombatAction_GenericStrikeResponse();
}
}
