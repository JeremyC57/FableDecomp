// CBankFileAsync::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CBankFileAsync's vftable 0x0129B8D4
// Leaf: ??_GCBankFileAsync@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D81A0, 30 bytes.
// Identity: retail RTTI places 0x009D81A0 in slot 0 of CBankFileAsync's vftable 0x0129B8D4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCBankFileAsync@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECBankFileAsync@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CBankFileAsync::`scalar deleting destructor' in one object, lib_bank_file_async.obj, the object that also holds 0x009D6490's own
//   function ??1CBankFileAsync@@UAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x009D6490 stores CBankFileAsync's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?ScalarDeletingDestructor@CBankFileAsync@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/9d/CBankFileAsync_CBankFileAsync_009d6490.cpp"
