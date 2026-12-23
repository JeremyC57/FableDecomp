// dynamic atexit destructor of TITLE_NAME -- destroys the static TITLE_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122917A, 10 bytes: b9 60 8c 3b 01 e9 5c 59 77 ff (the function the initializer 0x0121AE9C registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'TITLE_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?TITLE_NAME@?A0xab817341@@3VCCharString@@A (0x013B8C60), defined by the file of 0x005F59C7, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x005F59C7,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x0121AE9C does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/5f/CTCInventoryAbilities_ConstructPCExpressionsList_005f59c7.cpp"
