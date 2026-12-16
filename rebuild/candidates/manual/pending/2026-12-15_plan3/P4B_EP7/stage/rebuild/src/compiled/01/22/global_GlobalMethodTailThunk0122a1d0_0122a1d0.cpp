// `anonymous namespace'::`dynamic atexit destructor for 'DEFAULT_SLEEP_ANIM_NAME'' -- destroys the static DEFAULT_SLEEP_ANIM_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A1D0, 10 bytes: b9 d4 af 3b 01 e9 06 49 77 ff (the `_$E2` the initializer row 0x0121F760 registers with _atexit).
// Name: Ego_r.pdb release\creature_modes.obj proc 300 / FableWin.pdb debug\creature_modes.obj proc 490: `anonymous namespace'::`dynamic atexit destructor for 'DEFAULT_SLEEP_ANIM_NAME'' (two PDBs; the objects agree).
//   The static: ?DEFAULT_SLEEP_ANIM_NAME@?A0xbb2e8c57@@3VCCharString@@A (0x013BAFD4), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F760's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a1d0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bafd4@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_DEFAULTSLEEPANIMNAME_0121f760.cpp"
