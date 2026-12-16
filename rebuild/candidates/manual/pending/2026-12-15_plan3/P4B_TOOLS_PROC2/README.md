# P4B_TOOLS_PROC2: gate step 4p also measures and appends a kit's EINIT_THUNKS.tsv lines

This is a tools kit (PLAN4, agent B). It follows the coordinator's thunk-route decision of 2026-12-16: build this, not a structural tracker rule. The coordinator applies it in an idle gap.

- **Tracker moves:** 0 (dump diff 1). There is no tracker change: `naming_status.py` is not touched.
- **What it unblocks:** P4B_EP7, the 17 pairs with 51 moves. Every thin thunk closes through an `einit_thunks.tsv` line that the gate measured.

## Why: the gap, and the correction to P4B_TOOLS_PROC's diff 3

An anonymous-namespace static's Option S thin thunk compiles the initializer's TU under its own file name, so its object spells the static with its own `?A0x` hash.

That spelling cannot get a table line beside the initializer's:
- `apply_table.py`'s `look()` matches a spelling modulo the hash (tools02f);
- so an `add` at the datum is rejected as `dup`.

With its stand-in spelling deleted, the thin thunk binds no datum (`ds` is empty). naming_status then closes it only through `anch_th`, which needs an `einit_thunks.tsv` line (R505-6, plus TOOLS_PROC's owner rule: the owner's datum is agree_proc). No gate step wrote such lines.

