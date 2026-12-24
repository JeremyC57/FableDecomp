// dynamic atexit destructor of BUY_SUBTITLE -- destroys the static BUY_SUBTITLE at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F2F, 10 bytes: b9 64 8b 3b 01 e9 a7 5b 77 ff (the `_$E2` the initializer row 0x0121A952 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'BUY_SUBTITLE'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?BUY_SUBTITLE@?A0xa663ce56@@3VCCharString@@A (0x013B8B64), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A952's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_BUYSUBTITLE_0121a952.cpp"
