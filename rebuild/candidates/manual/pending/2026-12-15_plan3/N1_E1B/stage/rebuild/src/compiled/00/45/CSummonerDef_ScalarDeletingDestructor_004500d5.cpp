// CSummonerDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CSummonerDef's vftable 0x01232AEC
// Leaf: ??_GCSummonerDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004500D5, 34 bytes.
// Identity: retail RTTI places 0x004500D5 in slot 0 of CSummonerDef's vftable 0x01232AEC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCSummonerDef@@UAEPAXI@Z` in FableWin; `??_ECSummonerDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CSummonerDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x004500B1's own
//   function ?Alloc@CSummonerDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004500B1 stores CSummonerDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CSummonerDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/45/CSummonerDef_Alloc_004500b1.cpp"
