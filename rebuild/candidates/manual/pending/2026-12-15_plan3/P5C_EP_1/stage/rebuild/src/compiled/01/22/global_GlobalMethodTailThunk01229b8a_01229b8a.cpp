// `anonymous namespace'::`dynamic atexit destructor for 'STrapUntriggeredAnimName'' -- destroys the static STrapUntriggeredAnimName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229B8A, 10 bytes: b9 f4 ad 3b 01 e9 4c 4f 77 ff (the `_$E2` the initializer row 0x0121F01D registers with _atexit).
// Name: Ego_r.pdb release\tc_trap.obj proc 85 / FableWin.pdb debug\tc_trap.obj proc 250: `anonymous namespace'::`dynamic atexit destructor for 'STrapUntriggeredAnimName'' (two PDBs; the objects agree).
//   The static: ?STrapUntriggeredAnimName@?A0x3efe4b7f@@3VCCharString@@A (0x013BADF4), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F01D's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229b8a@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013badf4@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_STrapUntriggeredAnimName_0121f01d.cpp"
