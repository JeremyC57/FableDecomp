# Plan 3 kit S2_04: five screen-effect, spell-effect, AI-brain and script-interface rows take their PDB spellings in place (S2 rows 0x00881820..0x0088FE90)

Staged and gated; nothing landed. Fourth S2 sweep kit of PLAN3 N2, built with `naming_batch/respell_batch.py` and gated by the shared kit
gate (stub `land_check.sh`). No row below 0x00840000 is edited; no K02 / K02b / n13 address or row is touched. 5 landed rows change,
6 `reloc_bindings.tsv` lines (1 delete, 5 adds), 6 tracker moves. Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with
`KIT_S2_04_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 23 kit addresses + 1 binder self)
- **5 PASS, 7 HELD, 6 LEFT (STLport, N1), 5 NOT_ATTEMPTED (header_test_first)**; plus the binder self 0x008853A0, which moves with its
  0x00885070 line.
- respell_existing_model route: **5 / 18 = 28 %**; without the 6 STLport lines: **5 / 12 = 42 %** (S2_03 45 %, S2_02 55 %, S2_01 69 %).
- The 7 holds are nested types of two headered classes (CEnvironmentSpellEffectInterface, NScreenEffect::CScreenEffectPriorityStack)
  that the binder rows model as global structs: two header-port families, booked in T3_ADD.tsv.

## Changes (each proven by OBJEQ_RENAME against HEAD)
| row | was | now (Ego_r + FableWin) |
|---|---|---|
| 0x00881820 CScreenEffectPriorityStack::DeleteRadialBlurEntry | `(CRadialBlurEntry*, float)` | `(void* key, float)`; the key is cast back as the landed DeleteScreenFilterEntry 0x008818A0 does |
| 0x008853A0 CEnvironmentSpellEffectInterface::SetRadialBlurParams | self `(float, long, float, long, long, long, long)`, callee `(const C3DVector_008853a0&, long, ...)` | self `(float x6, bool)`, callee 0x00885070 `(const C3DVector&, float, const C3DVector&, float, float, float, bool)`; the shared C3DVector replaces the local stand-in |
| 0x0088B7A0 CAIBrain::SuspendableProcess | `QAE` on a row-local CAIBrain subclass of a renamed donor | the header's own `FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE` branch: private virtual (`EAE`) |
| 0x0088FC60 CGameScriptInterface::GiveHeroExpression | `QBE` | `virtual` (`UBE`); the model's pad shrinks by the vptr |
| 0x0088FE90 CGameScriptInterface::FastForwardTimeTo | `QBE` | `virtual` (`UBE`) |

Full `// Leaf:` lines on every row; the two rows that had no header comment (0x0088FC60, 0x0088FE90) get one.

`reloc_bindings.tsv`: delete `?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXABUC3DVector_008853a0@@J0JJJJ@Z` 0x00885070 (its only
binder, 0x008853A0, is respelt); add the PDB spellings at 0x00885070, 0x008853A0, 0x0088B7A0, 0x0088FC60 and 0x0088FE90, each bound by its row.

## Gates (`logs/land_check.log`, shared kit gate)
| gate | result |
|---|---|
| header policy | 5 staged sources, 0 gained warnings; all five are HDR_AS_HEAD rows |
| regrade | 5 / 5 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 5 / 5 |
| pk_all | 0 NEQ gained |
| vtgate2 | no object with a vftable |
| strong-definition pre-check | 0 clashes |
| owner link | 0 LNK2005 (HEAD 0), 0 gained |
| residual-binder census | 0. The one hit for 0x008853A0's old self is text: those rows (0x00885070, 0x00884E90, 0x00A70FF0, 0x00A71810, 0x006B8640) were compiled and none references the spelling (RESIDUAL_OK.tsv) |
| tracker | 6 moves, all in EXPECTED_MOVES.tsv: 0x00881820 / 0x00885070 split_fixable -> agree_pdb; 0x008853A0 agree_unverified -> agree_pdb; 0x0088B7A0 / 0x0088FC60 / 0x0088FE90 rtti_identified -> agree_pdb |

## Findings (`FINDINGS.tsv`)
S2_04-1 is a tools02 G2 gap: the build treated a HAND line for the owner's own self as a callee and wrote a table add with target `-`;
fixed by hand here. S2_04-2: the tracker moves selves the build did not predict (as S2_03-1). S2_04-3 / -4: the two nested-type
header-port families. S2_04-5: 0x0088B7A0 moves onto the shared header branch.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_04 \
      "land: five screen-effect, spell-effect, AI-brain and script-interface rows take their PDB spellings in place (PLAN3 kit S2_04)" \
      "PLAN3 N2 S2_04: objeq_rename 5 / 5, 0 LNK2005, 6 tracker moves, 1 table delete + 5 adds; 13 held / left, 5 header-first."
