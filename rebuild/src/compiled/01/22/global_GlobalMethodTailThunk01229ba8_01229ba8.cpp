// dynamic atexit destructor of STrapCycle -- destroys the static STrapCycle at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229BA8, 10 bytes: b9 00 ae 3b 01 e9 2e 4f 77 ff (the function the initializer 0x0121F074 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'STrapCycle'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?STrapCycle@?A0xf91fa7da@@3VCCharString@@A (0x013BAE00), defined by the file of 0x00788198, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x00788198,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x0121F074 does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/78/CTCMeleeTrap_InitialiseContinuousPlay_00788198.cpp"
