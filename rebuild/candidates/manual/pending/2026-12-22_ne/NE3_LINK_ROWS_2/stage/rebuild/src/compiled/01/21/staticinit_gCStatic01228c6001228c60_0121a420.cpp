// `dynamic initializer for 'GOldAutoSaveProgressDisplay'' -- the inline default constructor's zero stores fold away (the static is zero-initialised), so it only registers the atexit destructor
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x0121A420, 12 bytes: push 0x01228C60 ; call _atexit 0x004012BC ; pop ecx ; ret.
// Option S owner: VC7.1 emits the initializer (_$E1) and the atexit destructor (_$E2, 0x01228C60) of a variable from its one definition; 0x01228C60 is the thin row that includes this
//   file, so the variable is defined once (the form of CMovieSubtitles::PFont 0x01224080 and CProgressDisplay::PFont 0x0121A3A0).
// Identity: 0x01228C60 releases the counted pointer at 0x013B89E0, ?GOldAutoSaveProgressDisplay@@3V?$CCountedPointer@VCAProgressDisplay@@@@A (Ego_d.pdb has the spelling, Ego_r.pdb and FableWin.pdb its `dynamic initializer` and `dynamic atexit destructor`).
//   Was the stand-in g_CStatic_01228c60_01228c60 (NE3, 2026-12-22, kit NE3_LINK_ROWS_2).
#define FABLE_RETAIL_CAPROGRESSDISPLAY
#include "engine/CAProgressDisplay.h"
#include "engine/CCountedPointer.h"

CCountedPointer<CAProgressDisplay> GOldAutoSaveProgressDisplay;             // 0x013B89E0
