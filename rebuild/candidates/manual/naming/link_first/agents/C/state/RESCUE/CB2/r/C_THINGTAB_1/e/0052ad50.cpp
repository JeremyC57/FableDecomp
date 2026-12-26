// CThingPhysicalSwitch::Alloc() -- the class-registry factory for CThingPhysicalSwitch: allocate and construct a physical switch (thing type 12): the physical/game-object base chain and an empty triggerable-object script name; null when the thing manager refuses the allocation
// Leaf: ?Alloc@CThingPhysicalSwitch@@SIPAVCClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AD50, 80 bytes, `ret` (Ego_r.pdb `?Alloc@CThingPhysicalSwitch@@SIPAVCClass@@XZ`: static __fastcall,
//   no arguments, returns CClass*).
// Callees: CThing::operator new(unsigned int, bool) 0x004C7380 (landed; size 0xd8, flag false), CThingPhysical::
//   CThingPhysical(long type) 0x005296B0 (type 12), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CCharString::CCharString 0x0099E4B0.
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CThingPhysicalSwitch 0x01245644 (rtti-vtables.tsv).
// Callers: a call at 0x0083DBEB (the CThingPhysicalSwitch TU) and the class-registry reference at 0x00523155
//   (CThingManager TU).
// Layout: Ego_r.pdb CThingPhysicalSwitch (0xf0) has Triggered +0xe8, TriggerableObjectScriptName +0xec; retail is 0x18
//   bytes narrower: +0xd0 / +0xd4, 0xd8 bytes, as in engine/CThingPhysicalSwitch.h, whose overrides
//   give the class table its 71 slots.
// Shape: `new (false) T` through CThing's protected static __fastcall operator new(size, bool); the CCharString member's
//   out-of-line default ctor (0x0099E4B0) runs after the derived vtable store; Triggered stays uninitialised.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_SERIALISE
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_VSLOTS
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_DRAWPREPARE
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_ONCREATE
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_WORLDUPDATE
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_CTOR
#include "fable_string.h"
#include "engine/CThingPhysicalSwitch.h"

CClass* __fastcall CThingPhysicalSwitch::Alloc()
{
    return new (false) CThingPhysicalSwitch;
}
