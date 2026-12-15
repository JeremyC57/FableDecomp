# Plan 3 kit o08: 0x0089DF70's GetEvent copy is made object-identical to the respelt home 0x008AC7A0 (the S2_CST-6 regression), and two S2_TSE caller copies are booked as pick-any debt

Staged and gated; nothing landed. This is the coordinator's S2_CST-6 follow-up. Every landed S2_TSE self was screened for other landed
definitions of its name. One DIFFERENT copy links ahead of its home, so this kit ports that caller, and books the two copies that link
behind their homes.
- 1 landed row changes, at or above 0x00840000: 0x0089DF70 CGameScriptInterface::EntityGetShotStrikePos. Its self is unchanged.
- No shared header changes. There are no `reloc_bindings.tsv` changes and no tracker moves.
- T3_ADD adds 2 `pick-any debt (copy)` lines.
- No row below 0x00840000 is edited. No K02, K02b, n13 or K07 row is touched, and neither is 0x00560D00.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_O08_GATES_PASS` (`logs/land_check.log`).

## The screen (`logs/S2_TSE_SELF_COPIES.tsv`, `logs/LINKORDER.txt`)
| self | other landed definer | comdat_cmp | link order | action |
|---|---|---|---|---|
| 0x008AC7A0 GetEvent<CEventShotStruck, CEventFilter_None> | 0x0089DF70 | DIFFERENT (23 v 126 bytes, both selection 2) | **emitter first** (catalog 4312 v 39603) | port the caller (this kit) |
| 0x009223A0 GetPBestThing<CFilter_Bind3<IsNot, IsNot, HasScriptName>, ...> | 0x00922010 | DIFFERENT (140 v 153) | home first | T3 `pick-any debt (copy)` |
| 0x0093B640 GetPBestThing<CIsNearCampfireWithSpace, ...> | 0x0093AB70 | DIFFERENT (a filter relocation spelling) | home first | T3 `pick-any debt (copy)` |
| 0x0093F930, 0x00986D90 | 0x0093EF30, 0x00984F60 | IDENTICAL | - | - |
| 0x0094F890, 0x00953000, 0x00953090, 0x0095D920, 0x0096BB70, 0x00941450 | none | - | - | - |

Candidates: every reloc_bindings binder of each self, plus the 105 rows that name the method and the instance's filter class. All were compiled
at HEAD.

## Change
0x0089DF70 drops its row-local CTCEntityEvents model and its write-only GetEvent stand-in body. It takes three things instead:
- engine/CTCEntityEvents.h, flattened layout, with `FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL`;
- 0x008AC7A0's GetEvent body text;
- 0x008AC7A0's local event-list model.

The body is kept out of line as before (`auto_inline(off)` + `noinline`, as retail calls 0x008AC7A0).

| proof | result |
|---|---|
| the caller's GetEvent copy v the home's | comdat_cmp IDENTICAL |
| pk_all, caller object | that copy NEQ -> EQ against retail 0x008AC7A0; 0 NEQ gained |
| the caller's leaf | LEAFEQ PASS against HEAD (128 bytes, 2 relocations) |
| header policy | the SHARED_HEADER_AVAILABLE CTCEntityEvents warning is cleared, 0 gained. There are 5 notes for the mirrored local event classes (o08-4). |

The pair is not added to LINKORDER_BASELINE.tsv. With the kit's T3 lines, `shared_gates.py linkorder` over the queue reports 0 new pairs.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings, 5 notes |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename / leaf equality | LEAFEQ PASS (the self is unchanged) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| strong-definition pre-check | 0 clashes |
| owner link (7b) | 0 LNK2005, with the home 0x008AC7A0 as OWNER_DEFINER |
| tracker | 0 moves (EXPECTED_MOVES empty) |
| T3 | 2 lines added; linkorder 0 new |

## Findings (`FINDINGS.tsv`)
- o08-1: the screen.
- o08-2: the link order.
- o08-3: the port.
- o08-4: a rule note. The IDENTICAL copy needs the home's local event models. The alternative is a flattened-branch body opt-in in the header (needs a ruling).

## Landing
Independent of S2_CST and K07.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o08 \
      "land: 0x0089DF70's GetEvent copy becomes object-identical to the respelt home 0x008AC7A0, and two S2_TSE caller copies are booked as pick-any debt (PLAN3 kit o08)" \
      "PLAN3 N2 o08: 1 owner (LEAFEQ, copy IDENTICAL to the home), 0 tracker moves, no table change, 2 T3 pick-any debt lines; linkorder 0 new."
