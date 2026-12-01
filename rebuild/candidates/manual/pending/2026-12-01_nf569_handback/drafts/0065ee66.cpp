// CVillageTaskPatrol::CVillageTaskPatrol(const CThingTrackNode& patrolStart) -- village task base, patrol start pointer from the argument, empty creature pointer, task unlocked
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EE66, length 54 bytes. Pragma: optimize("s") (pass-through `push dword ptr [esp+0Ch]`).
// Leaf: ??0CVillageTaskPatrol@@QAE@ABVCThingTrackNode@@@Z
// NF569 probe: engine/CVillageTaskPatrol.h retail branch (CVillageTaskBase base, CIntelligentPointer<const CThingTrackNode> /
//   <const CThing> members) with CVillageTaskBase's inline ctor (overlay opt-in, header lane) and the out-of-line converting ctor
//   ??0?$CIntelligentPointer@$$CBVCThingTrackNode@@@@QAE@PBVCThingTrackNode@@@Z (0x0065E0F8, Ego_r + FableWin) in place of the
//   CVillageTask / CIntelligentPointerTrackNode stand-ins; the base call is ??0CBaseObject@@IAE@XZ (0x0099A380).
#pragma optimize("s", on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CVILLAGETASKBASE_INLINE_CTOR
#define FABLE_RETAIL_CVILLAGETASKPATROL
#include "engine/CVillageTaskPatrol.h"

CVillageTaskPatrol::CVillageTaskPatrol(const CThingTrackNode& patrolStart)
    : PatrolStart(&patrolStart), TaskLocked(false)
{
}
