// `anonymous namespace'::`dynamic atexit destructor for 'PICK_UP_ANIM_NAME_LEVEL2'' -- destroys the static PICK_UP_ANIM_NAME_LEVEL2 at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A410, 10 bytes: b9 24 b7 3b 01 e9 c6 46 77 ff (the `_$E2` the initializer row 0x01221C60 registers with _atexit).
// Name: Ego_r.pdb release\ai_state_group_work_in_warehouse.obj proc 14 / FableWin.pdb debug\ai_state_group_work_in_warehouse.obj proc 85: `anonymous namespace'::`dynamic atexit destructor for 'PICK_UP_ANIM_NAME_LEVEL2'' (two PDBs; the objects agree).
//   The static: ?PICK_UP_ANIM_NAME_LEVEL2@?A0xaf3e1535@@3VCCharString@@A (0x013BB724), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01221C60's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a410@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bb724@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_PICKUPANIMNAMELEVEL2_01221c60.cpp"
