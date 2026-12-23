// dynamic atexit destructor of minimapFilePathProgmr -- destroys the static minimapFilePathProgmr at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229FA0, 10 bytes: b9 3c af 3b 01 e9 66 15 77 ff (the `_$E2` the initializer row 0x0121F550 registers with _atexit).
// Name: `dynamic atexit destructor for 'minimapFilePathProgmr'' (Ego_r.pdb, FableWin.pdb).
//   The static: _minimapFilePathProgmr (0x013BAF3C), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F550's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_minimapFilePathProgmr_0121f550.cpp"