**Correction to P4B_TOOLS_PROC (applied as 40f2a809a0).**
- Its diff 3 (51 moves) staged, per pair, a table add of the thin thunk's measured spelling at the datum (`stage_pairs.py`). `apply_table` cannot make that add, so **the 17 thunk moves in that diff were not reachable through any landing path**.
- Without the add, the same staged state gives the 17 datums and 17 initializers, but 16 thunks go `split_unknown -> standin`, because they join the shared `_$E2` self spelling and no rule closes them (diff 3p below; agent B's EP7 dry run at 40f2a809a0 showed the same).
- Two statements in TOOLS_PROC's README are superseded:
  - "The thunk closes through its own measured table binding of the datum";
  - "TABLE_CHANGES: ... Add each thin thunk's own datum spelling, witnessed by the thunk".
- The thunk closes through an `einit_thunks.tsv` line measured by step 4p (this kit). TABLE_CHANGES carries only the 16 stand-in deletes.
- SClockTurnAnim is the one exception: its thunk already witnesses an anonymous variant at its datum, which the table keeps modulo the hash, so it closes through that binding. Its einit_thunks line is still written; it is consistent and harmless.
- The diff-3 fixture is redone here (`stage_pairs2.py`): no table adds, and the lines are appended by step 4p itself.

An observation, not used: an apply_table `replace` (`old -> new` at the same target) does not run the `dup` check. It could swap a thunk's stand-in for its own hash variant beside the initializer's. That would sidestep the one-witness-per-pair guard, so this kit does not use it.

## What it does

| Patch | File | What |
|---|---|---|
| `patches/01_einit_proc_anchor_thunks.patch` | `coordinator/kit/einit_proc_anchor.py` | reads the kit's `EINIT_THUNKS.tsv` too; measures each line; writes `OUT/EINIT_THUNKS.txt`; appends to `rebuild/oracles/einit_thunks.tsv` |
| `patches/02_land_check_step4p_thunks.patch` | `coordinator/kit/land_check.sh` | step 4p's comment and stop message only. Same call, same place (after 4 and 4w, before 8). No new helper. |

Both `git apply --check` clean at 5ac9ddab16 (and at 1a027af192).

### The line (`EINIT_THUNKS.tsv`, the oracle's columns `row  thunk  row_sha1  note`)

`row` is the initializer and `thunk` is its thin `_$E2` row. Each line is measured, never taken as asserted:

| # | Check | Stop message (prefix) |
|---|---|---|
| T1 | The row is **P-anchored**: either a P line of this kit that passed step 4p in this run, or a P line already in `einit_anchors.tsv` that passes `proc_anchor_line` and `proc_anchor_datum` now (the tracker's own checks before it honours `anch_th`). An I-anchored row is not P-anchored. | `not P-anchored: ...` / `its kit P line fails` |
| T2 | The row is in OUT/rows.txt. Its step-4 object's `_$E1` has exactly one relocation target for `_$E2` (pk_all `target_of` over retail's bytes at the row), and that target is the line's thunk. | `... resolves to X, not the line's thunk Y` |
| T3 | The thunk is a **kit row**: in OUT/rows.txt (ROWS.txt or OWNERS.tsv) with its source staged in FILES.tsv, so the kit makes it the thin row, and not the row itself. `OPTION_S.tsv` names the row as its parent. Its source is one `#include "../src/compiled/<the row's Source>"` and nothing else, comments aside (the tracker's thin-thunk form). Its own step-4 object defines `_$E2`. | `the thunk is not a kit row` / `OPTION_S.tsv does not name ...` / `... not one #include ...` |
| T4 | `row_sha1` equals `naming_status.row_sha1` of the initializer now. | `row_sha1 ... != the initializer's now` |
| T5 | **Add-only**, keyed on the row and on the thunk against every oracle line, the 29 NF502 / NF503 lines included. An identical line is skipped. The same (row, thunk) with a new row_sha1 is a refresh, allowed only when the kit changes the initializer's files (the rule 4p and 4w apply). Any other line for that row or that thunk stops, and so does a row or thunk that appears twice in the kit. | `rewrite: ...` / `refresh of a line ...` / `duplicate row` / `duplicate thunk` |

**One write.** Both kit files are measured in full before either oracle is written. One failing line in either file stops the run with `nothing written (both oracles unchanged)`. A landing never appends the P lines of a kit whose thunk lines fail.

**Edge cases.**
- A kit with only `EINIT_THUNKS.tsv` works when its P lines are already in the oracle.
- A kit with neither file is a no-op.
- A header that differs from the oracle's stops.

**Refresh, said rather than decided silently.** A kit that changes an initializer's files must carry both refreshes: the P line (4p) and the thunk line (T5). The gate does not force the thunk refresh. A stale thunk line is ignored by the tracker, so the thunk falls back to standin and step 8 stops on the unexpected move.

## Results

### Fast test: `test_p4b_tools_proc2.sh WT [OUT]` (`logs/test_p4b_tools_proc2.log`): **P4B_TOOLS_PROC2_TEST_PASS** at 5ac9ddab16 (28 checks), about 95 s

| # | Check | Result |
|---|---|---|
| S1..S3 | Both files parse. The patches touch only `einit_proc_anchor.py` and `land_check.sh` (naming_status.py unchanged). Step 4p sits after 4 and 4w and before 8, with one call and no new helper. | PASS |
| D1 | Dump diff 1, tracker before and after the patch: 0 records and 0 output-file lines differ. | PASS |
| A1, A2 | `lines.py` gives the 17 P lines at the tip. 17 pairs are staged as a pair kit stages them: thin thunks, 16 stand-in deletes, 13 descriptive retirements, 34 compiled objects, no table add. | PASS |
| B0 | An anchors-only kit adds 17 P lines and leaves einit_thunks.tsv untouched. Its measured thunk column feeds the EINIT_THUNKS lines (`EXPECTED_THUNK_LINES.tsv`). | PASS |
| B1 | Positive: 17 P lines and 17 EINIT_THUNKS lines are measured and appended, and nothing is removed. | PASS |
| B2 | Rerun: 17 + 17 already present, both oracles unchanged. | PASS |
| B3 | Thunk-only kit, with the P lines already in the oracle and re-checked now: 17 added, the same oracle as B1. | PASS |
| B4 | Neither file: no-op. | PASS |
| C1 | **Wrong thunk address** (real: SClockTurnAnim's line names CLOCKWISE_90's staged thunk 0x01229A40; the relocation says 0x01229A00). | stop |
| C2, C2b | **Thunk not a kit row**: FILES.tsv does not stage it; or it is not in rows.txt. | stop |
| C3a, C3b | **Not Option S / no include**: no OPTION_S line; or the thunk is still the stand-in (real: the tip's text of 0x01229A50, compiled). | stop |
| C4 | **row_sha1 mismatch.** | stop |
| C5a, C5b | **Initializer not P-anchored**: its P line is in neither the kit nor the oracle; or an I-anchored initializer (real: 0x0121A2DC, compiled as an owner, with its NF502 line). | stop |
| C6a..C6c | **Rewrite of an existing line** (after B1): another note; a row and a thunk already in the oracle (thunk = NF502's 0x01228AF1); a row_sha1 change. | stop |
| C7a, C7b | **Duplicate**: the same line twice; one thunk under two rows. | stop |
| C8 | A header that is not the oracle's. | stop |
| C9 | **One write**: 17 passing P lines and one failing thunk line; einit_anchors.tsv is not written either. | PASS |
| D3 | Dump diff 3 (below). | PASS |
| D3p | The same staged state with the P lines only. | PASS (shows the gap) |

Every C case stops for its own reason, which is printed, and leaves both oracles byte-identical.

### The full naming_status dump diffs (`recdiff.py`, every record field and every output file; `logs/dump_*.txt`)

| Diff | State | Records changed | Moves |
|---|---|---:|---:|
| 1 | patch only | **0** | 0; no output file differs |
| 3 | staged pairs + step 4p's own lines (17 P + 17 EINIT_THUNKS) | **51 = EXPECTED_MOVES_17.tsv exactly** | 17 datums -> agree_proc (16 from split_unknown, SClockTurnAnim from agree_unverified); 17 initializers standin -> agree_std; **17 thunks split_unknown -> agree_std** |
| 3p | the same staged state, P lines only (what TOOLS_PROC alone reaches) | 51 | datums and initializers as in diff 3; thunks: **16 -> standin**, SClockTurnAnim's -> agree_std. 35 done, not 51. |

Beyond the 51, the only change is a derived count, which `recdiff.py` counts apart. 65 still-open atexit rows show `shared name (192 addresses)` -> `(209 addresses)`, because the 17 thin thunks join the shared `_$E2` self spelling. Their status, tier and spellings are unchanged.

Diff 3 by row: `logs/dump_diff3.txt`. The rows are the 17 of TOOLS_PROC's README table: GUI_FONT_NAME, EASY_KEY, WEAPON_TITLE_STRING, SClockTurnAnim, CLOCKWISE_90, ANTI_CLOCKWISE_90, CLOCKWISE_180, ANTI_CLOCKWISE_180, DEFAULT_SLEEP_ANIM_NAME, PICK_UP_ANIM_NAME_LEVEL1 and _LEVEL2, PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL1 and _LEVEL2, NAME_OF_BITCHIN_BOWL, OPEN_BRACKET, CLOSE_BRACKET, SEPARATOR. Each has 3 moves.

### The real replay: P4B_EP7 through the full gate on a PROC2-patched worktree (`logs/replay_P4B_EP7_proc2.log`)

The staged P4B_EP7 kit was gated on its own worktree at 5ac9ddab16 with these two patches applied. The kit has:
- the 17 thin thunks as owners;
- 16 stand-in deletes and 13 descriptive retirements;
- the 17 EINIT_ANCHORS lines;
- 17 EINIT_THUNKS lines (`row  thunk  row_sha1(init)`).

Its EXPECTED_MOVES (51) comes from the tracker dry run: `dry_check5.sh`, a lane copy that appends the kit's oracle lines before the tracker.

Step 4p printed `einit proc anchors: 17 added` and `einit thunks: 17 added`. Result: **KIT_P4B_EP7_GATES_PASS** in 182 s.
- Step 7b, the owner link (34 new owner objects): LNK2005 / LNK1169 lines 0.
- Step 8: `moves 51 expected 51`; addresses that gain a spelling outside EXPECTED_MOVES: 0.

This is the real-path proof the coordinator asked for: the 17 thunk moves are reachable through a gate and a landing.

## Files

- **Patches:** `patches/01..02`.
- **Test and fixture:** `test_p4b_tools_proc2.sh`, `stage_pairs2.py` (it replaces TOOLS_PROC's `stage_pairs.py` for this purpose), `recdiff.py` (TOOLS_PROC's, unchanged).
- **Expected data:** `EXPECTED_MOVES_17.tsv` (address, from, to, row) and `EXPECTED_THUNK_LINES.tsv` (the 17 lines step 4p measured; the same at 1a027af192 and 5ac9ddab16).
- **Logs** (`logs/`): the test log, dump diffs 1 / 3 / 3p, the fixture log, step 4p's positive rerun (`gate4p_positive_rerun.log`), and the EP7 replay.
- **Nothing else:** no rows, table lines, oracle lines or T3 lines; no RENAME map.
