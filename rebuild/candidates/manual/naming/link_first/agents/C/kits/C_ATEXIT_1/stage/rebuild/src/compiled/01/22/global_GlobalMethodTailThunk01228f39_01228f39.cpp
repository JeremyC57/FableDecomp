// dynamic atexit destructor of SELL_SUBTITLE -- destroys the static SELL_SUBTITLE at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F39, 10 bytes: b9 68 8b 3b 01 e9 9d 5b 77 ff (the `_$E2` the initializer row 0x0121A96F registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'SELL_SUBTITLE'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?SELL_SUBTITLE@?A0x2db9ab89@@3VCCharString@@A (0x013B8B68), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A96F's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_SELLSUBTITLE_0121a96f.cpp"
