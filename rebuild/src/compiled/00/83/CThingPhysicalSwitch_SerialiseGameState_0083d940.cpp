// CThingPhysicalSwitch::SerialiseGameState(CPersistContext&) -- base serialise, clears Triggered unless the context is saving, transfers
//   TriggerableObjectScriptName
// Leaf: ?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083D940, 71 bytes. CThingPhysicalSwitch vtable 0x01245644 slot 3.
// Respell + port (agent BEH27, 2026-12-06, scope 3: T3 nf310 line 1021's last binder): was a local model under the made-up non-virtual self
//   ?SerialiseGameState@CThingPhysicalSwitch@@QAE_NPAVCPersistContext@@@Z calling 0x006A5AF0 as the made-up ?SerialiseGameState@CThingPhysical@@QAE_NPAV...;
//   now Ego_r + FableWin ?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z (public virtual, add-only
//   FABLE_RETAIL_CTHINGPHYSICALSWITCH_SERIALISE) on the shared headers, as the landed 0x0083C230 CThingSwitch::SerialiseGameState: the base call
//   binds 0x006A5AF0's self ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z, `!context.IsSaving()` (Mode +0x18 neither 1 nor 3),
//   and ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z 0x00411010 (Ego_r + FableWin; the binding 0x0083C230 / 0x00837CE0 use).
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
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_SERIALISE
#include "fable_string.h"
#include "engine/CThingPhysicalSwitch.h"
#include "engine/CPersistContext.h"

bool CThingPhysicalSwitch::SerialiseGameState(CPersistContext& context)
{
    if (CThingPhysical::SerialiseGameState(context)) {
        if (!context.IsSaving())
            Triggered = false;
        context.Transfer("TriggerableObjectScriptName", TriggerableObjectScriptName);
        return true;
    }
    return false;
}
