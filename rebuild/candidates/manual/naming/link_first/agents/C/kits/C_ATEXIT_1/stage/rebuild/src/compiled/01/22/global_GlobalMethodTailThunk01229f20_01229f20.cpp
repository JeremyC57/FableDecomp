// dynamic atexit destructor of BOASTING_DRUM_DEF_NAME -- destroys the static BOASTING_DRUM_DEF_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229F20, 10 bytes: b9 28 af 3b 01 e9 b6 4b 77 ff (the `_$E2` the initializer row 0x0121F4D0 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'BOASTING_DRUM_DEF_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: BOASTING_DRUM_DEF_NAME (0x013BAF28), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F4D0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_BOASTINGDRUMDEFNAME_0121f4d0.cpp"
