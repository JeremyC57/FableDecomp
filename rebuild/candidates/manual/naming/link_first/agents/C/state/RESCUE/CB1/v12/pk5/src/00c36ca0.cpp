// CGridEndVisitor::Visit(CResourceWorld*) -- applies the distance range of each resource world to its cube (0x00C36210)
// Leaf: ?Visit@CGridEndVisitor@@UAEXPAUCResourceWorld@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Visit@CGridEndVisitor@@UAEXPAX@Z.
// 0x00C36CA0. Slot 0 at 012b51d8 is followed by the deleting destructor. CGridCursor::End at 00c36e50 dispatches this through Items. It forwards to 00c36210, applying the distance range at +0x44 to the cube at +0x4c.
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN
#include "libpk/CResourceRegistry.h"
#include "libpk/CGridCursorVisitors.h"

void CGridEndVisitor::Visit(CResourceWorld* item)
{
    item->ApplyFalloff();
}
