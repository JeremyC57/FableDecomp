// dynamic atexit destructor of LINE_STRING_NAME -- destroys the static LINE_STRING_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E5
// Retail: Fable.exe @ 0x01229A90, 10 bytes: b9 90 ad 3b 01 e9 46 50 77 ff (the function the initializer 0x0121EE50 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'LINE_STRING_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?LINE_STRING_NAME@?A0xc8ef2a97@@3VCCharString@@A (0x013BAD90), defined by the file of 0x00761C00, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x00761C00,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x0121EE50 does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/76/NShapeCShape_OnSerialise_00761c00.cpp"
