// CVillageTaskPatrol::CVillageTaskPatrol(CThingTrackNode* patrolStart) -- village task base, patrol start pointer from the argument, empty creature pointer, task unlocked
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EE66, length 54 bytes. Pragma: optimize("s") (pass-through `push dword ptr [esp+0Ch]`).
// Leaf: ??0CVillageTaskPatrol@@QAE@ABVCThingTrackNode@@@Z
// NF543 (2026-11-30; item 2, NF542 screen: a text definer of the new self, see the compiled census): the self ??0CVillageTaskPatrol@@QAE@PAVCThingTrackNode@@@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ??0CVillageTaskPatrol@@QAE@ABVCThingTrackNode@@@Z (`const CThingTrackNode&`; its address to the unchanged PatrolStart converting ctor callee; R489-3: never null-tested); engine/CVillageTaskPatrol.h
//   declares it so. Old spelling bound by this row only (tracker rec).
// Callees: CVillageTask::CVillageTask @ 0x0099A380, CIntelligentPointer<CThingTrackNode const>::CIntelligentPointer(CThingTrackNode*)
// @ 0x0065E0F8, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10. Vtables: CVillageTaskPatrol 0x0125A900, CIntelligentPointer 0x01237F1C.
// Shape: base call, derived vtable, PatrolStart's out-of-line converting constructor, CreatureAssignedToTask's inline default
// constructor (edi = &member, vtable stored after the base call), then `TaskLocked = false`. Member names from CVillageTaskPatrol.h.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CVILLAGETASKPATROL
#define FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33   // CVillageTaskBase: the constructor and the destructor in the class
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingTrackNode.h"
#include "engine/CVillageTaskPatrol.h"

CVillageTaskPatrol::CVillageTaskPatrol(const CThingTrackNode& patrolStart)
    : PatrolStart(&patrolStart), TaskLocked(false)
{
}
#pragma optimize("", on)   // the deleting destructor of CIntelligentPointer<const CThing> is speed code (0x0048A4F0)
