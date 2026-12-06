// CThingVillage::ModifyHealth(float, bool) -- villages ignore health changes: an empty override
// Leaf: ?ModifyHealth@CThingVillage@@UAEXM_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529A20, 3 bytes: `ret 8`. Vftable CThingVillage 0x012451BC slot 59 (the CThingPhysical
//   ?ModifyHealth@CThingPhysical@@UAEXM_N@Z 0x006A68F0 override).
// Agent BEH21 (2026-12-06, PRIORITY beh21, with T3 nf374's port 0x005299C0): was ?ModifyHealth@CThingVillage@@QAEXHH@Z over a local model ->
//   FableWin.pdb ?ModifyHealth@CThingVillage@@UAEXM_N@Z (one PDB set; public virtual) on engine/CThingVillage.h _OVERRIDES.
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
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
#include "engine/CThingVillage.h"

void CThingVillage::ModifyHealth(float, bool)
{
}
