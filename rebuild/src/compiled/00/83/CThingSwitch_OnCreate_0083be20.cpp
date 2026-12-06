// CThingSwitch::OnCreate() -- runs CThingGameObject::OnCreate (0x00838A40) and returns its result as a bool
// Leaf: ?OnCreate@CThingSwitch@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083BE20, length 11 bytes: call 0x00838A40 ; test al,al ; setne al ; ret.
// Agent BEH21 (2026-12-06, T3 nf305's port, the 0x00838A40 OnCreate group): onto engine/CThingSwitch.h (_ONCREATE, public virtual per Ego_r.pdb +
// FableWin.pdb; vftable slot 8) and engine/CThingGameObject.h _OVERRIDES (?OnCreate@CThingGameObject@@MAE_NXZ). Was a made-up vfunc_8 over a
// local model calling a byte-returning OnCreate.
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
#define FABLE_RETAIL_CTHINGSWITCH_ONCREATE
#include "engine/CThingSwitch.h"

bool CThingSwitch::OnCreate()
{
    return CThingGameObject::OnCreate() ? true : false;
}
