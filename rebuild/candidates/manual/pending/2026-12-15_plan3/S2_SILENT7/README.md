# Plan 3 kit S2_SILENT7: the seven caller copies S2_SELFIX left silent now equal their homes

Staged and gated; nothing landed. The fix-at-once item booked in T3 ("silent since 91e8ee42be"): the seven pick-any DIFFERENT caller copies of
S2_SELFIX-5, which a pick-any home no longer rejects at link time.
- 1 shared header changes: `engine/CThunderBattleDef.h` gains the add-only FABLE_RETAIL_CTHUNDERBATTLEDEF_TYPENAME_INLINE (4b: 4 includers, only the 2 kit rows differ).
- 7 landed rows change (all at or above 0x00840000), sources only; selves and graded bytes unchanged (LEAFEQ 7 / 7). No table, catalog or tracker change.
- Gated on origin/FullDecomp with tools02f (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SILENT7_GATES_PASS`.

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
| home | callers | cause | fix | after |
|---|---|---|---|---|
| 0x008C33E0 GetSubDef<CJackOfBladesBattleDef> | 0x008C12D0, 0x008C1600, 0x008C2550, 0x00973DC0 | StatGetTypeName called out of line | existing `..._TYPENAME_PASS26` opt-in | IDENTICAL x4 |
| 0x008E3240 GetSubDef<CThunderBattleDef> | 0x008DD7E0, 0x00909070 | the same | new `CTHUNDERBATTLEDEF_TYPENAME_INLINE` | IDENTICAL x2 |
| 0x008CBFF0 GetSubDef<CSummonerDef> | 0x008CB250 | public GetPDefFromGlobalIndex + another body shape | the home's text, in place | IDENTICAL |

## Gates
regrade 7 / 7 RELOCATION_MATCH with test PASS (strict leaf); 4b as above; LEAFEQ 7 / 7; pk_all 0 NEQ gained; 6b 0 clashes; owner link (7b, with the
3 homes) 0 LNK2005 on both sides; tracker 0 moves. FINDINGS -5 records the two item-2 leftovers (0x008CB940, 0x0096C2E0) for family (c).

## Landing
Lands any time after S2_SELFIX (already landed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SILENT7 \
      "fix: the seven GetSubDef caller copies S2_SELFIX left silent now equal their homes, JackOfBlades and Thunder through inline StatGetTypeName opt-ins (PLAN3 kit S2_SILENT7)" \
      "PLAN3 N2 S2_SILENT7: 7 caller copies DIFFERENT -> IDENTICAL, 1 add-only header opt-in, LEAFEQ 7 / 7, 0 moves."
