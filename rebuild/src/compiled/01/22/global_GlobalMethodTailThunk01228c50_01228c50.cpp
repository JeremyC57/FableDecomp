// `dynamic atexit destructor for 'GResetProgressTipTitleText'' -- destroys the static GResetProgressTipTitleText at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228C50, 10 bytes: b9 dc 89 3b 01 e9 b6 28 77 ff (the `_$E2` the initializer row 0x0121A400 registers with _atexit).
// Name: Ego_r.pdb release\world.obj proc 291 / FableWin.pdb debug\world.obj proc 1215: `dynamic atexit destructor for 'GResetProgressTipTitleText'' (two PDBs; the objects agree).
//   The static: ?GResetProgressTipTitleText@@3VCWideString@@A (0x013B89DC), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A400's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228c50@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b89dc@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GResetProgressTipTitleText_0121a400.cpp"
