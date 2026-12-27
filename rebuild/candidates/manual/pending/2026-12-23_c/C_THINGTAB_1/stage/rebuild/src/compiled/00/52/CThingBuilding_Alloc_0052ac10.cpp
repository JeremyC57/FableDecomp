// CThingBuilding::Alloc() -- the class-registry factory for CThingBuilding: allocate and construct a building (thing type 3): the physical/game-object base chain, ForceOpenCount 0 and OverrideAutomaticLocking cleared; null when the thing manager refuses the allocation
// Leaf: ?Alloc@CThingBuilding@@SIPAVCClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AC10, 86 bytes, `ret` (Ego_r.pdb `?Alloc@CThingBuilding@@SIPAVCClass@@XZ`: static __fastcall,
//   no arguments, returns CClass*).
// Callees: CThing::operator new(unsigned int, bool) 0x004C7380 (landed; size 0xd8, flag false), CThingPhysical::
//   CThingPhysical(long type) 0x005296B0 (type 3), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CThingBuilding 0x0124509C (rtti-vtables.tsv).
// Callers: a call at 0x0082D92B (the CThingBuilding TU) and the class-registry table entry referenced at 0x00522C8C
//   (CThingManager TU).
// Layout: Ego_r.pdb CThingBuilding (0xf0) has ForceOpenCount +0xe8 and the OverrideAutomaticLocking bit +0xec; retail
//   is 0x18 bytes narrower (CThingGameObject 0xd0, see the landed CThingDeadCreature ctor 0x00835C20): +0xd0 / +0xd4,
//   0xd8 bytes (`mov ecx,0D8h`). engine/CThingBuilding.h and engine/CThingGameObject.h have the retail
//   layout; the overrides there give the class table its 71 slots.
// Shape: `new (false) T` through CThing's protected static __fastcall operator new(size, bool) (no matching placement
//   delete, so no EH cleanup frame); the CThingGameObject ctor is inline (vtable store after the base call, then the
//   intelligent pointer's base ctor and vtable); the bitfield clear in the ctor body is scheduled before the derived
//   vtable store, ForceOpenCount's init-list zero after it.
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
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_VSLOTS
#define FABLE_RETAIL_CTHINGBUILDING_OVERRIDES
#define FABLE_RETAIL_CTHINGBUILDING_CTOR
#include "fable_string.h"
#include "engine/CThingBuilding.h"

CClass* __fastcall CThingBuilding::Alloc()
{
    return new (false) CThingBuilding;
}
