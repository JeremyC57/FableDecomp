// `dynamic atexit destructor for 'CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY'' -- destroys the static CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A5C0, 10 bytes: b9 30 ca 3b 01 e9 46 0f 77 ff (the `_$E2` the initializer row 0x01223E40 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_system_registry.obj proc 19 / FableWin.pdb .\Debug\lib_system_registry.obj proc 19: `dynamic atexit destructor for 'CSystemRegistry::GAME_LOCAL_MACHINE_REG_KEY'' (two PDBs; the objects agree).
//   The static: ?GAME_LOCAL_MACHINE_REG_KEY@CSystemRegistry@@2VCWideString@@B (0x013BCA30), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223E40's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a5c0@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bca30@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/global_E1_01223e40.cpp"
