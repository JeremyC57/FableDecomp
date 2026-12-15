# Plan 3 kit S2_07: thirteen creature-action and creature-mode rows take their PDB spellings in place (S2 rows 0x008B8110..0x008BD7F0)

Staged and gated; nothing landed. PLAN3 N2 sweep kit S2_07, built with `naming_batch/respell_batch.py` and gated by the shared kit gate
(stub `land_check.sh`).
- 13 landed rows change; 2 `reloc_bindings.tsv` lines (1 delete, 1 add); 14 tracker moves.
- No row below 0x00840000 is edited, and no K02 / K02b / n13 address or row is touched.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_07_GATES_PASS` (`logs/land_check.log`).

This kit also carries **`FAMILY_RANK.tsv`**, the replan the coordinator asked for (advisor ruling "rank by yield"). It counts the open S2
lines each header-port family and each cheap shape would unblock, and the includers of each header. Result: the cross-range shape sweep
(virtual letter, pointer -> reference) comes first as kit SW1, then CThingSearchTools / CTCEntityEvents, then Clone, then the small families.

## Rate (PILOT.tsv, 20 kit addresses)
- **14 PASS, 2 HELD, 4 NOT_ATTEMPTED (header_test_first).**
- respell_existing_model route: **14 / 16 = 88 %**. The two holds are the Clone family (FAMILY_RANK rank 4).

## Changes (each proven by OBJEQ_RENAME against HEAD; Ego_r + FableWin spellings)
| rows | was | now |
|---|---|---|
| 0x008B8110 GoUnderground, 0x008BCE10 / 0x008BCE50 FinishFireballSpell, 0x008BD0B0 BeingForcePushed, 0x008BD170 / 0x008BD2E0 BuildUp{DivineWrath,UnholyPower}Spell, 0x008BD1C0 / 0x008BD330 Release{DivineWrath,UnholyPower}Spell, 0x008BD220 / 0x008BD390 ReleaseAndLoop{DivineWrath,UnholyPower}Spell | constructors taking `CThingCreatureBase*` (and `CThing*`) | references; the landed callees keep their spellings (`&owner`, `&target`) |
| 0x008BCFB0 CCreatureAction_TeleportOut ctor | `(CThingCreatureBase*, CThing*, const C3DVector&, bool)` | `(CThingCreatureBase&, CThing&, C3DVector&, bool)` (the PDB vector is non-const) |
| 0x008B95A0 CCreatureAction_CastWillTurncoatSpell::PerformAction | `QAE` | `virtual` (`UAE`); the local CCombatActionBase model's data-word vptr becomes a declared virtual (same layout) |
| 0x008BD7F0 CModeChargeForcePush ctor | global struct, `(CThing*, bool)` | `NCreatureMode::CModeChargeForcePush` (RTTI .?AVCModeChargeForcePush@NCreatureMode@@), `(CThing&, bool)`; its vftable 0x01268328 and placeholder slot move with it (3 map lines) |

`reloc_bindings.tsv`:
- delete `??_7CModeChargeForcePush@@6B@` 0x01268328: its only binder is respelt, and 0x00741730 already binds the NCreatureMode spelling;
- add the PDB self of 0x008B95A0.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 13 staged sources, 0 gained warnings |
| regrade | 13 / 13 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 13 / 13 |
| pk_all | 0 NEQ gained |
| vtgate2 | 13 objects: 12 OK, 1 as recorded in VT_ACCEPT.tsv (0x008BD7F0: the RTTI name reveals the vftable debt the stand-in name hid, as S2_01's 0x00848DB0; expected `logs/vt_008bd7f0.expected`, HEAD `logs/vthead_008bd7f0.txt`) |
| strong-definition pre-check | 0 clashes; 1 HEAD debt (0x008BD7F0's pick-any CAnimFilterOfGroup constructor v the strong 0x0073E8F0, unchanged from HEAD) |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0 |
| tracker | 14 moves, all in EXPECTED_MOVES: 12 split_fixable -> agree_pdb (11 constructors + the vftable 0x01268328), 0x008BD7F0 split_fixable -> agree_pdb, 0x008B95A0 rtti_identified -> agree_pdb |

## Findings (`FINDINGS.tsv`)
- S2_07-1: the constructor run is the cheapest S2 shape so far.
- S2_07-2: the vftable rename is clean.
- S2_07-3: the Clone family, booked in T3.
- S2_07-4: the G2 prediction / `-` target gap, fixed by hand.
- S2_07-5: the vtgate2 debt recorded.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_07 \
      "land: thirteen creature-action and creature-mode rows take their PDB spellings in place (PLAN3 kit S2_07)" \
      "PLAN3 N2 S2_07: objeq_rename 13 / 13, 0 LNK2005, 14 tracker moves, 1 table delete + 1 add; 2 held (Clone), 4 header-first. FAMILY_RANK.tsv: the replan."
