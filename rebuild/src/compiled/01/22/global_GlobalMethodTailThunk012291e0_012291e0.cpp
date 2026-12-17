// `anonymous namespace'::`dynamic atexit destructor for 'MISSING_ANIM_SHOW_IF_STARTS_WITH'' -- destroys the static MISSING_ANIM_SHOW_IF_STARTS_WITH at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012291E0, 10 bytes: b9 7c a8 3b 01 e9 f6 58 77 ff (the `_$E2` the initializer row 0x0121DF50 registers with _atexit).
// Name: Ego_r.pdb release\thing_creature_base.obj proc 259 / FableWin.pdb debug\thing_creature_base.obj proc 798: `anonymous namespace'::`dynamic atexit destructor for 'MISSING_ANIM_SHOW_IF_STARTS_WITH'' (two PDBs; the objects agree).
//   The static: ?MISSING_ANIM_SHOW_IF_STARTS_WITH@?A0x1ba66e34@@3VCCharString@@A (0x013BA87C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121DF50's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012291e0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013ba87c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_MISSINGANIMSHOWIFSTARTSWITH_0121df50.cpp"
