// dynamic atexit destructor of WeaponPosRightFootHelperName -- destroys the static WeaponPosRightFootHelperName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A1F0, 10 bytes: b9 f8 af 3b 01 e9 e6 48 77 ff (the `_$E2` the initializer row 0x0121F830 registers with _atexit).
// Name: NCombatActionHelpers::`dynamic atexit destructor for 'WeaponPosRightFootHelperName'' (Ego_r.pdb, FableWin.pdb).
//   The static: WeaponPosRightFootHelperName (0x013BAFF8), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F830's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_NCombatActionHelpersWeaponPosRightFootHelperName_0121f830.cpp"
