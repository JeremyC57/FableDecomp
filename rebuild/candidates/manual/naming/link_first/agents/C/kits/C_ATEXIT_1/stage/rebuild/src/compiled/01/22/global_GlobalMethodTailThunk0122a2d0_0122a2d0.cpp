// dynamic atexit destructor of TEXT_TO_SAY -- destroys the static TEXT_TO_SAY at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A2D0, 10 bytes: b9 90 b6 3b 01 e9 06 48 77 ff (the function the initializer 0x01221980 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'TEXT_TO_SAY'' (Ego_r.pdb, FableWin.pdb).
//   The static: TEXT_TO_SAY (0x013BB690), defined by the file of 0x00926060, the game function that uses it.
// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x00926060,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x01221980 does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
#include "../src/compiled/00/92/CAIStateGroupWifeGiveYouGift_Update_00926060.cpp"
