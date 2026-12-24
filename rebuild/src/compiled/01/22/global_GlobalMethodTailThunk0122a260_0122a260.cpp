// dynamic atexit destructor of GET_UP_FROM_FLOOR_ANIM_NAME -- destroys the static GET_UP_FROM_FLOOR_ANIM_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A260, 10 bytes: b9 70 b6 3b 01 e9 76 48 77 ff (the `_$E2` the initializer row 0x012218A0 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'GET_UP_FROM_FLOOR_ANIM_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: GET_UP_FROM_FLOOR_ANIM_NAME (0x013BB670), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x012218A0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/22/staticinit_GETUPFROMFLOORANIMNAME_012218a0.cpp"
