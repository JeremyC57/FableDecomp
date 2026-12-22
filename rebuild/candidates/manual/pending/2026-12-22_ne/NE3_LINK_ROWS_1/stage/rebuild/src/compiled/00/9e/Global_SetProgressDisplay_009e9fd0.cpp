// NProgressDisplay::SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display) -- drop the installed progress display, then share the new one
// Leaf: ?SetProgressDisplay@NProgressDisplay@@YIXAAV?$CCountedPointer@VCAProgressDisplay@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E9FD0.
// Identity: Ego_r.pdb / FableWin.pdb name the function and ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A (0x013CAA38, 8 bytes: Data and Info).
//   Was the local pair g_FableProgressDisplayObject_013CAA38 / g_FableProgressDisplayReference_013CAA3C of fable_boot.h (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
// Shape: Reset(0) behind the test of Data (the count block is cleared before the object), then the assignment (ShareData), all expanded. ReleaseData is the retail form of
//   0x00403790 (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, as the landed rows of this class use it).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
extern CCountedPointer<CAProgressDisplay> PProgressDisplay;               // 0x013CAA38, defined by its initializer 0x012241B0

void __fastcall SetProgressDisplay(CCountedPointer<CAProgressDisplay>& display)
{
    if (PProgressDisplay.Data)
        PProgressDisplay.Reset(0);
    PProgressDisplay = display;
}
}
