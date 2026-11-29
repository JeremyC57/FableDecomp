# HP13 slot lists (rebuild/manifest/rtti-vtables-full.tsv)

## CCombatSequenceDef, vftable 0x01234BBC (25 slots), base CParentDefClassBase 0x01230CBC
- Overrides: 0 `??_G` 0x004588C6 (implicit dtor, not declared), 18 Transfer 0x0046C6F0, 19 Copy 0x00461D4B, 20 GetSizeofClass 0x004588C2
  (CParentDefClassBase has `_purecall` at 18-20). Every other slot is CParentDefClassBase's (same address in both tables).
- engine/CCombatSequenceDef.h FABLE_RETAIL_CCOMBATSEQUENCEDEF declares exactly the three: it is the class body landed 0x004588A5 already
  compiled, so its `??_7CCombatSequenceDef@@6B@` is unchanged (objects equal) and reads 25 of 25 retail (18 EQ, 6 PDB2, 1 DTOR:
  evidence/i1/vt/004588a5_{head,new}.txt). Control: Copy dropped -> slot 19 `__purecall` (004588a5_control.txt).
- Not a `_VIRTUALS` macro: the retail branch is new and declares the class's whole override list unconditionally (no single-slot opt-in
  exists to fold; RHP8-4's "whole list" is met).

## CCombatSequenceGeneric, vftable 0x01261D74 (20 slots)
- The seven rows define slots 2 GetName, 3 GetCombatSequenceType, 4 GetCombatSequenceInterruptionType, 13 IsToPreferSequenceWhenValid,
  14 IsSequenceWithActions, 15 GetZone, 16 GetFramesToPredictTargetPosition through HP11's landed FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_VIRTUALS
  (no header change). Each self is the RTTI-placed PDB name (both sets; GetZone / GetFramesToPredictTargetPosition protected `M`).

## CEngineLandscapeRenderer, vftable 0x012A2B54 (13 slots), definers 0x00B67920 (dtor) / 0x00B69000 (ctor)
| slot | retail | HEAD table | new table |
|---|---|---|---|
| 0 | 0x00B6CAB0 | ??_E (DTOR) | same |
| 1 | 0x00B68610 | CEngineComponent::FrameStart (DIFF) | CEngineLandscapeRenderer::FrameStart (EQ) |
| 2, 5-8, 12 | base | CEngineComponent (EQ) | same |
| 3 | 0x00B684F0 | CEngineComponent::LoadNewScene (DIFF) | CEngineLandscapeRenderer::LoadNewScene (EQ) |
| 4 | 0x00B6B0B0 | CEngineComponent::Render (DIFF) | ?Render@CEngineLandscapeRenderer@@UAEXABVCEngineComponentRenderParams@@@Z (EQ; HP12's respell) |
| 9 | 0x00B6CA20 | CEngineComponent::GetConsoleEnableFunctionName (DIFF) | CEngineLandscapeRenderer:: (EQ) |
| 10 | 0x00B6CA10 | CEngineLandscapeRenderer::PeekSceneFilterFlags (EQ) | same |
| 11 | 0x00B676A0 | CEngineComponent::OnReleaseDefaultPoolResources (PDB2) | CEngineLandscapeRenderer:: (PDB2) |
Scope check (RHP11-6): overrides 1 3 4 9 10 11 carry the derived scope, inherited 2 5-8 12 the base's. Control (slot 1 dropped from a header
copy) -> slot 1 DIFF (evidence/i5/vt_00b67920_control.txt).
