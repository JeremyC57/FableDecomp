// CProgressDisplay::`dynamic initializer for 'PFont'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x01228BB0 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x0121A3A0, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF503, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x01228BB0 (CProgressDisplay::`dynamic atexit destructor for 'PFont'') is graded as the thin row
//   01/22/global_Release013b8998_01228bb0.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013B8998; its spelling there is ?PFont@CProgressDisplay@@0V?$CCountedPointer@VCFontBank@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CProgressDisplay::PFont' in progress_debug_display.obj.
//   Was the stand-in CStatic_01228bb0 / g_CStatic_01228bb0_01228bb0 (a descriptive static whose destructor was left undefined).
#include "engine/CCountedPointer.h"
#include "engine/CProgressDisplay.h"

CCountedPointer<CFontBank> CProgressDisplay::PFont;   // 0x013B8998
