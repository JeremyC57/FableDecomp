// `dynamic atexit destructor for 'CLevelLoader::LoadAllSectionName'' -- destroys the static CLevelLoader::LoadAllSectionName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012293E0, 10 bytes: b9 08 ab 3b 01 e9 f6 56 77 ff (the `_$E2` the initializer row 0x0121E140 registers with _atexit).
// Name: Ego_r.pdb release\level_loader.obj proc 23 / FableWin.pdb debug\level_loader.obj proc 87: `dynamic atexit destructor for 'CLevelLoader::LoadAllSectionName'' (two PDBs; the objects agree).
//   The static: ?LoadAllSectionName@CLevelLoader@@2VCCharString@@A (0x013BAB08), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E140's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012293e0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bab08@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CLevelLoaderLoadAllSectionName_0121e140.cpp"
