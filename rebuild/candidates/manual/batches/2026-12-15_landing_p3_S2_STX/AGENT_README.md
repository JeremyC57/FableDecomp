# Plan 3 kit S2_STX: four straddle selves take their PDB spellings with their binders in other kits (TrollThrowProjectile, SetUserVertexShaderConstant, MoveToSeatAndSitDown, DatabaseCopy)

Staged and gated; nothing landed. N2 round 11. These are four `S_straddle.tsv` B6a lines whose owner rows sit in two S2 kits (KIT_LINES.tsv).
Each self is respelt together with its one remaining wrong binder. Built with `naming_batch/respell_batch.py` and gated by the shared kit gate (stub `land_check.sh`).
- 8 landed rows change, all at or above 0x00840000. No test changes.
- There are 4 `reloc_bindings.tsv` deletes (the stand-in spellings, no binder left; the PDB spellings are already in the table) and 4 tracker moves.
- No header, catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 01607709c7 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_STX_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb / FableWin.pdb; each PDB spelling already has a landed binder)
| address | self row / other binder | was | now |
|---|---|---|---|
| 0x008C7400 CCreatureAction_TrollThrowProjectile ctor | 0x008C7400 / 0x0094DC40 ThrowRocks | `(CThingCreatureBase*, CThing*)` | `(CThingCreatureBase&, CThingCreatureBase&)`, as 0x00907E00 binds it |
| 0x00989B50 CShaderRenderManager::SetUserVertexShaderConstant | 0x00989B50 / 0x00B63010 RenderBaseBand | `(long, const C4DVector*)` / `(unsigned long, const C4DVector*)` | `(unsigned long, const CRGBFloatColour&)` (forward-declared), as 9 landed binders bind it |
| 0x009387C0 CAIStateGroup_UsesSeat::MoveToSeatAndSitDown | 0x009387C0 / 0x0094B740 CAIStateGroup_SitInPub::Update | `QAE_NJ` | `IAE_NW4EMovementType@@` (protected, MS forward enum), as 0x0090F740 / 0x00945BD0 bind it. The callee MoveToSeat 0x009385F0 keeps its HEAD spelling (no PDB evidence for it in the census) |
| 0x00B22530 NParticleEngine::CPSCSplineBase::DatabaseCopy | 0x00B22530 / 0x00B1AFC0 CPSCSpline::DatabaseCopy | `QAEXPBVCPSCBase@2@` | `UAEXABVCPSCBase@2@` (virtual, by reference), as 0x00B05EA0 binds it |

The rows pass the same pointers as before, so bytes and relocations are unchanged (OBJEQ_RENAME, 1 map line per row). Each edited row carries a
`Name fix (PLAN3 S2_STX ...)` note; the selves' `// Leaf:` lines are their full PDB spellings.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 8 staged sources, 0 gained warnings |
| regrade | 8 / 8 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 8 / 8 |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained (4 NEQ copies the owners' HEAD objects also have); 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 1 object with a vftable, OK |
| 6b | 0 clashes, 0 HEAD debt; no selection change; new-self check: 41 candidate objects read (13 compiled), none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 4 moves = EXPECTED_MOVES, all split_fixable -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: each of the 4 addresses goes from 2 binder spellings to 1 (the PDB one) and closes. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## T3
- Fixes no T3 line. Adds 1 (T3_ADD.tsv): 0x00AF08D0, taken out after a 6b CLASH with 0x00AEE560's pick-any inline copy (S2_STX-2).
- Not attempted, see FINDINGS: 0x00BBBDB0 (S2_STX-3), 0x009FC5C0 (S2_STX-4).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_STX \
      "land: four straddle selves take their PDB spellings with their binders in other kits (PLAN3 kit S2_STX)" \
      "PLAN3 N2 S2_STX: objeq_rename 8 / 8, 0 LNK2005, 4 tracker moves, 4 table deletes, 1 T3 line; no header."
