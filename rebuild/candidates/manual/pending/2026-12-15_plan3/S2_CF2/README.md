# Plan 3 kit S2_CF2: the two GetDef copies of CEngine::Initialise are booked as pick-any debt under the link-order gate

Staged and gated; nothing landed. A T3-only kit: no row, header, table, catalog or tracker change. It closes the 0x00B26360 question of S2_CF1
under the round 8 advisor ruling.

## The pairs
0x00B26360 CEngine::Initialise (/O2) emits pick-any copies (113 B) of two homes:
- GetDef<CEngineDef> 0x00430096 (101 B, size mode);
- GetDef<CEnvironmentDef> 0x00451354 (101 B, size mode).

The binder census missed both pairs, because the leaf expands both calls inline. Round 8's full-definer census found them.

## The routes the ruling sets, in order
1. **A shared-header opt-in with the homes' text: fails** (FINDINGS -1). The tried block and its measurement are kept in `logs/TRIED_OPTIN.*`.
   - The block is add-only in CDefinitionManager.h: inline specializations with the PASS22 / PASS27 statements and REREAD, between the size
     pragmas.
   - The leaf changes from 5174 to 5021 bytes, because VC7.1 expands the size-mode specializations in place of the /O2 body.
2. **The o05 case: applies** (FINDINGS -3).
   - Each copy is referenced only by its own `.debug$F` record (`logs/REFS_00b26360.tsv`).
   - Both pairs are home-first in catalog order.
   - So T3_ADD books two `pick-any debt (copy)` lines that `shared_gates.py linkorder` reads (emitter 00b26360).
3. **Row-local scaffolding is not needed.** FINDINGS -2 records the measured form for the record.

`logs/COPIES_BEFORE_AFTER.tsv`: both pairs stay DIFFERENT, now booked as debt.

## T3
- Add the two debt lines (T3_ADD.tsv).
- With S2_CF1, strike S2_K002's `0x00430096 open copy defect (pick-any)` line. Its listed pair 0x0042E204 is fixed by S2_CF1, and the census's
  0x00B26360 is booked here.

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- 0 rows; T3_PORT_QUEUE lines added 2; tracker 0 moves.
- `shared_gates.py linkorder` over the queue with the two lines: 182 -> 184 debt lines, and the pairs with the emitter linked first stay at 24
  (neither 0x00430096 nor 0x00451354 is among them: both homes link first).
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S2_CF2_GATES_PASS`.

## Landing
After S2_CF1 (or independently; it adds T3 lines only).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CF2 \
      "docs: CEngine::Initialise's two GetDef copies are booked as pick-any debt under the link-order gate, since the owners' size-mode text would change its leaf (PLAN3 kit S2_CF2)" \
      "PLAN3 N2 S2_CF2: 2 T3 pick-any debt (copy) lines (0x00430096 / 0x00451354, emitter 0x00B26360, .debug\$F-only referrers, home-first), 0 rows; strike S2_K002 0x00430096 with S2_CF1."
