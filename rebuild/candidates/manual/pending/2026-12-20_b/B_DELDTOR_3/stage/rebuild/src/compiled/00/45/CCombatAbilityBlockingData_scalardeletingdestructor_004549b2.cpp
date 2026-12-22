// CCombatAbilityBlockingData::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00453E1A, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCombatAbilityBlockingData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004549B2, 28 bytes; slot 0 of the class table 0x01232DEC.
// Naming (2026-12-22, kit B_DELDTOR_3): was ??_GCCombatAbilityBlockingData@@QAEPAXI@Z on a local model.
// TU: retail has the constructor 0x00453DE0, 0x00453E16 and 0x00453E1A in a row, one unit; its text gives all of them and 0x004549B2.
//   Included below with no code of its own (Option S thin row, EXTRA_RULES).
// Pick-any: the unit also emits a 5-byte copy of ??1?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ, a jump to ~_Rb_tree 0x00451B07. Unreached; retail has it at 0x0045358B, where no row stands (nohome_copies.tsv).
#include "../src/compiled/00/45/CCombatAbilityBlockingData_CCombatAbilityBlockingData_00453de0.cpp"
