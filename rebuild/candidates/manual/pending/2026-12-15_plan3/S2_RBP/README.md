# Plan 3 kit S2_RBP: the radial-blur records take their PDB special members, and the five radial-blur rows move onto the shared headers

Staged and gated; nothing landed. This is the header kit S2_ENV-3 asked for (PLAN3 family 9, CEnvironmentSpellEffectInterface nested
params). It closes S2_04's held lines 008854a0 / 00885680 (binder 0x008857E0); 00885070 (binder 0x008853A0) already had its PDB
spelling (S2_04), and its binder now drops its row-local class model too.
- 2 shared headers change, both add-only opt-ins (4b: 121 includers, the 5 that differ are kit rows).
- 5 landed rows change, all at or above 0x00840000; one of them (0x008857E0) is renamed (source, test, catalog, oracle, manifest, label).
- `reloc_bindings.tsv`: 2 replaces. 2 tracker moves: 0x008854A0 and 0x00885680, split_fixable -> agree_pdb.
- No new self, no T3 line, no K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_RBP_GATES_PASS`.

## Header opt-ins
| header | opt-in | what |
|---|---|---|
| `engine/CEnvironmentSpellEffectInterface.h` | `FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS` | CRadialBlurParams() {}, CRadialBlurPositionParams() {} and its memberwise copy (FableWin 0x0246CC40 / 0x0246CE70 / 0x0246D380; Ego_d Environment_Spell_Effect_Interpolator.obj). An #ifdef / #else pair: the #else branch is HEAD's one-liners verbatim (S2_RBP-3) |
| same | `..._RADIALBLUR_INTERPOLATE` | the static __fastcall InterpolateRadialBlurParams / InterpolateRadialBlurPositionParams (Ego_r 0x008C4F90 / 0x008C5150, FableWin 0x02A57250 / 0x02A57460) |
| same | `..._SETRADIALBLURPARAMS` | both SetRadialBlurParams overloads (Ego_r 0x008C4AD0 / 0x008C4E00, FableWin 0x02A56BD0 / 0x02A56B30) |
| `engine/CIDrawEnvironmentScreenEffectParams.h` | `FABLE_RETAIL_CIDRAWENVIRONMENTRADIALBLURPARAMETERS_CTORS` | the empty default constructor (FableWin 0x0244D6B0) and the declared copy (FableWin 0x02A57720 = retail 0x00885A80). Line-neutral: the header ends in FABLE_STATIC_ASSERT |

## Rows
| row | change | proof |
|---|---|---|
| 0x008857E0 GetRenderFrameInterpolatedRadialBlurParameters | the four row-local global stand-ins (CBlurVector / CBlurColour / CBlurParams / CBlurPositionParams + a local CIDraw struct and class) go; the shared headers' records; the callees take `?InterpolateRadialBlurParams@CEnvironmentSpellEffectInterface@@SI?AUCRadialBlurParams@1@MABU21@0@Z` / `?InterpolateRadialBlurPositionParams@..@SI?AUCRadialBlurPositionParams@1@MABU21@0@Z` (were `..?AUCBlurParams@@MABU2@0@Z` / `..?AUCBlurPositionParams@@..`). Renamed from `CEnvironmentSpellEffectInterface_SetAsAlliedWithFaction_008857e0` (S2_RBP-4) | LEAFEQ 279 bytes, map 3 lines |
| 0x008853A0 SetRadialBlurParams (floats) | the row-local class model goes (SETRADIALBLURPARAMS) | OBJEQ_RENAME, 0 map lines |
| 0x008854A0 InterpolateRadialBlurParams | the local CRGBFloatColour / class model go (RADIALBLUR_CTORS, RADIALBLUR_INTERPOLATE, FABLE_RETAIL_CRGBFLOATCOLOUR for the colour operators) | LEAFEQ 470 bytes (S2_RBP-5) |
| 0x00885680 InterpolateRadialBlurPositionParams | the local enum / class model go | OBJEQ_RENAME, 0 map lines |
| 0x00885A80 CIDrawEnvironmentRadialBlurParameters copy | the local CRGBFloatColour / enum / struct go; the Leaf line names the full self | OBJEQ_RENAME, 0 map lines |

The tests are self-contained fixtures and do not change (0x008857E0's moves with its source). Tables: TABLE_CHANGES 2 replaces;
SELF_SYMBOLS 2 lines (0x008857E0 and 0x00885A80 take their full symbol in the leaf column); RESIDUAL_OK 2 (comments and fixtures).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources / tests, 0 gained warnings (every owner loses its SHARED_HEADER_AVAILABLE warning) |
| residual census | 0 (RESIDUAL_OK: comment / test-fixture text only) |
| regrade | 5 / 5 with test PASS (strict headers + strict leaf; 0x00885A80 MATCH) |
| header equivalence (4b) | 121 includers of 6 headers, 5 differ, all kit rows |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| 6b + new-self check | 0 clashes, 0 new selves |
| rename / leaf equality | OBJEQ_RENAME 3 / 3, LEAFEQ 2 / 2 |
| owner link (7b, with 0x006B42F0) | 0 LNK2005 |
| tracker | 2 moves == EXPECTED_MOVES |

## Findings (`FINDINGS.tsv`)
- S2_RBP-1: the record constructors are needed by the bytes (393 v 279 without them); the PDB evidence is FableWin + Ego_d.
- S2_RBP-2: 0x00885A80 may be the implicit copy's COMDAT; the kit keeps the declared model (same bytes, no 6b clash).
- S2_RBP-3: 4b reads whitespace-split text, so the opt-ins keep HEAD's one-liners in an #else branch; the draw header edit is line-neutral.
- S2_RBP-4: the SetAsAlliedWithFaction catalog name was propagated; the row is renamed.
- S2_RBP-5: 0x008854A0 differs from HEAD only in COMDAT order; LEAFEQ.
- S2_RBP-6: 0x006B8640's binding of 0x00884E90 still spells the record as a global (below 0x00840000; a follow-on).

## Landing
Independent of the other pending kits (S2_ENV, landed, touched the same header but not these lines).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_RBP \
      "land: the radial-blur records take their PDB constructors and five CEnvironmentSpellEffectInterface radial-blur rows move onto the shared headers (PLAN3 kit S2_RBP)" \
      "PLAN3 N2 S2_RBP: 2 header opt-in sets, 5 ports (OBJEQ 3, LEAFEQ 2), 2 tracker moves to agree_pdb, 2 table replaces, 1 row rename."
