// CThingSwitch::DrawGetEditDrawInfo(float, CEditEngineDrawInfo*) const -- a switch supplies no edit-draw info: returns false
// Leaf: ?DrawGetEditDrawInfo@CThingSwitch@@UBE_NMPAVCEditEngineDrawInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083BE40, 5 bytes: xor al,al ; ret 8. ??_7CThingSwitch 0x012453FC slot 25.
// Respell (agent BEH26, 2026-12-06, the 0x00529B00 unit): was the made-up non-virtual ?DrawGetEditDrawInfo@CThingSwitch@@QAE_NHH@Z over a local
//   class; Ego_r.pdb (0x0082CE50) + FableWin.pdb ?DrawGetEditDrawInfo@CThingSwitch@@UBE_NMPAVCEditEngineDrawInfo@@@Z, the public virtual const
//   override of CThing's slot 25, declared by engine/CThingSwitch.h FABLE_RETAIL_CTHINGSWITCH_OVERRIDES (the ctor row 0x00529B00's opt-in set).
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

bool CThingSwitch::DrawGetEditDrawInfo(float, CEditEngineDrawInfo*) const
{
    return false;
}
