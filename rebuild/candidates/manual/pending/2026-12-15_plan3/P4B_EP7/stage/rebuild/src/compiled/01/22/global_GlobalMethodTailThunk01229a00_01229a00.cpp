// `anonymous namespace'::`dynamic atexit destructor for 'SClockTurnAnim'' -- destroys the static SClockTurnAnim at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229A00, 10 bytes: b9 3c ad 3b 01 e9 d6 50 77 ff (the `_$E2` the initializer row 0x0121ED40 registers with _atexit).
// Name: Ego_r.pdb release\tc_clock.obj proc 15 / FableWin.pdb debug\tc_clock.obj proc 29: `anonymous namespace'::`dynamic atexit destructor for 'SClockTurnAnim'' (two PDBs; the objects agree).
//   The static: ?SClockTurnAnim@?A0xe64557f5@@3VCCharString@@A (0x013BAD3C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121ED40's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229a00@@YIXXZ, ??1CCharString@@QAE@XZ, ?SClockTurnAnim@?A0x631f288c@@3VCCharString@@A).
#include "../src/compiled/01/21/staticinit_SClockTurnAnim_0121ed40.cpp"
