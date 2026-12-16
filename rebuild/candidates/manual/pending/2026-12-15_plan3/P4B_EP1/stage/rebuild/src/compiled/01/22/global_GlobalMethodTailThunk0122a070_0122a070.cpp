// `dynamic atexit destructor for 'CWeaponDef::TooHeavyAnimationGroupName'' -- destroys the static CWeaponDef::TooHeavyAnimationGroupName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A070, 10 bytes: b9 5c af 3b 01 e9 66 4a 77 ff (the `_$E2` the initializer row 0x0121F610 registers with _atexit).
// Name: Ego_r.pdb release\tc_weapon_def.obj proc 2 / FableWin.pdb debug\tc_weapon_def.obj proc 2: `dynamic atexit destructor for 'CWeaponDef::TooHeavyAnimationGroupName'' (two PDBs; the objects agree).
//   The static: ?TooHeavyAnimationGroupName@CWeaponDef@@2VCCharString@@B (0x013BAF5C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F610's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a070@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013baf5c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_CWeaponDefTooHeavyAnimationGroupName_0121f610.cpp"
