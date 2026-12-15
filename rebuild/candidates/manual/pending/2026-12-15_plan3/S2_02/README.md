# Plan 3 kit S2_02: six constructor rows take their PDB self signatures in place (S2 row range 0x008503F0..0x0085ECF0)

Staged and gated; nothing landed. This is the second S2 sweep kit of PLAN3 N2. It covers the in-place respells of `kits/S2_02.tsv` that
pass; no row below 0x00840000 is edited. 6 landed rows change, with no table change and 6 tracker moves (split_fixable -> agree_pdb). Gated by
`land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`); a passing run ends with `ADV_S2_02_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 23 items)
- **6 PASS, 5 HELD, 12 not attempted** (all on the header_test_first route, which needs a header round before any respell).
- respell_existing_model route: **6 / 11 = 55 %** (S2_01: 9 / 13 plain respells). Whole kit: 6 / 23 = 26 %.
- The 12 header_test_first items are the next tranche once header rounds are queued.

## Changes (each proven by OBJEQ_RENAME v HEAD, 1 map line: the row's own self)
| row | was | now (the table already binds it here from callers) |
|---|---|---|
| 0x00851700 CVirtualKeyboard ctor | `PAUCComponent@@` (a global struct stand-in) | `PAVCComponent@NUISystem@@`: `namespace NUISystem { class CComponent; }` |
| 0x00852D10 CScriptModuleGoToLookAt ctor | `const CThing*` | `const CThing&`; the member takes `&thing` |
| 0x00852D90 CScriptModuleTransitionBetweenPoints ctor | `const CThing*` | `const CThing&` |
| 0x00854610 CCreatureAction_SpiritHitResponse ctor | `(CThingCreatureBase*, const C3DVector*)` | `(CThingCreatureBase&, const C3DVector&)` |
| 0x00855B50 CCreatureAction_BlockRespond ctor | `(CThingCreatureBase*, CThingCreatureBase*, long)` | references |
| 0x00855BE0 CCreatureAction_StartBlocking ctor | `(CThingCreatureBase*)` | `(CThingCreatureBase&)` |

Each row gets its full `// Leaf:` line, and `SELF_SYMBOLS.tsv` replaces its self_symbols line. RENAMED.tsv feeds the old selves to the census.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade | 6 / 6 RELOCATION_MATCH with test PASS (strict leaf; all six are `HDR_AS_HEAD.txt` rows). They gain 0 and lose 0 warnings against a HEAD run of the same verifier (`logs/HDR_AS_HEAD_warnings_*.txt`) |
| rename equality | OBJEQ_RENAME PASS 6 / 6 |
| pk_all | 0 NEQ gained |
| vtgate2 | 5 objects, 5 OK |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0. Six RESIDUAL_OK lines, each proven by object truth: the hit rows were compiled and none references the old spelling; the hits were text in comments, local models and model-only tests |
| tracker | 6 moves split_fixable -> agree_pdb, all in EXPECTED_MOVES.tsv |

## Booked (`T3_ADD.tsv`)
- 0x00CDDB10: make the ??_G a catalog-order link keeps match the graded body (kit o05 finding o05-1).
- 0x00D3E2E0 / 0x00DB5330: the strong-v-strong CTimer LNK2005 seen in kit o05's owner link.

## Findings (`FINDINGS.tsv`)
S2_02-1..4 are the held items. S2_02-5: prefix leaf lines fail strict leaf after a respell. S2_02-6: the census grep hits are text, cleared by object truth.

## Landing
Independent of the other kits; it touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_02 \
      "land: six camera-module, keyboard and creature-action constructors take their PDB self signatures in place (plan 3 kit S2_02)" \
      "PLAN3 N2 S2_02: objeq_rename 6 / 6, 0 LNK2005, 6 tracker moves; 5 held, 12 header-first items queued."
