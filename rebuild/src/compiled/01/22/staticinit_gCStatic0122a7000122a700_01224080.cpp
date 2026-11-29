// CMovieSubtitles::`dynamic initializer for 'PFont'' -- the static's dynamic initializer: the inline default constructor's zero stores fold away (the static is
//   zero-initialised), so it only registers the atexit destructor 0x0122A700 with _atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) @ 0x01224080, 12 bytes (push of the atexit destructor, call _atexit 0x004012BC, pop, ret).
// Option S owner (NF503, R502-7 (b)): VC7.1 emits a static's dynamic initializer (_$E1) and its atexit destructor (_$E2) only in
//   the TU that defines it, so this one definition produces both: 0x0122A700 (CMovieSubtitles::`dynamic atexit destructor for 'PFont'') is graded as the thin row
//   01/22/global_Release013ca7f8_0122a700.cpp (it includes this file), and the datum is defined once.
// Identity: the retail atexit destructor names the static at 0x013CA7F8; its spelling there is ?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A (tracker PDB spelling at
//   that address; name sets: Ego_d carved). Ego_r.pdb: `dynamic initializer for` / `dynamic atexit destructor for`
//   'CMovieSubtitles::PFont' in lib_xmv_player.obj.
//   Was the stand-in CStatic_0122a700 / g_CStatic_0122a700_0122a700 (a descriptive static whose destructor was left undefined).
#define FABLE_RETAIL_CMOVIESUBTITLES_GETCHARWIDTHW
#include "engine/CCountedPointer.h"
#include "engine/CMovieSubtitles.h"

CCountedPointer<CFontBank> CMovieSubtitles::PFont;   // 0x013CA7F8
