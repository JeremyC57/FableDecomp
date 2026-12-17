// CThingCreatureBase::GetStunnedHealthThreshold() const -- returns the creature def's StunHealthThreshold (CThingCreatureDef +0x78; Ego_r +0x7C)
// Leaf: ?GetStunnedHealthThreshold@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662030, 10 bytes, thiscall: `mov eax,[ecx+0E0h] ; fld dword [eax+78h] ; ret`.
// Names (PLAN5 P5C_TCB_1; was the stand-in ?GetFloatThrough_0xe0_0x78_00662030@_unattributed@@QAEMXZ): Ego_r.pdb / FableWin.pdb ?GetStunnedHealthThreshold@CThingCreatureBase@@QBEMXZ, declared in engine/CThingCreatureBase.h's
//   retail branch; the landed binders already bind this spelling at 0x00662030.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDHEALTHTHRESHOLD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"

float CThingCreatureBase::GetStunnedHealthThreshold() const
{
    return PDef->StunHealthThreshold;
}
