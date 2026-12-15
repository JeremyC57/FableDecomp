# Plan 3 kit S2_CF3: the GetDef<CThingObjectDef> copy of CTCInventoryMap::ConstructLogbookList is booked as pick-any debt

Staged and gated; nothing landed. A T3-only kit: no row, header, table, catalog or tracker change. It applies the S2_CF2 answer (the round 8 advisor
ruling for inlined-caller pairs) to one of N1's seven reverse-join pairs: home 0x0042B040 GetDef<CThingObjectDef> v 0x00607330.

## Why debt (FINDINGS -1, -2)
- 0x00607330 (/O2) expands the call inline and emits a 116 B pick-any copy. The home is 98 B, size mode.
- **The home's shared text changes the leaf.** GETDEF_GLOBAL_BODY with REREAD and NF349's CTHINGOBJECTDEF_SIZE_BODY makes the copy IDENTICAL,
  but it changes the leaf (measured). A non-noinline size-mode specialization was not measured on this row.
- **The copy is the o05 case.** Its only referrer is its own `.debug$F` record (`logs/REFS_00607330.tsv`), and the pair is home-first
  (catalog positions 25270 v 56132).
- So T3_ADD books one `pick-any debt (copy)` line for `shared_gates.py linkorder` (emitter 00607330).

`logs/COPIES_BEFORE_AFTER.tsv`: the pair stays DIFFERENT, now booked as debt.

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- 0 rows; T3_PORT_QUEUE lines added 1; tracker 0 moves.
- `shared_gates.py linkorder` with the line: no BAD line for 0x0042B040 (the home links first); emitter-first pairs stay at 24.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S2_CF3_GATES_PASS`.

## Landing
Independent (T3 lines only).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CF3 \
      "docs: CTCInventoryMap::ConstructLogbookList's GetDef<CThingObjectDef> copy is booked as pick-any debt under the link-order gate, since the home's size-mode text would change its leaf (PLAN3 kit S2_CF3)" \
      "PLAN3 N2 S2_CF3: 1 T3 pick-any debt (copy) line (0x0042B040, emitter 0x00607330, .debug\$F-only referrer, home-first), 0 rows."
