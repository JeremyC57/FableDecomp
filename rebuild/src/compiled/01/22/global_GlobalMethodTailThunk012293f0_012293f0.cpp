// `dynamic atexit destructor for 'CLevelLoader::GlobalSectionName'' -- destroys the static CLevelLoader::GlobalSectionName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012293F0, 10 bytes: b9 0c ab 3b 01 e9 e6 56 77 ff (the `_$E2` the initializer row 0x0121E160 registers with _atexit).
// Name: Ego_r.pdb release\level_loader.obj proc 24 / FableWin.pdb debug\level_loader.obj proc 88: `dynamic atexit destructor for 'CLevelLoader::GlobalSectionName'' (two PDBs; the objects agree).
//   The static: ?GlobalSectionName@CLevelLoader@@2VCCharString@@A (0x013BAB0C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP8; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E160's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012293f0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bab0c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CLevelLoaderGlobalSectionName_0121e160.cpp"
