// CThingObject::GetFloorMaterial() const -- the floor material named by the object's def (PDef +0xD0, CThingObjectDef::FloorMaterial +0x88)
// Leaf: ?GetFloorMaterial@CThingObject@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00702D00, 13 bytes: mov eax,[ecx+0D0h] ; mov eax,[eax+88h] ; ret. ??_7CThingObject 0x01264DCC slot 40.
// Respell (agent BEH26, 2026-12-06, for the 0x007031C0 ctor unit, landing beh25_uTN ruling 2): was the made-up ?vfunc_40@CThingObject@@QAEJXZ over local
//   CTarget / CThingObject models; Ego_r.pdb + FableWin.pdb ?GetFloorMaterial@CThingObject@@UBEJXZ, the public virtual const override of CThing's slot 40,
//   declared by engine/CThingObject.h FABLE_RETAIL_CTHINGOBJECT_OVERRIDES, on the shared CThingObject.h _DEFINITION (PDef as
//   CDefPointer<const CThingObjectDef>) and CThingObjectDef.h _VALIDATE (FloorMaterial), as the landed GetMaterialOnHitByMelee 0x00703040.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
#define FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
#define FABLE_RETAIL_CTHINGOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#include "fable_string.h"
#include "engine/CThingObject.h"

long CThingObject::GetFloorMaterial() const
{
    return PDef->FloorMaterial;
}
