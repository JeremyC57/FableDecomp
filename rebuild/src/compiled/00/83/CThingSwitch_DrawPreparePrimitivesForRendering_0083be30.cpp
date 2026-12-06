// CThingSwitch::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- a switch prepares no primitives: returns false
// Leaf: ?DrawPreparePrimitivesForRendering@CThingSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083BE30, 5 bytes: xor al,al ; ret 4. ??_7CThingSwitch 0x012453FC slot 36.
// Respell (agent BEH26, 2026-12-06, the 0x00529B00 unit): was the made-up non-virtual ?DrawPreparePrimitivesForRendering@CThingSwitch@@QAE_NH@Z
//   over a local class; Ego_r.pdb (0x0082D310) + FableWin.pdb ?DrawPreparePrimitivesForRendering@CThingSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z,
//   the public virtual override of CThing's slot 36, declared by engine/CThingSwitch.h FABLE_RETAIL_CTHINGSWITCH_OVERRIDES.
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

bool CThingSwitch::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)
{
    return false;
}
