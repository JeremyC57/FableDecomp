// CGridBeginVisitor::Visit(CResourceWorld*) -- gives each resource world the origin (0x00C361F0)
// Leaf: ?Visit@CGridBeginVisitor@@UAEXPAUCResourceWorld@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Visit@CGridBeginVisitor@@UAEXPAX@Z.
// 0x00C36C90. Slot 0 at 012b51d0 is followed by the deleting destructor. CGridCursor::Begin at 00c36e00 wraps the origin argument in this visitor. It passes the origin at +4 to 00c361f0.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN
#include "libpk/CResourceRegistry.h"
#include "libpk/CGridCursorVisitors.h"

void CGridBeginVisitor::Visit(CResourceWorld* item)
{
    item->SetOrigin(Origin->Coordinates);
}
