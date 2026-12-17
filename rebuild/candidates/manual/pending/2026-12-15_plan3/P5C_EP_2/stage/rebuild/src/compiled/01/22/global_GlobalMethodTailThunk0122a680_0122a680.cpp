// `dynamic atexit destructor for 'GSystemManager'' -- destroys the static GSystemManager at exit (??1CSystemManager@@UAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A680, 10 bytes: b9 18 a6 3c 01 e9 76 b1 77 ff (the `_$E2` the initializer row 0x01223FF0 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_system_manager.obj proc 61 / FableWin.pdb .\Debug\lib_system_manager.obj proc 108: `dynamic atexit destructor for 'GSystemManager'' (two PDBs; the objects agree).
//   The static: ?GSystemManager@@3VCSystemManager@@A (0x013CA618), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223FF0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a680@@YIXXZ, ?Invoke_009a5800@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013ca618@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_GSystemManager_01223ff0.cpp"
