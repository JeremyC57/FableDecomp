// CThingCreatureBase::GetApproxMaxMeshHeight() const -- returns the base def's ApproxMaxMeshHeight (CThingBaseDef +0x64)
// Leaf: ?GetApproxMaxMeshHeight@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662600, 32 bytes, thiscall: the 0x006625C0 shape with ApproxMaxMeshHeight (+0x64).
// Names (PLAN5 P5C_TCB_1; was the stand-in ?GetAnimationSpeedValue@@YIMPAVCTCWeapon@@@Z): Ego_r.pdb / FableWin.pdb ?GetApproxMaxMeshHeight@CThingCreatureBase@@QBEMXZ, declared in engine/CThingCreatureBase.h's
//   retail branch; the landed binders already bind this spelling at 0x00662600.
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
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE_MESHSIZE
#define FABLE_RETAIL_CTHINGCREATUREBASE_APPROXMAXMESHHEIGHT
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"

float CThingCreatureBase::GetApproxMaxMeshHeight() const
{
    return GetPBaseDef()->ApproxMaxMeshHeight;
}
