// CThingSwitch::SerialiseGameState(CPersistContext&) -- serialise the base; on success clear Triggered outside the save modes, then transfer
//   TriggerRadius and TimeToChangeEnvironmentDef (default 0), TriggerableObjectScriptName and EnvironmentDef
// Leaf: ?SerialiseGameState@CThingSwitch@@MAE_NAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083C230, 156 bytes, `ret 4`. ??_7CThingSwitch 0x012453FC slot 3.
//   Callees: CThingPhysical::SerialiseGameState 0x006A5AF0, CPersistContext::Transfer<float> 0x00410620 (name, value, default) and the
//   two-argument Transfer<CCharString> 0x00411010. Strings: "TriggerRadius" 0x012696E4, "TimeToChangeEnvironmentDef" 0x01273094,
//   "TriggerableObjectScriptName" 0x01273078, "EnvironmentDef" 0x01244D10.
// Respell (agent BEH26, 2026-12-06, the 0x00529B00 unit): was the made-up non-virtual ?SerialiseGameState@CThingSwitch@@QAE_NPAVCPersistContext@@@Z
//   over local CPersistContext / CThingPhysical / CThingSwitch models; now Ego_r.pdb (0x0082D620) + FableWin.pdb
//   ?SerialiseGameState@CThingSwitch@@MAE_NAAVCPersistContext@@@Z (protected virtual, engine/CThingSwitch.h _OVERRIDES) on the shared
//   engine/CThing.h / CThingPhysical.h / CPersistContext.h. The base call binds 0x006A5AF0's self ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z
//   (Ego_r + FableWin) qualified (T3 nf310 line 1021: this row was one of its binders); the two-argument transfers bind Ego_r + FableWin
//   ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z.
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
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "engine/CThingSwitch.h"
#include "engine/CPersistContext.h"

bool CThingSwitch::SerialiseGameState(CPersistContext& context)
{
    if (CThingPhysical::SerialiseGameState(context)) {
        if (!context.IsSaving())
            Triggered = false;
        context.Transfer<float>("TriggerRadius", TriggerRadius, 0.0f);
        context.Transfer<float>("TimeToChangeEnvironmentDef", TimeToChangeEnvironmentDef, 0.0f);
        context.Transfer("TriggerableObjectScriptName", TriggerableObjectScriptName);
        context.Transfer("EnvironmentDef", EnvironmentDef);
        return true;
    }
    return false;
}
