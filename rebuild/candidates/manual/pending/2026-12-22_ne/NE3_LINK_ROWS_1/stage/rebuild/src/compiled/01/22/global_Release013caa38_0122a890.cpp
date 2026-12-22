// NProgressDisplay::`dynamic atexit destructor for 'PProgressDisplay''() -- releases the installed progress display at exit
// Leaf: ?Release_013caa38@@YAXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A890; registered by the dynamic initializer 0x012241B0.
// Identity: the object at 0x013CAA38 is NProgressDisplay::PProgressDisplay (Ego_r.pdb and FableWin.pdb); was g_pointer_013caa38 of a local class (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv). The function keeps
//   its descriptive name until its initializer 0x012241B0 defines the variable; then it is that object's _$E2.
// Shape: ~CCountedPointer expanded: the release, then Data and Info cleared in that order.
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
extern CCountedPointer<CAProgressDisplay> PProgressDisplay;               // 0x013CAA38
}

void Release_013caa38()
{
    NProgressDisplay::PProgressDisplay.~CCountedPointer<CAProgressDisplay>();
}
