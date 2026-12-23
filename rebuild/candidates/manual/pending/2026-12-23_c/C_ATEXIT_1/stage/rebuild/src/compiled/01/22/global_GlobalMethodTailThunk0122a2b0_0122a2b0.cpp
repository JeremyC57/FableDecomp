// dynamic atexit destructor of SUCCESS_STRING -- destroys the static SUCCESS_STRING at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A2B0, 10 bytes: b9 84 b6 3b 01 e9 26 48 77 ff (the `_$E2` the initializer row 0x01221940 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'SUCCESS_STRING'' (Ego_r.pdb, FableWin.pdb).
//   The static: SUCCESS_STRING (0x013BB684), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221940's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/22/staticinit_SUCCESSSTRING_01221940.cpp"
