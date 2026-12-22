// NProgressDisplay::IsActive() -- whether a progress display is installed and active (vtable slot 6)
// Leaf: ?IsActive@NProgressDisplay@@YI_NXZ
// Identity: Ego_r.pdb / FableWin.pdb ?IsActive@NProgressDisplay@@YI_NXZ, the neighbour of StopProgress 0x009E9F20 and SetProgressDisplay 0x009E9FD0 in the same unit; slot 6 of
//   CAProgressDisplay is IsActive (0x0049B460 in CProgressDisplay). Was fn_009e9fb0 on the local pointer g_9e9fb0 (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
extern CCountedPointer<CAProgressDisplay> PProgressDisplay;               // 0x013CAA38, defined by its initializer 0x012241B0

bool __fastcall IsActive()
{
    if (PProgressDisplay.Data)
        return PProgressDisplay->IsActive();
    return false;
}
}
