// dynamic atexit destructor of STrapTrigger -- destroys the static STrapTrigger at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229B94, 10 bytes: b9 f8 ad 3b 01 e9 42 4f 77 ff (the `_$E2` the initializer row 0x0121F03A registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'STrapTrigger'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?STrapTrigger@?A0x786a9ec1@@3VCCharString@@A (0x013BADF8), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F03A's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_STrapTrigger_0121f03a.cpp"
