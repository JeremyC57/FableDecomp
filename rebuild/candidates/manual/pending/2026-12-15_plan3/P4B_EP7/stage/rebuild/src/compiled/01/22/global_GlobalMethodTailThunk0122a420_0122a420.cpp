// `anonymous namespace'::`dynamic atexit destructor for 'PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2'' -- destroys the static PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2 at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A420, 10 bytes: b9 28 b7 3b 01 e9 b6 46 77 ff (the `_$E2` the initializer row 0x01221C80 registers with _atexit).
// Name: Ego_r.pdb release\ai_state_group_work_in_warehouse.obj proc 15 / FableWin.pdb debug\ai_state_group_work_in_warehouse.obj proc 86: `anonymous namespace'::`dynamic atexit destructor for 'PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2'' (two PDBs; the objects agree).
//   The static: ?PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2@?A0x85813e8c@@3VCCharString@@A (0x013BB728), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221C80's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a420@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bb728@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_PUTCRATEINPILEANIMNAMELEVEL2_01221c80.cpp"
