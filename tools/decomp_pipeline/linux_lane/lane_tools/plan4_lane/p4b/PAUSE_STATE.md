# Agent B (PLAN4 round 4): state at the pause (2026-12-16, context)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round3.md, _round2, _round1.
Worktree `$S/wt_p4b4` removed at the pause. Scripts for round 4: `commit4.sh` (wt_p4b4; trailered merge message on a reject). gate3/dry3/reset3
hard-code wt_p4b3: copy them to *4 with W=$S/wt_p4b4 before gating.

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| 7c2e1fe493 (merge fc150d920c) | P4B_TOOLS_PROC (agree_proc, step 4p, lines.py, fast test, 3 dump diffs) | 0 | APPLIED by the coordinator as 40f2a809a0 (test PASS there) |
| (message) | R7 probe compiled (rc=0): `r7/probe/probe4.cpp`, `PROBE_NOTES.md` | 0 | 7 of 29 exact; kinds agree; 0x00781670 / 0x00B2E630 to check |

## Open: P4B_EP7 (the 17 pairs, 51 moves) is BLOCKED on a tools gap (message sent to the coordinator, answer pending)
- apply_table (tools02f) rejects a hash-variant add at the same target as `dup`, so a thin thunk cannot get its own datum line; it closes only
  through anch_th = an einit_thunks.tsv line, and no gate step adds einit_thunks lines. Dry run at 40f2a809a0 of the staged kit: 51 moves, but
  16 thunks -> standin (SClockTurnAnim's thunk -> agree_std; inits -> agree_std; datums -> agree_proc). The TOOLS_PROC diff-3 fixture staged
  table adds apply_table cannot make (my error; said so to the coordinator).
- Proposed P4B_TOOLS_PROC2: step 4p also measures + appends kit EINIT_THUNKS.tsv (`row thunk row_sha1 note`): row P-anchored (kit or oracle);
  the init's step-4 `_$E1` -> `_$E2` relocation resolves to the thunk; the thunk is a kit row + Option S thin row including the init's file;
  row_sha1 = row_sha1(init); add-only. No tracker change (anch_th branch for P owners exists). Redo the test's diff-3 fixture with
  einit_thunks lines instead of table adds. Alternative asked: a structural tracker rule. WAIT for the ruling.
- Then EP7: kit staged at `kits/P4B_EP7` (ep_build7.py + post7.py in `ep7/`; SCREEN7 / PRECHECK7 / ep7_17.txt; DESCRIPTIVE 13 deletes,
  EINIT_ANCHORS 17 lines = lines.py at 40f2a809a0, TABLE_CHANGES 16 stand-in deletes only). Add EINIT_THUNKS.tsv (17 lines: init, thunk,
  row_sha1(init)) once TOOLS_PROC2 is applied; dry run (EXPECTED_MOVES from it, expect 51 with every thunk agree_std), gate, README, commit.
  Rerun ep_build7 + post7 at the gating tip if the tip moved (rows' text / row_sha1).

## Next after EP7 (unchanged order)
3. P4B_STL1 on `r7/stl1_29.txt` + the 3 hub deletes (probe done; check 0x00781670 and 0x00B2E630 by hand first).
4. Leftover pair kit (see PAUSE_STATE_round3.md item 4). 5. P4B_DN1 (exceptions = the R10 proven list).
