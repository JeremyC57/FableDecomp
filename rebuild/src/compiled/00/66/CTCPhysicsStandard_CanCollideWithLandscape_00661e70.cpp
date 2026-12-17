// CThingCreatureBase::IsAbortingCurrentAction() const -- returns bit 2 of the +0x15D flag byte, the AbortingCurrentAction bitfield (Ego_r order UseMovementInActions / UpdateMovementVectorThisFrame / AbortingCurrentAction / DemonDoor)
// Leaf: ?IsAbortingCurrentAction@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00661E70, 12 bytes, thiscall: `mov al,[ecx+15Dh] ; shr al,2 ; and al,1 ; ret`.
// Names (PLAN5 P5C_TCB_1; was the stand-in ?CTCPhysicsStandard_CanCollideWithLandscape@@YIEPBUCTCPhysicsStandard@@@Z): Ego_r.pdb / FableWin.pdb ?IsAbortingCurrentAction@CThingCreatureBase@@QBE_NXZ, declared in engine/CThingCreatureBase.h's
//   retail branch; the landed binders already bind this spelling at 0x00661E70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISABORTINGCURRENTACTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"

bool CThingCreatureBase::IsAbortingCurrentAction() const
{
    return AbortingCurrentAction;
}
