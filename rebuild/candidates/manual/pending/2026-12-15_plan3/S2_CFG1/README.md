# Plan 3 kit S2_CFG1: twelve /O2 GetDef caller copies take their homes' re-reading SetDynamicCast

Staged and gated; nothing landed. Work item 4 of the N2 round 8 brief (the pairs a binder census misses) and the "+8 B" pick-any pairs of round 8's
full-definer census.
- 10 landed rows change, sources only (GetDef / GetSubDef family claim; none is in `excl10.txt`):
  0x004083E0, 0x004084B0, 0x00408500, 0x00408550, 0x004085A0, 0x00664D40, 0x0082D2D0, 0x00859660, 0x008BC1A0, 0x00869020. (0x00859EF0 is held, FINDINGS -6.)
- No shared header, table, catalog or tracker change (0 moves). Tests are untouched.

## The change (FINDINGS -1, -2)
- Each row adds `#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`, the release-build SetDynamicCast that engine/CDefPointer.h proves on
  the home 0x00410890. The homes expand it, and these /O2 TUs expanded the Assign form instead.
- 0x00869020 also drops its same-TU GetDef(long, ...) template for GETDEF_GLOBAL_BODY with NF349's CThingObjectDef size body, as S2_TBD1
  did.
- Leaves are unchanged: regrade under strict leaf, LEAFEQ, and comdats.py against the HEAD objects. Only the GetDef copies and the unreferenced
  inline CDefPointer copies change.

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
12 pairs go DIFFERENT -> IDENTICAL, all home-first. The census is round 8's full-definer census, at the tip.
| home | copies |
|---|---|
| 0x00410890 GetDef<CConfigOptionsDefaultsDef> | 0x004083E0, 0x004084B0, 0x00408500, 0x00408550, 0x004085A0 (four of N1's reverse-join pairs) |
| 0x00669640 / 0x00669770 GetDef<CCombatTypeDef> (index / name overloads) | 0x00664D40 |
| 0x004AB840 GetDef<CThingBuildingDef> | 0x0082D2D0 |
| 0x0085ABB0 GetDef<CMeleeCombatKnockdownEffects> | 0x00859660 (0x00859EF0 held) |
| 0x0079BD80 GetDef<CBrainDef> | 0x008BC1A0 |
| 0x00817B40 GetDef<CArmourDef> | 0x00869020 |
| 0x0042B040 GetDef<CThingObjectDef> | 0x00869020 (one of N1's pairs) |

0x00869020's strong GetSubDef copy (home 0x0057FF92) stays DIFFERENT, for item 6.

## T3 (S2_K002 open-copy lines)
- Strike 0x00410890, 0x004AB840 and 0x00669770: every listed pick-any pair is fixed. 0x0085ABB0 stays (0x00859EF0 held).
- Strike 0x00669640 and 0x0079BD80 too: their listed pick-any pair is fixed. Each keeps one strong copy (0x007363A0, 0x0079ACC0) for the item 6
  caller ports.
- 0x0042B040 stays open (other copies remain).

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- header policy 0 gained warnings; regrade 10 / 10 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- LEAFEQ 10 / 10;
- pk_all 0 NEQ gained (the first run caught 0x00859EF0, now held);
- 6b 0 clashes, 0 selection changes;
- owner link 7b (10 rows + 18 definers): LNK2005 lines 47 -> 45, 0 symbols gained;
- tracker 0 moves.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S2_CFG1_GATES_PASS`.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CFG1 \
      "fix: twelve GetDef caller copies in /O2 units expand their homes' re-reading SetDynamicCast, so every one is its home's body (PLAN3 kit S2_CFG1)" \
      "PLAN3 N2 S2_CFG1: 12 pick-any copies DIFFERENT -> IDENTICAL over 8 GetDef homes (REREAD opt-in in 10 rows, 0x00869020 also on GETDEF_GLOBAL_BODY + NF349), 0 moves; strike 5 S2_K002 T3 lines."
