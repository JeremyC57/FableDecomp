# Plan 3 kit S2_ENV: the two CScreenFilterParams::LerpTo binders take the shared header's nested filter record, and 0x008859F0 its PDB self

Staged and gated; nothing landed. This is PLAN3 family 9 (`S2_07/FAMILY_RANK.tsv`, CEnvironmentSpellEffectInterface nested params). It covers
S2_04 lines 008859f0 and 00882fe0.
- 2 landed rows change, both at or above 0x00840000. No shared header changes: only existing opt-ins are used.
- `reloc_bindings.tsv`: 1 delete.
- 2 tracker moves: 0x00882FE0 and 0x008859F0, split_fixable -> agree_pdb.
- No T3 lines.
- No K02, K02b, n13 or K07 row is touched, and neither is 0x00560D00.
- Held: the radial-blur lines need header opt-ins (S2_ENV-3).
- Gated on origin/FullDecomp after tools02d (`logs/GATED_AT.txt`); the run ends with `KIT_S2_ENV_GATES_PASS`.

| row | was | now |
|---|---|---|
| 0x008859F0 | `?GetRenderFrameInterpolatedScreenFilterParameters@CEnvironmentSpellEffectInterface@@QBE?AUCScreenFilterParams@@M@Z` over local models, calling `?Interpolate@CScreenFilterParams@@QBE?AU1@ABU1@M@Z` | the PDB `..@@QAE?AUCIDrawEnvironmentScreenFilterParameters@@M@Z` on engine/CEnvironmentSpellEffectInterface.h (RENDERFRAME, INSERT_FILTER_PASS30, DELETE_ENTRIES), calling `?LerpTo@CScreenFilterParams@CEnvironmentSpellEffectInterface@@QAE?AU12@ABU12@M@Z` |
| 0x00880E00 | the same local CScreenFilterParams / Interpolate | the header's nested CScreenFilterParams and LerpTo; the stack model is unchanged |

Tables and renames:
- TABLE_CHANGES: delete `?Interpolate@CScreenFilterParams@@QBE?AU1@ABU1@M@Z` 00882fe0 (witness 008859f0). The PDB name is bound there already (witness 008818a0).
- SELF_SYMBOLS: 1 line. RENAMED: 1 line.
- RESIDUAL_OK: 2 symbols whose text hits are comments and the self-contained test fixture.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 sources, 0 gained warnings |
| residual census | 0 (RESIDUAL_OK: comment / test-fixture text only) |
| regrade | 2 / 2 with test PASS (strict) |
| leaf equality | 0x008859F0 119 bytes, 0x00880E00 65 bytes, PASS |
| pk_all | 0 NEQ gained |
| 6b + new-self check | 0 clashes; the binder 0x006B42F0 defines no copy |
| owner link (7b, with 0x006B42F0) | 0 LNK2005 |
| tracker | 2 moves == EXPECTED_MOVES |

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_ENV \
      "land: the two CScreenFilterParams::LerpTo binders take the shared header's nested filter record, and 0x008859F0 its PDB self (PLAN3 kit S2_ENV)" \
      "PLAN3 N2 S2_ENV: 2 ports (LEAFEQ 2 / 2), 2 tracker moves to agree_pdb, 1 table delete, no header change."
