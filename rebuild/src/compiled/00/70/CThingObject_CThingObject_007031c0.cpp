// CThingObject::CThingObject() -- CThingPhysical(5) (0x005296B0), the inline CThingGameObject layer (its vtable, the CIntelligentPointer
//   owner at +0xC0), then CThingObject's vtable and PDef / DieOffTimer / DiesOff cleared from one `xor eax,eax`
// Leaf: ??0CThingObject@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007031C0, length 67 bytes. Own vtable ??_7CThingObject 0x01264DCC (71 slots, RTTI).
// Port (agent BEH27, 2026-12-06, the 0x007031C0 ctor unit, landing beh25_uTN ruling 2; BEH26's graded draft): was local CThing /
//   CThingGameObject / CThingObject models (the base ctor bound as ??0CThing@@QAE@J@Z); now the shared headers: the ctor declared by the
//   add-only FABLE_RETAIL_CTHINGOBJECT_CTOR (Ego_r + FableWin ??0CThingObject@@QAE@XZ, user-declared public default ctor), the CThingGameObject
//   layer inline through FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR (CThingPhysical(5) out of line, ??0CThingPhysical@@QAE@K@Z). Both PDB type records
//   mark ~CThingObject public virtual compiler-generated (R1), so no destructor is declared: the TU emits retail's 28-byte ??_GCThingObject
//   (0x00704280) and the implicit ??1CThingObject@@UAE@XZ out of line (0x007042A0); both are thin rows of this one. The emitted ??_7CThingObject
//   names every slot by its PDB spelling (slots 8 OnCreate and 64 IsCover respelt in this run; 22 / 40 in landing beh26_uOBs).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
#define FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
#define FABLE_RETAIL_CTHINGOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGOBJECT_CTOR
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#include "fable_string.h"
#include "engine/CThingObject.h"

CThingObject::CThingObject()
    : CThingGameObject(5), DieOffTimer(0), DiesOff(false)
{
}
