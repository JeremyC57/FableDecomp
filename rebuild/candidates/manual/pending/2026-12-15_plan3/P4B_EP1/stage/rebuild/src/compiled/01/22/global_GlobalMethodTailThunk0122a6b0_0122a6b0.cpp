// `dynamic atexit destructor for 'CDefinitionManager::CompiledDefDirectory'' -- destroys the static CDefinitionManager::CompiledDefDirectory at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A6B0, 10 bytes: b9 dc a7 3c 01 e9 56 0e 77 ff (the `_$E2` the initializer row 0x01224050 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_definition_manager.obj proc 234 / FableWin.pdb .\Debug\lib_definition_manager.obj proc 867: `dynamic atexit destructor for 'CDefinitionManager::CompiledDefDirectory'' (two PDBs; the objects agree).
//   The static: ?CompiledDefDirectory@CDefinitionManager@@1VCWideString@@A (0x013CA7DC), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224050's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a6b0@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013ca7dc@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_CDefinitionManagerCompiledDefDirectory_01224050.cpp"
