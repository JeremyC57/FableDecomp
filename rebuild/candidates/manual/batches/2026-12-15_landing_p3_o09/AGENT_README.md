# Plan 3 kit o09: the two S2_TSE caller ports. 0x009223A0 and 0x0093B640 (and the same-TU 0x00922320) become Option S thin rows of their callers' units, so no landed object keeps a second body under their names

Staged and gated; nothing landed. It follows o08's route 1 (the o08-4 ruling: same PDB object, so an Option S thin row of the caller's unit).
- 4 landed rows change, all at or above 0x00840000:
  - 0x00922010 CAIStateGroup_MinionWalkToMarker::Update, the unit (three existing nested opt-ins);
  - 0x00922320 and 0x009223A0, its thin rows;
  - 0x0093B640, a thin row of the unchanged 0x0093AB70 CAIStateGroup_BanditSitRoundCampfire::GetPNearCampfire.
- The selves are unchanged. No shared header changes.
- `reloc_bindings.tsv`: 1 add (the PDB spelling of the filter 0x00939A50, witness 0x0093B640).
- 1 tracker move: 0x00939A50 split_unknown -> split_fixable.
- No T3 lines are added. o08's two `pick-any debt (copy)` lines are cleared, and the coordinator strikes them (o09-6).
- No row below 0x00840000 is edited. No K02, K02b, n13 or K07 row is touched, and neither is 0x00560D00.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_O09_GATES_PASS` (`logs/land_check.log`).

## Object truth (`logs/PDB_OBJECTS.tsv`)
| object (Ego_r.pdb and FableWin.pdb) | functions |
|---|---|
| ai_state_group_follow_thing.obj | MinionFollowThing::Update 0x00921990, MinionWalkToMarker::Update 0x00922010, GetPBestThing<CThingFilter_HasScriptName, CThingCompare_Nearest, CThing> 0x00922320, GetPBestThing<CFilter_Bind3<IsNot, IsNot, HasScriptName>, CThingCompare_Nearest, CThing> 0x009223A0 |
| ai_state_group_bandit_sit_round_campfire.obj | BanditSitRoundCampfire::GetPNearCampfire 0x0093AB70, GetPBestThing<CIsNearCampfireWithSpace, CThingCompare_Nearest, CThingObject> 0x0093B640 |

## Change
| row | was | now |
|---|---|---|
| 0x00922010 | header bodies without the null test, the IsAlive scan test or the EGOD GetAllThings body | `FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD`, `_BESTTHING_BODY_NULLTEST`, `FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE`: the three nested opt-ins the same-TU row 0x00921990 carries (o09-2) |
| 0x00922320 | a row-local CThing / list model with its own body | `#include` of the 0x00922010 unit (OPTION_S.tsv) |
| 0x009223A0 | a row-local CThing / list / filter model with its own body | `#include` of the 0x00922010 unit |
| 0x0093B640 | a row-local model; its filter call spelt `??RCIsNearCampfireWithSpace@@QBE_NPBVCThing@@@Z` | `#include` of the 0x0093AB70 unit; the call is the PDB `??RCIsNearCampfireWithSpace@@QBE_NABVCThingObject@@@Z` (o09-4) |

## Copies (`logs/O09_COPIES.tsv`, comdat_cmp)
| symbol | HEAD | kit |
|---|---|---|
| 0x00922320 self, home v the 0x00922010 unit | DIFFERENT (124 v 111) | one object (thin row); equal to 0x00921990's copy |
| 0x009223A0 self, home v the unit | DIFFERENT (153 v 140) | one object (thin row) |
| 0x0093B640 self, home v the 0x0093AB70 unit | DIFFERENT (filter relocation spelling) | one object (thin row) |
| GetAllThings<CThing, vector, HasScriptName> (0x005ED860), the unit v 0x00921990 | DIFFERENT (126 v 140) | IDENTICAL |
| CThing::IsIncludedInThingScans (0x0048BC40), the unit v 0x00921990 | DIFFERENT (27 v 36) | IDENTICAL |

- pk_all on the unit: the 4 HEAD NEQ copies (0x00922320, 0x009223A0, 0x005ED860, 0x0048BC40) read EQ.
- The unit's filter copy is EQ against 0x00939A50.

**Interim rule S2_CST-2.** For each kit self, the definers are:
- 0x00922010's self: none.
- 0x00922320's self: the unit and 0x00921990, IDENTICAL (census binders 0x00921990 / 0x00922010).
- 0x009223A0's self: the unit only.
- 0x0093B640's self: its parent unit 0x0093AB70 only.

So OWNER_DEFINERS.txt lists 0x00921990 alone. The Option S parent 0x0093AB70 is deliberately absent from FILES, OWNERS and OWNER_DEFINERS: step 7b would link it beside its own thin row, one translation unit twice, which gives false duplicate strong definitions.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 4 staged sources, 0 gained warnings, 0 notes |
| regrade | 4 / 4 with test PASS (strict headers + strict leaf; the homes' tests on the unit objects) |
| leaf equality (7d) | 4 / 4 PASS: 0x00922010 651 bytes, 0x00922320 124, 0x009223A0 153, 0x0093B640 137 (with 1 callee pair) |
| pk_all | 0 NEQ gained |
| vtgate2 | 4 OK |
| strong-definition pre-check | 0 clashes |
| owner link (7b) | 0 LNK2005 gained (with 0x00921990) |
| residual census | 0 |
| tracker | 1 move == EXPECTED_MOVES (0x00939A50 split_unknown -> split_fixable) |
| linkorder | `shared_gates.py linkorder` 0 new pairs; the two o08 pairs are gone once their T3 lines are struck |

## Findings (`FINDINGS.tsv`)
| id | subject |
|---|---|
| o09-1 | object truth |
| o09-2 | the three opt-ins and the cleared NEQ copies |
| o09-3 | 0x00922320 |
| o09-4 | the filter spelling, and 0x00939A50's own third spelling (next: with the SitRoundCampfire held rows) |
| o09-5 | the GetAllThings HEAD debt at 0x005EBFA0 / 0x008A8570, not touched |
| o09-6 | o08's T3 lines to strike |

## Landing
Lands after o08, which is already on origin. It is independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o09 \
      "land: the two S2_TSE caller ports: 0x009223A0, 0x00922320 and 0x0093B640 become Option S thin rows of their callers' units, both PDBs' objects, and the 0x00922010 unit takes its same-TU sibling's three opt-ins (PLAN3 kit o09)" \
      "PLAN3 N2 o09: 1 unit + 3 thin rows (LEAFEQ 4 / 4), 1 tracker move, 1 table add, 4 pk NEQ copies cleared; strike o08's two T3 pick-any debt lines."
