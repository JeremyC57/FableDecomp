# PLAN5 kit P4A_MIX16: agent A round-16 resume queue, 11 tracker moves (Transfer<CDefString>, CCountedPointer<CCombatActionBase>::Reset, CPersistTraits<> wave 1)

PLAN5 agent A, round 16 (2026-12-17). Rows from three owner units ride together because each alone is under five moves (efficiency budget):
the `Transfer<>()` unit (0x0045228F, left out of P4A_TR1), the `CCountedPointer<>` A2 pair (0x00905FD0 / 0x00668D90), and the first wave of
the `CPersistTraits<>` unit (self respells that close with their callers).

- **Queue subject:** `land: agent A resume queue, Transfer<CDefString> and CCountedPointer<CCombatActionBase>::Reset binders respelt and eight CPersistTraits<> selves onto their PDB spellings, 11 tracker moves (PLAN5 kit P4A_MIX16)`
- **Body:** `(a) 0x0045228F: row 0x007E1E30 inlines CPersistContext::Transfer<CDefString> as an explicit specialization of the member template (was a non-template inline overload), and binders 0x00463BFF / 0x00458D6F / 0x004E5D08 call ??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z (DESCRIPTIVE line, the P4A_TR1 best-evidence basis). (b) 0x00905FD0 is FableWin's CCountedPointer<CCombatActionBase>::Reset: ten combat-sequence OnCreate binders move onto it from the CCreatureActionBase spelling (that instance is 0x00668D90, a byte-identical body) or the non-template stand-in. (c) eight CPersistTraits<T> selves take their PDB spellings (reference parameters, non-const; 0x004CBD50 is the signed char instance, 0x005D8185 the unsigned long one, 0x004EA2BB the traits destructor), with binders 0x00464D23 / 0x00619130 / 0x004EC85A. Every owner proved by leafeq (step 7d). 6 reloc_bindings deletes. 1 T3 line.`

## Tracker moves: 11 (EXPECTED_MOVES = the tracker dry run, logs/TRACKER_DRY.txt)

| address | from | to | name |
|---|---|---|---|
| 0x0045228F | split_unknown | agree_descriptive | `??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z` (best-evidence, P4A_TR1 family) |
| 0x00905FD0 | split_pdb_multi | agree_pdb | `?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z` (FableWin, one PDB) |
| 0x00405940 | split_fixable | agree_pdb | `?TransferBinaryIn@?$CPersistTraits@E@@QAEXAAVCMemoryDataInputStream@@AAE@Z` (Ego_r + FableWin) |
| 0x0040EFB0 | split_fixable | agree_pdb | `...CPersistTraits@M@@QAEXAAVCMemoryDataInputStream@@AAM@Z` (Ego_r + FableWin) |
| 0x0044B890 | split_fixable | agree_pdb | `...CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` (Ego_r + FableWin) |
| 0x004CBC70 | split_fixable | agree_pdb | `...CPersistTraits@F@@QAEXAAVCMemoryDataInputStream@@AAF@Z` (Ego_r + FableWin) |
| 0x004CBD50 | split_fixable | agree_pdb | `...CPersistTraits@C@@QAEXAAVCMemoryDataInputStream@@AAC@Z` (FableWin; was the `E` spelling of 0x00405940: one name, two addresses) |
| 0x004E959D | split_fixable | agree_pdb | `?TransferBinaryOut@?$CPersistTraits@VCObjectAugmentationParticleSet@@@@QAEXAAVCDataOutputStream@@ABV...@Z` (Ego_r + FableWin) |
| 0x004EA2BB | split_fixable | agree_pdb | `??1?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ` (FableWin; was the free stand-in `OnReadFinished`) |
| 0x005CC6C0 | split_fixable | agree_pdb | `?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z` (Ego_r + FableWin) |
| 0x005D8185 | split_fixable | agree_pdb | `?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z` (FableWin; was `CPersistTraits<EInputKey>`) |

No address gains a spelling (`gain_spelling 0`). Per kind: B6a self signature 6 passed (0x00405940, 0x0040EFB0, 0x0044B890, 0x004CBC70,
0x004E959D, 0x005CC6C0), B6d self other 3 passed (0x004CBD50, 0x004EA2BB, 0x005D8185), C7 1 passed (0x0045228F), A2 1 passed (0x00905FD0).

## Owners (27, every one proved by leafeq at step 7d; RENAME.tsv empty)
- **0x007E1E30** CCarriedReadableDef::Transfer: its local CPersistContext model declares `template <class T> void Transfer(T&)` and defines
  `template <> inline ... Transfer<CDefString>` (same body). The emitted copy is now `??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z`
  (home 0x0045228F) instead of the stand-in `?Transfer@CPersistContext@@QAEXAAVCDefString@@@Z`; the leaf is LEAFEQ with an empty map.
- **0x00463BFF / 0x00458D6F / 0x004E5D08:** the P4A_TR1 binder edit (proved there, re-proved on this tip).
- **Ten OnCreate binders of 0x00905FD0** (0x009061E0, 0x00907E00, 0x00908810, 0x00908960, 0x00908F20, 0x0090A340, 0x0090A400 from the
  CCreatureActionBase spelling; 0x00906050, 0x00909E30, 0x0090A1F0 from the non-template `?Reset@CCountedPointer@@...`). 51 landed sibling
  binders already bind the CCombatActionBase spelling; Ego_r.pdb `CCombatAction::CreatureAction` is `CCountedPointer<CCombatActionBase>`
  (engine/CCombatAction.h). 0x0090A400 was found by a census-wide grep (it is not in the record's rows_touched). The seven
  CCreatureActionBase rows name CCombatActionBase by a forward declaration and cast each `new` action to it (no local model of a headered
  class is added: HDR_AS_HEAD as at HEAD).
- **0x00668D90** (comment only): the placement note for the CCreatureActionBase instance (its callers, witness 0x00664490, hold
  `CCountedPointer<CCreatureActionBase>`); the bodies at 0x00668D90 and 0x00905FD0 are byte-identical in retail, so the names are placed by
  the callers' pointer types, as FableWin names both instances.
- **CPersistTraits selves (9):** pointer parameters become references (the body keeps its pointer names as aliases), the stand-in stream
  class `CMemoryDataInputStreamReader` becomes the PDB's `CMemoryDataInputStream&` (the inline Read stays on the derived helper), the
  const member qualifier goes. 0x004EA2BB declares an explicit class specialization of engine/CPersistTraits.h's template (named only)
  whose destructor frees DefaultVal's buffer. Each gains a full `// Leaf:` line.
- **Binders 0x00464D23, 0x00619130, 0x004EC85A:** call (and, in 0x00464D23, define the pick-any copy of) the PDB spelling.

## Tables
- reloc_bindings: 6 deletes (the old spelling's witness line, where the new spelling is already bound at the same target).
- DESCRIPTIVE: 1 add (0x0045228F).
- self_symbols: 9 in-place replaces (SELF_SYMBOLS.tsv).
- T3_ADD: 1 line (0x00E1E040 / 0x00E38EB0: the nested script enums).
- **For the coordinator (T3 strike):** `plan5_P4A_TR1 0x0045228F` is closed by this kit.
