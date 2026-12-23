// NCombatActionHelpers::WeaponPosRightFootHelperName -- `dynamic atexit destructor for 'NCombatActionHelpers::WeaponPosRightFootHelperName'': the inline destructor call on the static CCharString 0x013BAFF8
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A1F0, 10 bytes: `mov ecx,offset 0x013BAFF8 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x0121F830 constructs this static and registers 0x0122A1F0 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x0121F830 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/21/staticinit_NCombatActionHelpersWeaponPosRightFootHelperName_0121f830.cpp"
