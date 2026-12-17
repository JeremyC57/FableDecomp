# Agent B (PLAN4 round 11, final round of the session): state at the pause (2026-12-17 ~01:30)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Round-11 work: `$S/p4b/r7fix11/`.
Earlier notes: PAUSE_STATE_round10.md .. _round1. Worktree `$S/wt_p4b11` removed. Round-11 scripts: gate11.sh / dry11.sh / reset11.sh /
commit11.sh / dry_check11.sh. They use wt_p4b11; copy them for the next worktree name.

## Committed this round
- **P4B_R7FIX**, c0df13849d (origin FullDecomp), `pending/2026-12-15_plan3/P4B_R7FIX/`.
  - Gated at 634f282f4c: `KIT_P4B_R7FIX_GATES_PASS`. EXPECTED_MOVES 0 (dry run and gate step 8 both 0). Reported to the coordinator.
  - Rows: 99 OBJEQ. They are 74 header emitters (11 control rows with an empty map), the 4 Option S thin rows of 0x004B5500
    (OPTION_S.tsv) and 22 local rows: the H-18 minus 0x00991350, plus 005b18aa, 005b18d7, 00580b2f and 005cbf72.
  - 2 linking tests (0098e7d0, 0098e770) and 8 `// Flags:` comment fixes.
  - Table: 37 deletes, 38 adds; 30 self_symbols / Leaf respells.
  - T3_ADD: 3 lines (22 local-only rows; find / _M_find; 005b3167 QBE).
  - Not landed yet: the coordinator queues it alone after the census.

## Lessons (measured)
- The round-10 table dry run did not cover the local rows; the respell_batch build and dry run of the built kit do.
  - A coupled-target check is needed: every binder of each respelt (X, T), and T's own self, must be in the kit.
  - That check found 00580b2f and 005cbf72. The snippet is in this conversation's r7fix11 flow; to redo it, use census_pairs.binders over HAND.tsv.
- Stock respell_batch `_flagstrip` stops on `// Flags: none` (1,421 landed rows) and on duplicated catalog flags.
  - Lane copy: `r7fix11/rb/respell_batch_b.py`; diff in the kit's logs.
  - c32book's flags step reads an empty `// Flags:` across the newline. Fix such lines to `// Flags: /O2 /Oy`.
- Do not use `git stash` in a lane worktree: the stash list is shared (another lane's `k6o_edits` lives there). Use a patch file.
- Row-local models with an incomplete value type need a minimal completion before the typed node converts to its base:
  `vector` (as STLport's `_Vector_base` members), `CPendingObjectSortKey` (4 bytes) and a missing `_Rb_tree_node`.

## Exact next steps
1. **P4B_R7FIX2.** Only on a tip that has R7FIX's `land:` commit (`git log --grep P4B_R7FIX origin/FullDecomp`).
   - Rows:
     - the 22 local-only node-base rows (`r7fix11/local_only22.txt`);
     - the 11 waiting rows (ports in `$S/p4b/stl4`, round-9 notes);
     - the 3 pair thunks 0x01229B40, 0x0122AD00, 0x0122AD20.
   - Flow, as in R7FIX:
     1. `python3 $S/p4b/r7fix11/local_edit.py FILES`, then `local_fix2.py FILES`, then the hand completions; compile with
        `$S/p4b/r7fix/time5.py` (HEAD objects from a clean tree via a patch, not stash).
     2. `OWNERS=list python3 $S/p4b/r7fix11/pair_syms.py` to get the HAND lines (edit its R path to a new dir), then the coupled-target check.
     3. Build with `r7fix11/build11.sh` (point it at a new dir and kit list), then `dry11.sh`, then `gate11.sh`.
   - Watch these:
     - 0x0057FED6 / 0x005D84F2 are already multi-spelled by identical-code folding: claim no move there.
     - The 009e5360 test has its own `_Base_ptr` model. It compiles alone; tidy it only if its row joins.
2. **0x006F5C10 truth-fix kit (STL-R2)**, then the C6 leftovers (C6-R2): 2 LEAFEQ failures, 7 non-emitters (one T3 class line),
   10 compile failures, 18 undrafted. All as in the round-9 / round-10 notes.
3. **Open questions for the coordinator:**
   - the Flags-reader tools fix (respell_batch `_flagstrip` plus c32book's regex);
   - whether 005b3167's QBE -> ABE access respell goes into R7FIX2.
