// CCoinGameObstacleDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCoinGameObstacleDef's vftable 0x0123D3E4
// Leaf: ??_GCCoinGameObstacleDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D8F2F, 34 bytes.
// Identity: retail RTTI places 0x004D8F2F in slot 0 of CCoinGameObstacleDef's vftable 0x0123D3E4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCoinGameObstacleDef@@UAEPAXI@Z` in FableWin; `??_ECCoinGameObstacleDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCoinGameObstacleDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D8F0B's own
//   function ?Alloc@CCoinGameObstacleDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D8F0B stores CCoinGameObstacleDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCoinGameObstacleDef_scalar_deleting_destructor@@YIPAXPAVCCoinGameObstacleDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CCoinGameObstacleDef_scalar_deleting_destructor@@YIPAXPAVCCoinGameObstacleDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CCoinGameObstacleDef_Alloc_004d8f0b.cpp"
