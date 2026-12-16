// `dynamic atexit destructor for 'GResetProgressTipText'' -- destroys the static GResetProgressTipText at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228C40, 10 bytes: b9 d8 89 3b 01 e9 c6 28 77 ff (the `_$E2` the initializer row 0x0121A3E0 registers with _atexit).
// Name: Ego_r.pdb release\world.obj proc 290 / FableWin.pdb debug\world.obj proc 1214: `dynamic atexit destructor for 'GResetProgressTipText'' (two PDBs; the objects agree).
//   The static: ?GResetProgressTipText@@3VCWideString@@A (0x013B89D8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A3E0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228c40@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b89d8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GResetProgressTipText_0121a3e0.cpp"
