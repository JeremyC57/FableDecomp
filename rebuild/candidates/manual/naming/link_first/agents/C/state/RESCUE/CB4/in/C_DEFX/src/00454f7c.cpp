// CThingPhysicalSwitchDef::CThingPhysicalSwitchDef() -- CThingBaseDef part, this class's vtable, then both switch graphics default-constructed (zero bank, steps, flags)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00454F7C, length 65 bytes.
// Leaf: ??0CThingPhysicalSwitchDef
// Callees: CThingBaseDef::CThingBaseDef @ 0x006772D0. Vtable 0x0123339C = CThingPhysicalSwitchDef (rtti-vtables.tsv;
// slots 18/20 are the landed Transfer 0x00454FC3 and GetSizeofClass 0x00454FBD).
// propagated. Layout: Ego_r.pdb CThingPhysicalSwitchDef (0x98) minus 4 (the retail def base is 4 bytes smaller --
// the rule of the landed CThingCreatureDef constructor 0x00670F70, whose model this reuses): TriggerType +0x70,
// UntriggeredGraphic +0x74, TriggeredGraphic +0x82 (14-byte CEngineGraphic, pack(2)), TriggerSound +0x90.
// Shape: size-optimised def module (`#pragma optimize("s", on)`; under /O2 the float zeros fold into integer
// stores through esi, as in the /O2 CThingCreatureDef). Only the two graphics have constructors, so TriggerType and TriggerSound are left alone; each inline
// CEngineGraphic constructor runs on a `lea eax` member pointer with the zero in ecx and the float zeros as
// `fldz ; fstp`, the first fldz hoisted above the vtable store.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_COPY_DECLS
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingPhysicalSwitchDef.h"
#pragma optimize("s", on)

CThingPhysicalSwitchDef::CThingPhysicalSwitchDef()
{
}
