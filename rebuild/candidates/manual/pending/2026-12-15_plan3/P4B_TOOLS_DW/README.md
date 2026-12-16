# P4B_TOOLS_DW: gate step 4w measures and applies a kit's datum witness lines

Tools kit (PLAN4 wave 1, agent B), from the coordinator's ruling R1b (advisor, option (c)). The coordinator applies it in an idle gap.
Tracker moves: **0** (tools kit). It is a precondition of P4B_EP0 and P4B_EP1 landing with 3 moves per initializer / atexit pair.

## Why

naming_status closes a `_$E` row (R498-2) when every datum it binds is agree_pdb, and reads "binds" from reloc_bindings.tsv. That table keeps
one witness per (symbol, target), and for a pool (1) pair the witness of the datum is the initializer row. So once a stand-in atexit thunk
row becomes an Option S thin row of the initializer (ruling R1), its `_$E2` shows no bound datum and stays open: the tracker dry run of
P4B_EP0 at 5bb661c791 moves each thunk split_unknown -> standin, not agree_std (`logs/dry_EP0_without_witnesses.txt`). The landed
precedents (0x01228AF1, NF503 t1 / t2, NF504 tp) closed this with a `rebuild/oracles/datum_witnesses.tsv` line per thin thunk row (R501-1),
but they landed through the old nf5xx landings; the shared gate had no step that adds such a line. A dry run that staged the oracle file
directly proved the line format closes the thunk (`logs/dry_EP0_oracle_staged_format_proof.txt`: 3 moves per pair). That staging was a
measurement only and is not a landing path (ruling R1b).

## Why not ORACLE_EDITS.tsv

As the ruling asks, the existing mechanism was read first. `ORACLE_EDITS.tsv` (land_check step 1c) is not a generic oracle edit: it edits
one field (`name`, `length` or `bytes`) of an existing `rebuild/oracles/auto-re-candidates.tsv` line, with the old value checked, and runs
at step 1c, before any object or table change exists. A witness line is a new line in another table, and its checks need step 4's objects
and step 3's tables. So this kit adds one kit file with the oracle's own columns, applied at a new step 4w. `$S/landq2.sh` (read, not
edited) only queues kits into `coordinator/c32/land_followon.sh`, which runs the kit's `land_check.sh` in the shared tree and then
`fin.sh` (`git add -A rebuild docs tools`). TABLE_CHANGES (step 3), ORACLE_EDITS (1c) and T3_ADD (8b) reach the landing commit the same way;
**no landing-script change is needed**, and on a stop land_followon restores `rebuild/oracles` (its TOUCH list).

| Patch | File | What |
|---|---|---|
| `patches/01_land_check_step4w.patch` | `coordinator/kit/land_check.sh` | step 4w after 4b (objects and tables exist), before 5 and long before 8; `datum_witness.py` added to the helper check |
| `patches/02_datum_witness.patch` | `coordinator/kit/datum_witness.py` (new) | the measurement and the add |

Both `git apply --check` clean at aed8497b2d.

## What step 4w checks (each line of the kit's `DATUM_WITNESSES.tsv`: `row datum_target symbol row_sha1 note`)

1. The row is a kit row or owner, and an Option S thin row: the kit's `OPTION_S.tsv` names its parent, and the row's source `#include`s the
   parent's file. `naming_status.row_sha1` (thin file plus its included files, R503-6), recomputed in the gated tree, equals the line's.
2. Measured, not asserted: the row's own step-4 object (`OUT/lv/<aa>/<bb>/<addr>/<addr>.obj`) defines `_$E2`, and that function has a
   relocation to `symbol` whose retail target (reloc_identity's formula, `pk_all.target_of`, over retail's bytes at the row's address) is
   `datum_target`.
3. `symbol` is the table's name at `datum_target` after TABLE_CHANGES: every reloc_bindings line at that target spells it.
4. Add-only. A line with the same (row, datum_target) already in the oracle may only be a refresh (same symbol, new row_sha1), and only
   when the kit's FILES.tsv changes the row's file or a file it includes. An identical line is skipped and counted. Nothing is removed.
5. The lines are written at step 4w, before step 8, so EXPECTED_MOVES reads 3 moves per pair, and the landing commits the same lines.

Any failure stops the gate ("datum witnesses (DATUM_WITNESS.txt): a line the objects or tables do not bear out"). A kit without the file is
a no-op ("datum witnesses: none").

## Results

### Fast test at the tip: `test_p4b_tools_dw.sh WT KITDIR [OUT]` (`logs/test_p4b_tools_dw.log`): P4B_TOOLS_DW_TEST_PASS

Run at aed8497b2d on P4B_EP0's kit folder (5 pairs). The test applies the patches, puts the kit's files in the tree, compiles each owner
where step 4 leaves its object, runs `datum_witness.py`, and resets the tree at the end.

| # | Check | Result |
|---|---|---|
| - | both files parse; step 4w sits after steps 3 and 4 and before step 8 | PASS |
| - | landing path: land_followon runs this land_check.sh in the tree, then fin.sh (`git add -A rebuild`); a stop restores rebuild/oracles | PASS |
| 1 | before TABLE_CHANGES the stand-in spelling still names each datum: stop, oracle untouched (check 3 on a real state) | PASS |
| 2 | the kit's 5 real lines: measured and added, nothing removed | PASS |
| 3 | rerun: 5 already present, oracle unchanged | PASS |
| 4 | a wrong row_sha1: stop | PASS |
| 5 | a wrong datum_target: stop (the `_$E2` relocation resolves to the real datum) | PASS |
| 6 | no OPTION_S line: stop | PASS |
| 7 | a row that is not a kit row: stop | PASS |
| 8 | a rewrite of an existing oracle line (0x01219F00) whose row the kit does not change: stop | PASS |
| 9 | a duplicate kit line: stop | PASS |
| 10 | no DATUM_WITNESSES.tsv: no-op | PASS |

### The real gate with the patch overlaid (`replay/replay_dw.sh`, `logs/replay_P4B_EP0_with_witnesses.log`): KIT_P4B_EP0_GATES_PASS

At aed8497b2d, with the patched `land_check.sh` and `datum_witness.py` overlaid (committed locally in the detached replay checkout, never
pushed): step 4w "5 added, 0 refreshed, 0 already present"; step 8 **moves 15 expected 15** (per pair: datum split_fixable -> agree_pdb,
initializer standin -> agree_std, thunk split_unknown -> agree_std). The gated tree's datum_witnesses.tsv diff (5 added lines) is in the log:
it is what fin.sh commits at landing. Step 4w took 1 s.

For comparison, P4B_EP0 without witness lines through the unpatched gate (`logs/gate_P4B_EP0_without_witnesses.log`, 5bb661c791):
GATES_PASS with 15 moves, but the 5 thunks only reach standin. Per ruling R1b that 2-move form is not landed.

## Note for the queue

datum_witnesses.tsv is appended at its end, like T3_PORT_QUEUE.tsv; two kits that both append and land without a fetch in between would
conflict at fin.sh's merge (mergefix stops). The serial queue fetches before each landing, so this needs no change now.

## Files

- `patches/01_land_check_step4w.patch`, `patches/02_datum_witness.patch`.
- `test_p4b_tools_dw.sh`, `replay/replay_dw.sh`.
- `logs/`: the fast test, the replay with witnesses (and its DATUM_WITNESS.txt), the EP0 gate without witnesses, the two dry runs.
- No rows, tables or T3 lines; RENAME empty.
