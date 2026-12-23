// GetRenderPositionForThing(const CThing& thing, float interpolation) -- the thing's render position: its physics position interpolated from last frame's (exact when interpolation == 1); a creature's is raised by GetRenderZOffset
// Leaf: ?GetRenderPositionForThing@?A0x8dc0ed62@@YI?AVC3DVector@@ABVCThing@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BBF00, 180 bytes, `ret 4`: __fastcall, the hidden C3DVector result in ecx, the thing in edx, the interpolation on the stack.
// Name: Ego_r.pdb ?GetRenderPositionForThing@?A0xc76c19b4@@YI?AVC3DVector@@ABVCThing@@M@Z, a file static. The landed callers 0x004C11F0, 0x004C10E0 and
//   0x004BD2E0 call it that way. The leaf stops at the anonymous-namespace hash, which changes with the file's path.
// Callees: CTCPhysicsBase::GetRenderZOffset(float) const, slot 79; 1.0f 0x0122DED8. Both GetPosition members are expanded.
// Form: the class comes from engine/CTCPhysicsBase.h; the test for interpolation == 1 stands in this function, as 0x0049D150 (GetPosition(float)) has none.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_INTERPOLATED_POSITION
#define FABLE_RETAIL_CTCPHYSICSBASE_INTERPOLATED_POSITION_BODY
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
enum { THING_TYPE_CREATURE = 2 };
namespace {
C3DVector FABLE_FASTCALL GetRenderPositionForThing(const CThing& thing, float interpolation)
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    C3DVector pos = interpolation == 1.0f ? physics->GetPosition() : physics->GetPosition(interpolation);
    if (thing.GetType() == THING_TYPE_CREATURE)
        pos.Z += physics->GetRenderZOffset(interpolation);
    return pos;
}
}
C3DVector FABLE_FASTCALL CallGetRenderPositionForThing(const CThing& thing, float interpolation)
{
    return GetRenderPositionForThing(thing, interpolation);
}
