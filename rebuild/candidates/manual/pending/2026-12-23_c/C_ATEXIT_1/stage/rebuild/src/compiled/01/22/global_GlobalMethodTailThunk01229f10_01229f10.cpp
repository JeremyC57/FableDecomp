// dynamic atexit destructor of BOASTING_POSITION_NAME_PREFIX -- destroys the static BOASTING_POSITION_NAME_PREFIX at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229F10, 10 bytes: b9 24 af 3b 01 e9 c6 4b 77 ff (the `_$E2` the initializer row 0x0121F4B0 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'BOASTING_POSITION_NAME_PREFIX'' (Ego_r.pdb, FableWin.pdb).
//   The static: BOASTING_POSITION_NAME_PREFIX (0x013BAF24), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F4B0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_BOASTINGPOSITIONNAMEPREFIX_0121f4b0.cpp"
