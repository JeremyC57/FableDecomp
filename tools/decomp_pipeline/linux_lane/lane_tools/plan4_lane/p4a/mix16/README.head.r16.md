# PLAN5 kit P4A_MIX16: agent A round-16 resume queue, 9 tracker moves (CCountedPointer<CCombatActionBase>::Reset, Transfer<EReverbEnvironmentType> binder, CPersistTraits<> wave 1)

PLAN5 agent A, round 16 (2026-12-17). Rows from three owner units ride together because each alone is under five moves (efficiency budget):
the `Transfer<>()` unit (binder 0x004715AB, which P4A_TR1 missed: coordinator census delta 756330e53e), the `CCountedPointer<>` A2 pair
(0x00905FD0 / 0x00668D90), and the first wave of the `CPersistTraits<>` unit (self respells that close with their callers).

- **Queue subject:** `land: agent A resume queue, CCountedPointer<CCombatActionBase>::Reset binders, the missed Transfer<EReverbEnvironmentType> binder and seven CPersistTraits<> selves respelt onto their PDB spellings, 9 tracker moves (PLAN5 kit P4A_MIX16)`
- **Body:** `(a) 0x00905FD0 is FableWin's CCountedPointer<CCombatActionBase>::Reset: ten combat-sequence OnCreate binders move onto it from the CCreatureActionBase spelling (that instance is 0x00668D90, a byte-identical body) or the non-template stand-in. (b) Row 0x004715AB (CRegionDef::Transfer), the binder P4A_TR1 missed (census delta 756330e53e), calls ??$Transfer@W4EReverbEnvironmentType@@@CPersistContext@@QAEXAAW4EReverbEnvironmentType@@@Z, so 0x00454CFA returns to agree_descriptive. (c) seven CPersistTraits<T> selves take their PDB spellings (reference parameters, non-const; 0x004CBD50 is the signed char instance, 0x005D8185 the unsigned long one, 0x004EA2BB the traits destructor), with binders 0x00619130 / 0x004EC85A. Every owner proved by leafeq (step 7d). 5 reloc_bindings deletes. 1 T3 line.`

## Tracker moves: 9 (EXPECTED_MOVES = the tracker dry run, logs/TRACKER_DRY.txt)

| address | from | to | name |
|---|---|---|---|
| 0x00905FD0 | split_pdb_multi | agree_pdb | `?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z` (FableWin, one PDB) |
| 0x00454CFA | split_unknown | agree_descriptive | `??$Transfer@W4EReverbEnvironmentType@@@CPersistContext@@QAEXAAW4EReverbEnvironmentType@@@Z` (P4A_TR1 best-evidence; binder 0x004715AB) |
| 0x00405940 | split_fixable | agree_pdb | `?TransferBinaryIn@?$CPersistTraits@E@@QAEXAAVCMemoryDataInputStream@@AAE@Z` (Ego_r + FableWin) |
| 0x0044B890 | split_fixable | agree_pdb | `...CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` (Ego_r + FableWin) |
| 0x004CBC70 | split_fixable | agree_pdb | `...CPersistTraits@F@@QAEXAAVCMemoryDataInputStream@@AAF@Z` (Ego_r + FableWin) |
| 0x004CBD50 | split_fixable | agree_pdb | `...CPersistTraits@C@@QAEXAAVCMemoryDataInputStream@@AAC@Z` (FableWin; was the `E` spelling of 0x00405940: one name, two addresses) |
| 0x004E959D | split_fixable | agree_pdb | `?TransferBinaryOut@?$CPersistTraits@VCObjectAugmentationParticleSet@@@@QAEXAAVCDataOutputStream@@ABV...@Z` (Ego_r + FableWin) |
| 0x004EA2BB | split_fixable | agree_pdb | `??1?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ` (FableWin; was the free stand-in `OnReadFinished`) |
| 0x005D8185 | split_fixable | agree_pdb | `?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z` (FableWin; was `CPersistTraits<EInputKey>`) |

No address gains a spelling (`gain_spelling 0`).

## Owners (21, every one proved by leafeq at step 7d; RENAME.tsv empty)
- **0x004715AB** CRegionDef::Transfer: the P4A_TR1 binder edit (the non-template `Transfer(EReverbEnvironmentType&)` declaration goes; the
  call binds the member template). LEAFEQ PASS, 442 bytes, 33 relocations.
