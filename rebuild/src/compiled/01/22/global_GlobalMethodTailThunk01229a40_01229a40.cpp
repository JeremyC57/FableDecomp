// `anonymous namespace'::`dynamic atexit destructor for 'CLOCKWISE_90'' -- destroys the static CLOCKWISE_90 at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229A40, 10 bytes: b9 5c ad 3b 01 e9 96 50 77 ff (the `_$E2` the initializer row 0x0121ED90 registers with _atexit).
// Name: Ego_r.pdb release\tc_look.obj proc 88 / FableWin.pdb debug\tc_look.obj proc 192: `anonymous namespace'::`dynamic atexit destructor for 'CLOCKWISE_90'' (two PDBs; the objects agree).
//   The static: ?CLOCKWISE_90@?A0x0a9bc7fd@@3VCCharString@@A (0x013BAD5C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121ED90's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229a40@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bad5c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CLOCKWISE90_0121ed90.cpp"
