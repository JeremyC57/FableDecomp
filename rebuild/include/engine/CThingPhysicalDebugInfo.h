#ifndef FABLE_ENGINE_CTHINGPHYSICALDEBUGINFO_H
#define FABLE_ENGINE_CTHINGPHYSICALDEBUGINFO_H

#ifdef FABLE_RETAIL_DISPLAY_PHYSICS_DEBUG
// FableWin PUBLIC32 and GDATA32 at 0004:510613. Both debug drawing functions read this byte.
extern bool GDisplayPhysicsDebug;
#endif

#ifdef FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#include "rebuild_abi.h"
class CThingPhysicalDebugInfo {
public:
    bool OnMesh;
    bool OnGround;
    long Type;
    bool Moving;
    bool Collidable;
    bool Interactable;
    bool Immoveable;
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CThingPhysicalDebugInfo) == 0xC);
#endif
#endif
