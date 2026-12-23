// dynamic atexit destructor of CLOSED_STRING_NAME -- destroys the static CLOSED_STRING_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229A80, 10 bytes: b9 8c ad 3b 01 e9 56 50 77 ff (the function the initializer 0x0121EE30 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'CLOSED_STRING_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?CLOSED_STRING_NAME@?A0xf8ae7649@@3VCCharString@@A (0x013BAD8C), defined by the file of 0x00761C00, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x00761C00,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x0121EE30 does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/76/NShapeCShape_OnSerialise_00761c00.cpp"
