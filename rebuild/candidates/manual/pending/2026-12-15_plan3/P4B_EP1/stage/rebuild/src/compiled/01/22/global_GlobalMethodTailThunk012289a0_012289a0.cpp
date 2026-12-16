// `dynamic atexit destructor for 'GRunLUAScript'' -- destroys the static GRunLUAScript at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012289A0, 10 bytes: b9 74 86 3b 01 e9 36 61 77 ff (the `_$E2` the initializer row 0x0121A020 registers with _atexit).
// Name: Ego_r.pdb release\command_line.obj proc 90 / FableWin.pdb debug\command_line.obj proc 67: `dynamic atexit destructor for 'GRunLUAScript'' (two PDBs; the objects agree).
//   The static: ?GRunLUAScript@@3VCCharString@@A (0x013B8674), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A020's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012289a0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8674@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GRunLUAScript_0121a020.cpp"
