// dynamic atexit destructor of SIT_ON_FLOOR_ANIM_NAME -- destroys the static SIT_ON_FLOOR_ANIM_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E3
// Retail: Fable.exe @ 0x0122A3B0, 10 bytes: b9 ec b6 3b 01 e9 26 47 77 ff (the function the initializer 0x01221B20 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'SIT_ON_FLOOR_ANIM_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: SIT_ON_FLOOR_ANIM_NAME (0x013BB6EC), defined by the file of 0x009392A0, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x009392A0,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x01221B20 does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/93/CAIStateGroupSitRoundCampfire_Update_009392a0.cpp"
