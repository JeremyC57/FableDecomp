// CCombatAbilityBlockingData::~CCombatAbilityBlockingData() -- destroy the weapon set through ~_Rb_tree 0x00451B07; the base's inline empty destructor stores the class table of CCombatAbilityData
// Leaf: ??1CCombatAbilityBlockingData@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453E1A, 19 bytes; called by 0x004549B2 and 0x00453E51.
// Naming (2026-12-22, kit B_DELDTOR_3): the class comes from the shared header now, and the member destructor is ~_Rb_tree (was ~set on a local model).
// TU: retail has the constructor 0x00453DE0, 0x00453E16 and 0x00453E1A in a row, one unit; its text gives all of them and 0x004549B2.
//   Included below with no code of its own (Option S thin row, EXTRA_RULES).
// Pick-any: the unit also emits a 5-byte copy of ??1?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ, a jump to ~_Rb_tree 0x00451B07. Unreached; retail has it at 0x0045358B, where no row stands (nohome_copies.tsv).
#include "../src/compiled/00/45/CCombatAbilityBlockingData_CCombatAbilityBlockingData_00453de0.cpp"
