// CEngineScenePrimitiveStatsEnumerator::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEngineScenePrimitiveStatsEnumerator's vftable 0x012A534C
// Leaf: ??_GCEngineScenePrimitiveStatsEnumerator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BACB80, 30 bytes.
// Identity: retail RTTI places 0x00BACB80 in slot 0 of CEngineScenePrimitiveStatsEnumerator's vftable 0x012A534C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEngineScenePrimitiveStatsEnumerator@@UAEPAXI@Z` in FableWin; `??_ECEngineScenePrimitiveStatsEnumerator@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEngineScenePrimitiveStatsEnumerator::`scalar deleting destructor' in one object, engine_scene_primitive_stats.obj, the object that also holds 0x00BACA20's own
//   function ??0CEngineScenePrimitiveStatsEnumerator@@QAE@AAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@ABVC2DBoxF@@W4EEnginePrimitiveStatIndex@@K@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00BACA20 stores CEngineScenePrimitiveStatsEnumerator's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?CEngineScenePrimitiveStatsEnumerator_scalar_deleting_destructor@@YIPAXPAUCEngineScenePrimitiveStatsEnumerator@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/ba/CEngineScenePrimitiveStatsEnumerator_CEngineScenePrimitiveStatsEnumerator_00baca20.cpp"
