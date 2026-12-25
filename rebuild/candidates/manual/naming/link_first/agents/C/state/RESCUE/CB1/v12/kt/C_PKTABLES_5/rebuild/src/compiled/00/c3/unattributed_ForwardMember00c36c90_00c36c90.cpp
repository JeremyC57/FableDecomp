// CGridBeginVisitor::Visit(CResourceWorld*) -- gives each resource world the origin (0x00C361F0)
// Leaf: ?Visit@CGridBeginVisitor@@UAEXPAUCResourceWorld@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Visit@CGridBeginVisitor@@UAEXPAX@Z.
// 0x00C36C90. Slot 0 at 012b51d0 is followed by the deleting destructor. CGridCursor::Begin at 00c36e00 wraps the origin argument in this visitor. It passes the origin at +4 to 00c361f0.
#include "libpk/CGridCursorVisitors.h"
struct Ctx { void Resize(long); }; // 00C361F0 link spelling

void CGridBeginVisitor::Visit(CResourceWorld* item)
{
    reinterpret_cast<Ctx*>(item)->Resize(reinterpret_cast<long>(Origin));
}
