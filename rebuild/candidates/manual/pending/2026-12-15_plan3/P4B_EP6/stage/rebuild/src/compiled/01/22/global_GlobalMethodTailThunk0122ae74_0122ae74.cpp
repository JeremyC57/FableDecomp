// `dynamic atexit destructor for 'GlobalConsoleCutsceneName'' -- destroys the static GlobalConsoleCutsceneName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AE74, 10 bytes: b9 1c e9 43 01 e9 62 3c 77 ff (the `_$E2` the initializer row 0x01224CA5 registers with _atexit).
// Name: Ego_r.pdb .\Release\dene_scripting_tools.obj proc 159 / FableWin.pdb Debug\dene_scripting_tools.obj proc 531: `dynamic atexit destructor for 'GlobalConsoleCutsceneName'' (two PDBs; the objects agree).
//   The static: ?GlobalConsoleCutsceneName@@3VCCharString@@A (0x0143E91C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP6; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224CA5's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122ae74@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_0143e91c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/global_EGlobalConsoleCutsceneName_01224ca5.cpp"
