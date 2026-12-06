// CThingSwitch::ModifyHealth(float, bool) -- a switch takes no damage: does nothing
// Leaf: ?ModifyHealth@CThingSwitch@@UAEXM_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529B60, 3 bytes: ret 8. ??_7CThingSwitch 0x012453FC slot 59.
// Respell (agent BEH26, 2026-12-06, the 0x00529B00 unit): was the made-up non-virtual ?ModifyHealth@CThingSwitch@@QAEXHH@Z over a local class;
//   FableWin.pdb (0x01D3F660) ?ModifyHealth@CThingSwitch@@UAEXM_N@Z (one PDB set), the public virtual override of CThingPhysical's slot 59,
//   declared by engine/CThingSwitch.h FABLE_RETAIL_CTHINGSWITCH_OVERRIDES.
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
#define FABLE_RETAIL_CTHINGSWITCH_CTOR
#define FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
#include "fable_string.h"
#include "engine/CThingSwitch.h"

void CThingSwitch::ModifyHealth(float, bool)
{
}
