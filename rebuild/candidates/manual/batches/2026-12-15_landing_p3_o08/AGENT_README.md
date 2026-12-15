# Plan 3 kit o08: 0x008AC7A0 GetEvent<CEventShotStruck> becomes an Option S thin row of its only caller 0x0089DF70's unit, so no landed object keeps a second body under that name (the S2_CST-6 regression); two S2_TSE caller copies are booked as pick-any debt

Staged and gated; nothing landed. This kit replaces the first o08 build, which mirrored the home's models in the caller. It follows the
advisor's o08-4 ruling, route 1 (same PDB object).
- 2 landed rows change, both at or above 0x00840000:
  - 0x0089DF70 CGameScriptInterface::EntityGetShotStrikePos, the unit;
  - 0x008AC7A0, now its thin row.
- The selves are unchanged. No shared header changes. There are no `reloc_bindings.tsv` changes and no tracker moves.
- T3_ADD adds 2 `pick-any debt (copy)` lines.
- No row below 0x00840000 is edited. No K02, K02b, n13 or K07 row is touched, and neither is 0x00560D00.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_O08_GATES_PASS` (`logs/land_check.log`).

## The screen (`logs/S2_TSE_SELF_COPIES.tsv`, `logs/LINKORDER.txt`)
| self | other landed definer | comdat_cmp | link order | action |
|---|---|---|---|---|
| 0x008AC7A0 GetEvent<CEventShotStruck, CEventFilter_None> | 0x0089DF70 | DIFFERENT (23 v 126 bytes, both selection 2) | **emitter first** (catalog 4312 v 39603) | one unit (this kit) |
| 0x009223A0 GetPBestThing<CFilter_Bind3<IsNot, IsNot, HasScriptName>, ...> | 0x00922010 | DIFFERENT (140 v 153) | home first | T3 debt line; caller port next |
| 0x0093B640 GetPBestThing<CIsNearCampfireWithSpace, ...> | 0x0093AB70 | DIFFERENT (a filter relocation spelling) | home first | T3 debt line; caller port next |
| 0x0093F930, 0x00986D90 | 0x0093EF30, 0x00984F60 | IDENTICAL | - | - |
| 0x0094F890, 0x00953000, 0x00953090, 0x0095D920, 0x0096BB70, 0x00941450 | none | - | - | - |

## Change (o08-3)
Ego_r.pdb and FableWin.pdb both list GetEvent<CEventShotStruck, CEventFilter_None> and EntityGetShotStrikePos in
`game_script_interface_actions.obj` (`logs/PDB_OBJECTS.tsv`). The two rows therefore become one unit, as with 0x00968040:

| row | was | now |
|---|---|---|
| 0x008AC7A0 | the GetEvent body over a local event-list model (explicit instantiation) | `#include "../src/compiled/00/89/CGameScriptInterface_EntityGetShotStrikePos_0089df70.cpp"`, Option S thin row (OPTION_S.tsv) |
| 0x0089DF70 | a row-local CTCEntityEvents model with a 23-byte write-only GetEvent stand-in | engine/CTCEntityEvents.h (flattened, `FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL`) plus the event-list model and body moved from 0x008AC7A0, kept out of line (`auto_inline(off)` + `noinline`: a landed device, o08-4) |

| proof | result |
|---|---|
| 0x0089DF70 leaf v HEAD | LEAFEQ PASS (128 bytes, 2 relocations) |
| 0x008AC7A0 leaf (the unit's copy) v HEAD | LEAFEQ PASS (126 bytes, 2 relocations) |
| regrade, the home's test on the unit object | 3 / 3 MATCH or RELOCATION_MATCH with test PASS |
| owner link | 0 LNK2005, no other definer |
| pk_all | 0 NEQ gained; the unit's GetEvent copy is EQ against retail 0x008AC7A0 |

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings. 5 notes: the event-list model classes, moved from 0x008AC7A0. The CTCEntityEvents warning of 0x0089DF70 is cleared. |
| regrade | 3 / 3 with test PASS (strict headers + strict leaf) |
| leaf equality (7d) | 2 / 2 PASS |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| strong-definition pre-check | 0 clashes |
| owner link (7b) | 0 LNK2005 (HEAD 0) |
| tracker | 0 moves (EXPECTED_MOVES empty) |
| T3 | 2 lines added; `shared_gates.py linkorder` 0 new pairs |

## Findings (`FINDINGS.tsv`)
- o08-1: the screen.
- o08-2: the link order.
- o08-3: the unit.
- o08-4: the inline control and the moved models.

## Landing
Independent of S2_CST and K07. The S2_CST T3 line "landed debt (S2_TSE)" is informational and superseded here.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o08 \
      "land: 0x008AC7A0 GetEvent<CEventShotStruck> becomes an Option S thin row of its caller 0x0089DF70's unit, both PDBs' object, and two S2_TSE caller copies are booked as pick-any debt (PLAN3 kit o08)" \
      "PLAN3 N2 o08: 1 unit + 1 thin row (LEAFEQ 2 / 2), 0 tracker moves, no table change, 2 T3 pick-any debt lines; linkorder 0 new."
