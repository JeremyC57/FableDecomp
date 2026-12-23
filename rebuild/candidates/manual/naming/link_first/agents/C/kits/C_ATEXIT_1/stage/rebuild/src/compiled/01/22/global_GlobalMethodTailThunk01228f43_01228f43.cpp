// dynamic atexit destructor of WANTED_SUBTITLE -- destroys the static WANTED_SUBTITLE at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228F43, 10 bytes: b9 6c 8b 3b 01 e9 93 5b 77 ff (the `_$E2` the initializer row 0x0121A98C registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'WANTED_SUBTITLE'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?WANTED_SUBTITLE@?A0x3e4e0947@@3VCCharString@@A (0x013B8B6C), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A98C's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_WANTEDSUBTITLE_0121a98c.cpp"
