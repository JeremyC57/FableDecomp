// NCombatActionHelpers::WeaponPosLeftFootHelperName -- `dynamic atexit destructor for 'NCombatActionHelpers::WeaponPosLeftFootHelperName'': the inline destructor call on the static CCharString 0x013BAFF4
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A1E0, 10 bytes: `mov ecx,offset 0x013BAFF4 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x0121F810 constructs this static and registers 0x0122A1E0 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x0121F810 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/21/staticinit_NCombatActionHelpersWeaponPosLeftFootHelperName_0121f810.cpp"
