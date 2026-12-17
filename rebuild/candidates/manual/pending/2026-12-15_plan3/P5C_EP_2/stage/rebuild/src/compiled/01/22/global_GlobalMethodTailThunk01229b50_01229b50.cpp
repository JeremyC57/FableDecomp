// `anonymous namespace'::`dynamic atexit destructor for 'BOASTING_CROWD_HOOK_QUEST_NAME'' -- destroys the static BOASTING_CROWD_HOOK_QUEST_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229B50, 10 bytes: b9 e4 ad 3b 01 e9 86 4f 77 ff (the `_$E2` the initializer row 0x0121EFA0 registers with _atexit).
// Name: Ego_r.pdb release\tc_boasting_crowd_control.obj proc 45 / FableWin.pdb debug\tc_boasting_crowd_control.obj proc 134: `anonymous namespace'::`dynamic atexit destructor for 'BOASTING_CROWD_HOOK_QUEST_NAME'' (two PDBs; the objects agree).
//   The static: ?BOASTING_CROWD_HOOK_QUEST_NAME@?A0x0ac048e8@@3VCCharString@@A (0x013BADE4), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EFA0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229b50@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bade4@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_BOASTINGCROWDHOOKQUESTNAME_0121efa0.cpp"
