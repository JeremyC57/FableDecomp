// NProgressDisplay::StopProgress(bool, bool) -- when a progress display exists, forward both flags to its stop member (vtable slot 2)
// Leaf: ?StopProgress@NProgressDisplay@@YIX_N0@Z
// Identity: the PDB scope (Ego_r / FableWin ?StopProgress@NProgressDisplay@@YIX_N0@Z); slot 2 of CAProgressDisplay is StopProgress. The pointer is
//   NProgressDisplay::PProgressDisplay (both PDBs), not defined here; was a private definition `Prog* g_prog` (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
extern CCountedPointer<CAProgressDisplay> PProgressDisplay;               // 0x013CAA38, defined by its initializer 0x012241B0

void __fastcall StopProgress(bool a, bool b)
{
    if (PProgressDisplay.Data)
        PProgressDisplay->StopProgress(a, b);
}
}
