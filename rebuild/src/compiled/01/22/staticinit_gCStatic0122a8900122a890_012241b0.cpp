// `dynamic initializer for 'NProgressDisplay::PProgressDisplay'' -- the inline default constructor's zero stores fold away (the static is zero-initialised), so it only registers the atexit destructor
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x012241B0, 12 bytes: push 0x0122A890 ; call _atexit 0x004012BC ; pop ecx ; ret.
// Option S owner: VC7.1 emits the initializer (_$E1) and the atexit destructor (_$E2, 0x0122A890) of a variable from its one definition; 0x0122A890 is the thin row that includes this
//   file, so the variable is defined once (the form of CMovieSubtitles::PFont 0x01224080 and CProgressDisplay::PFont 0x0121A3A0).
// Identity: 0x0122A890 releases the counted pointer at 0x013CAA38, ?PProgressDisplay@NProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A (Ego_d.pdb has the spelling, Ego_r.pdb and FableWin.pdb its `dynamic initializer` and `dynamic atexit destructor`).
//   Was the stand-in g_CStatic_0122a890_0122a890 (NE3, 2026-12-22, kit NE3_LINK_ROWS_2).
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
CCountedPointer<CAProgressDisplay> PProgressDisplay;                      // 0x013CAA38
}
