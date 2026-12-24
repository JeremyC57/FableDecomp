// dynamic atexit destructor of GET_UP_FROM_BENCH_ANIM_NAME -- destroys the static GET_UP_FROM_BENCH_ANIM_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A3A0, 10 bytes: b9 e8 b6 3b 01 e9 36 47 77 ff (the `_$E2` the initializer row 0x01221B00 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'GET_UP_FROM_BENCH_ANIM_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: GET_UP_FROM_BENCH_ANIM_NAME (0x013BB6E8), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221B00's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/22/staticinit_GETUPFROMBENCHANIMNAME_01221b00.cpp"
