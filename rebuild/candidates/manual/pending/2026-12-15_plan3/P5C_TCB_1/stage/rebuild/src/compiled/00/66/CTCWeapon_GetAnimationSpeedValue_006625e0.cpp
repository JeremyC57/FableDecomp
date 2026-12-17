// CThingCreatureBase::GetNominalMeshHeight() const -- returns the base def's MeshHeight (CThingBaseDef +0x5C)
// Leaf: ?GetNominalMeshHeight@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006625E0, 32 bytes, thiscall: the 0x006625C0 shape with MeshHeight (+0x5C).
// Names (PLAN5 P5C_TCB_1; was the stand-in ?GetAnimationSpeedValue@@YIMPAVCTCWeapon@@@Z): Ego_r.pdb / FableWin.pdb ?GetNominalMeshHeight@CThingCreatureBase@@QBEMXZ, declared in engine/CThingCreatureBase.h's
//   retail branch; the landed binders already bind this spelling at 0x006625E0.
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
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"

float CThingCreatureBase::GetNominalMeshHeight() const
{
    return GetPBaseDef()->MeshHeight;
}
