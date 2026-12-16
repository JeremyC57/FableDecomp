// `anonymous namespace'::`dynamic atexit destructor for 'ANTI_CLOCKWISE_180'' -- destroys the static ANTI_CLOCKWISE_180 at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229A70, 10 bytes: b9 68 ad 3b 01 e9 66 50 77 ff (the `_$E2` the initializer row 0x0121EDF0 registers with _atexit).
// Name: Ego_r.pdb release\tc_look.obj proc 91 / FableWin.pdb debug\tc_look.obj proc 195: `anonymous namespace'::`dynamic atexit destructor for 'ANTI_CLOCKWISE_180'' (two PDBs; the objects agree).
//   The static: ?ANTI_CLOCKWISE_180@?A0xe591db3d@@3VCCharString@@A (0x013BAD68), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EDF0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229a70@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bad68@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_ANTICLOCKWISE180_0121edf0.cpp"
