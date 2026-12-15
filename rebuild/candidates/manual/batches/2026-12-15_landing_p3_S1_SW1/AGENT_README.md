# PLAN3 kit S1_SW1: 18 self rows across 11 S1 ranges take their PDB spellings (virtual letter / pointer -> reference)

Staged and gated; nothing landed. This is the first cross-range sweep of PLAN3 N1, built on the coordinator's finding that the two cheap
shapes beat any header family. Each row is a self line that differs from the PDB spelling only in the virtual letter (QAE/QBE ->
UAE/UBE), only pointer -> reference, or both.
- Every row is below 0x00840000 (N1). No K02 / K02b / n13 row is touched.
- It was built with `naming_batch/respell_batch.py` as applied at 9759264250 (tools02b) and gated by the shared kit gate (the
  `land_check.sh` here is the stub).
- 18 landed rows change, `reloc_bindings.tsv` gets 11 adds, `self_symbols.tsv` gets 18 replaced lines, and there are 18 tracker moves.

## Rate
I measured the shapes over S1_01..S1_46, comparing each self line's target spelling with the row's current self (`self_symbols.tsv`,
else the census self):
- 26 lines match: 11 virtual letter only, 7 pointer -> reference only, 8 both. S2 had 31.
- None of the 26 addresses has a binder line elsewhere, and the HEAD census shows no other binder of any old self.
- **18 of 26 close (69 %).**
- The other 8 need a header first (`T3_ADD.tsv`, FINDINGS S1_SW1-2):
  - 0x0049B460 CProgressDisplay::IsActive: `fable_boot.h` models the vptr as a plain member;
  - five Def `Copy` rows: their row-local CDefClassBase models have no vptr, so a derived virtual moves the base to +4;
  - two CInputProcess* `ProcessInput` rows: objeq_rename FAIL on the flat CInputProcessGameBase layout.

## Changes (each proven by objeq_rename against HEAD; 0x00614DA0 by the leaf compare, LEAFEQ.tsv)
Edits are in place on each row's own model. The vptr comes out of the existing pad where the class is a padded stand-in (`char pad[N - 4]`, as
S2_04 did for GiveHeroExpression). Constructors and functions whose callees still take pointers pass `&x`; those callee spellings are
unchanged. The `// Leaf:` lines carry the new self.

| row | shape | was | now (Ego_r + FableWin) |
|---|---|---|---|
| 0x00459353 | virtual + pointer -> reference | `?Transfer@CCreatureAbilityDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CCreatureAbilityDef@@UAEXAAVCPersistContext@@@Z` |
| 0x00469C2E | virtual + pointer -> reference | `?Transfer@CTextureReplacementDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CTextureReplacementDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004E299B | virtual letter | `?Copy@CParticleAttacherDef@@QAEXPBVCDefClassBase@@@Z` | `?Copy@CParticleAttacherDef@@UAEXPBVCDefClassBase@@@Z` |
| 0x004E55F1 | virtual + pointer -> reference | `?Transfer@CHeroSuitDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CHeroSuitDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004E7E36 | virtual + pointer -> reference | `?Transfer@CSkeletalMorphDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CSkeletalMorphDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004E8987 | virtual + pointer -> reference | `?Transfer@CContainerRewardHeroDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CContainerRewardHeroDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004E9CAA | virtual + pointer -> reference | `?Transfer@CParticleAttacherDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CParticleAttacherDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004EA20E | virtual + pointer -> reference | `?Transfer@CReplaceableMeshDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CReplaceableMeshDef@@UAEXAAVCPersistContext@@@Z` |
| 0x004EDE1B | virtual + pointer -> reference | `?Transfer@CMultiStaticMeshDef@@QAEXPAVCPersistContext@@@Z` | `?Transfer@CMultiStaticMeshDef@@UAEXAAVCPersistContext@@@Z` |
| 0x00614DA0 | pointer -> reference | `?TransferBinaryIn@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXPAVCMemoryDataInputStream@@PAVCUIRegionInfo@CTCInventoryMap@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXAAVCMemoryDataInputStream@@AAVCUIRegionInfo@CTCInventoryMap@@@Z` |
| 0x0066A5B0 | pointer -> reference | `??0CCombatAction_GenericResponseToExplosion@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVC3DVector@@2@Z` | `??0CCombatAction_GenericResponseToExplosion@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z` |
| 0x0066A690 | pointer -> reference | `??0CCombatAction_GenericResponseToDrain@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCombatAction_GenericResponseToDrain@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x0068B7C0 | virtual letter | `?ProcessInput@CInputProcessInventoryTradeScreen@@QAEXABVCInputEvent@@AAVCProcessedInput@@@Z` | `?ProcessInput@CInputProcessInventoryTradeScreen@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z` |
| 0x006ED9E0 | pointer -> reference | `?DeregisterDestroyedCombatant@CCombatManager@@QAEXPAVCThingCreatureBase@@@Z` | `?DeregisterDestroyedCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z` |
| 0x0074DAC0 | pointer -> reference | `??0CCreatureAction_RiseUp@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_RiseUp@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` |
| 0x0074DBB0 | pointer -> reference | `??0CCreatureAction_OnGenerate@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_OnGenerate@@QAE@AAVCThingCreatureBase@@@Z` |
| 0x00751A90 | virtual letter | `?OnAppearanceClear@CTCLook@@QAEXXZ` | `?OnAppearanceClear@CTCLook@@UAEXXZ` |
| 0x007EE7E0 | pointer -> reference | `??0CCreatureAction_OpenChest@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_OpenChest@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` |

## Gates (`logs/land_check.log`, shared kit gate)
| gate | result |
|---|---|
| header policy | 18 staged sources, 0 gained warnings; all 18 are HDR_AS_HEAD rows (their row-local models are HEAD debt, unchanged in kind) |
| regrade | 18 / 18 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 17 / 17; LEAFEQ PASS 0x00614DA0 (990 bytes, 10 relocations) |
| pk_all | 0 NEQ gained |
| vtgate2 | 5 objects with a vftable, 5 OK |
| strong-definition pre-check | 0 clashes |
| owner link | 0 LNK2005 (HEAD 0), 0 gained |
| residual-binder census | 0 (15 RESIDUAL_OK lines from the census cache, 1 by a compile of 0x0094DBC0) |
| tracker | 18 moves = EXPECTED_MOVES: 11 rtti_identified -> agree_pdb, 7 split_fixable -> agree_pdb |
| T3 | 8 lines booked to T3_PORT_QUEUE (T3_ADD.tsv) |
Gated at 9759264250 (`logs/GATED_AT.txt`): `KIT_S1_SW1_GATES_PASS`, 139 s.

## Findings (`FINDINGS.tsv`)
- S1_SW1-1: respell_batch's `// Leaf:` normalisation left a full old self Leaf line in place, so the tracker read the old self. I fixed it
  by hand here; the tool fix is tools02c.
- S1_SW1-2: the eight header-first lines.
- S1_SW1-3: the 0x0074DAC0 residual answered by compiling 0x0094DBC0.
- S1_SW1-4: the shape counts.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SW1 \
      "land: 18 Def, combat-action, input and look rows take their PDB virtual and reference spellings in place (PLAN3 kit S1_SW1)" \
      "PLAN3 N1 S1_SW1: objeq_rename 17 + leafeq 1, 11 table adds, 18 tracker moves; 8 header-first lines booked."
