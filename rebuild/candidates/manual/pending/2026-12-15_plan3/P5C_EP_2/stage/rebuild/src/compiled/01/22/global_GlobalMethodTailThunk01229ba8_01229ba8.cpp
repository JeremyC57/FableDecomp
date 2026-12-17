// `anonymous namespace'::`dynamic atexit destructor for 'STrapCycle'' -- destroys the static STrapCycle at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229BA8, 10 bytes: b9 00 ae 3b 01 e9 2e 4f 77 ff (the `_$E2` the initializer row 0x0121F074 registers with _atexit).
// Name: Ego_r.pdb release\tc_trap.obj proc 88 / FableWin.pdb debug\tc_trap.obj proc 253: `anonymous namespace'::`dynamic atexit destructor for 'STrapCycle'' (two PDBs; the objects agree).
//   The static: ?STrapCycle@?A0x5f7e156c@@3VCCharString@@A (0x013BAE00), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F074's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229ba8@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bae00@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/global_ESTrapCycle_0121f074.cpp"