- **Ten OnCreate binders of 0x00905FD0** (0x009061E0, 0x00907E00, 0x00908810, 0x00908960, 0x00908F20, 0x0090A340, 0x0090A400 from the
  CCreatureActionBase spelling; 0x00906050, 0x00909E30, 0x0090A1F0 from the non-template `?Reset@CCountedPointer@@...`). 51 landed sibling
  binders already bind the CCombatActionBase spelling; Ego_r.pdb `CCombatAction::CreatureAction` is `CCountedPointer<CCombatActionBase>`
  (engine/CCombatAction.h). 0x0090A400 was found by a census-wide grep (it is not in the record's rows_touched). The seven
  CCreatureActionBase rows name CCombatActionBase by a forward declaration and cast each `new` action to it (no local model of a headered
  class is added: HDR_AS_HEAD as at HEAD).
- **0x00668D90** (comment only): the placement note for the CCreatureActionBase instance (its callers, witness 0x00664490, hold
  `CCountedPointer<CCreatureActionBase>`); the bodies at 0x00668D90 and 0x00905FD0 are byte-identical in retail, so the names are placed by
  the callers' pointer types, as FableWin names both instances.
- **CPersistTraits selves (7):** pointer parameters become references (the body keeps its pointer names as aliases), the stand-in stream
  class `CMemoryDataInputStreamReader` becomes the PDB's `CMemoryDataInputStream&` (the inline Read stays on the derived helper), the
  const member qualifier goes. 0x004EA2BB declares an explicit class specialization of engine/CPersistTraits.h's template (named only)
  whose destructor frees DefaultVal's buffer. Each gains a full `// Leaf:` line.
- **Binders 0x00619130, 0x004EC85A:** call the PDB spelling.

## Tables
- reloc_bindings: 5 deletes (the old spelling's witness line, where the new spelling is already bound at the same target), including the
  coordinator's 756330e53e line `?Transfer@CPersistContext@@QAEXAAW4EReverbEnvironmentType@@@Z 00454cfa 004715ab`.
- self_symbols: 7 in-place replaces (SELF_SYMBOLS.tsv).
- RESIDUAL_OK: 3 lines (textual census hits on CCountedPointer::Reset / CPersistContext::Transfer of other instances; step 3d finds no
  landed object that defines or references the removed spellings).
- T3_ADD: 1 line (0x00E1E040 / 0x00E38EB0: the nested script enums).
- decisions_check `--pending --rows`: COVERAGE FAIL on 0x00905FD0 (51 rows) and 0x00454CFA (1 row). Each "missing" row already binds the
  decided spelling (0x00454CFA's is its own self row; 0x00905FD0's are its self row and 50 landed siblings): the check counts every
  rows_touched row, including rows with nothing to change.

## Left out (held, for a later kit)
- **0x0045228F unit** (0x007E1E30 + binders 0x00463BFF / 0x00458D6F / 0x004E5D08): step 5 stops on 0x007E1E30's inline
  `Transfer<CDefString>` copy (pick-any, 60 bytes vs retail 55, unreached). HEAD emits the same copy under the stand-in name, which the
  kit's table delete leaves with no address, so pkhead grades it NOADDR and the copy counts as gained. The leaf needs the body inlined
  (declaration-only fails LEAFEQ), and 0x00675E20's copy is not comdat_cmp IDENTICAL (no PK_DEBT emitter).
- **0x0040EFB0 + binder 0x00464D23**: 0x00464D23 keeps a noinline out-of-line `CPersistTraits<float>::TransferBinaryIn` body (its leaf
  needs it: declaration-only fails LEAFEQ); respelt, that body becomes a strong NEQ copy (80 vs 109 bytes) of 0x0040EFB0's own name.
- **0x005CC6C0**: the old self spelling is still defined (inline local `CPersistTraits<long>::TransferOut(..., const long*) const`) by
  rows 0x0057F78F, 0x006C78F0 and 0x00755A30, outside the kit (step 3d orphans).

## Gate history
- g1 (base 4597114755): CHAIN_STOP census (3b textual residuals) and 3d orphans for 0x005CC6C0. Fixed: RESIDUAL_OK lines; 0x005CC6C0 held.
- g2: stopped by me when the coordinator's census delta arrived (756330e53e); rebased, 0x004715AB added.
- g3 (base 756330e53e): CHAIN_STOP pk NEQ 2 (0x007E1E30, 0x00464D23). Both units held.
