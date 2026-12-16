# P4B_TOOLS_PROC: the agree_proc status and gate step 4p (einit_anchors `P` lines)

This is a tools kit (PLAN4, agent B). It follows ruling R10 and the design the coordinator approved on 2026-12-16. The coordinator applies it in an idle gap.
Tracker moves: **0** (dump diff 1 below). It is a precondition for the 17-pair kit (step 2 of agent B's order), which lands the lines with 51 moves.

## Why

R10 accepts this as two-PDB evidence for a static's name X: a `dynamic initializer for 'X'` proc in both PDBs, at the same object and ordinal, with an order-only placement (the row's own name withheld).

The existing einit_anchors mechanism (NF502 / R505-6) only closes C-style file statics (`_X`, which have no table datum). It never fires for an anonymous-namespace static, for three reasons:
- the static has table lines, so `ds` is not empty;
- its symbol carries a per-TU `?A0x<hash>` that differs in every object;
- retail's hashes are not the PDBs' hashes, so no hash can be asserted.

R10 asked for:
- a measured status counted apart, like ONE_PDB;
- lines that a script regenerates;
- a gate that re-checks each line.

## What it does

| Patch | File | What |
|---|---|---|
| `patches/01_naming_status_agree_proc.patch` | `tools/decomp_pipeline/naming_status.py` | shared checks `proc_anchor_line` / `proc_anchor_datum` (plus `anon_strip`, `datum_key`, `init_procs`); `P` lines; status agree_proc; R498-2 extension; `AGREE_PROC.tsv`; SUMMARY row |
| `patches/02_land_check_step4p.patch` | `coordinator/kit/land_check.sh` | step 4p after 4w, before 8; the helper is added to the helper check |
| `patches/03_einit_proc_anchor.patch` | `coordinator/kit/einit_proc_anchor.py` (new) | the gate measurement and the add-only append |
| `patches/04_einit_proc_lines.patch` | `coordinator/einit_proc/` (new): `lines.py`, `place.py`, `p3_pool.tsv`, `dp_anchors.tsv` | the line generator and its frozen inputs |

All four `git apply --check` clean at 53f79e4811.

### The line (`rebuild/oracles/einit_anchors.tsv`, same columns, kind `P`)

The columns are `row  P  egor_object  X  fablewin_object  datum_symbol  row_sha1  basis`.

datum_symbol is the static's mangled data symbol with the hash stripped, for example `?EASY_KEY@?A0x@@3VCCharString@@A`. No hash is stored, compared or asserted.

The old `I` lines and `anchor_witness.py` (which only reads `I` lines) are unchanged.

### naming_status

**`proc_anchor_line`** checks the line. The checks run in this order, and the first failing one is reported:
1. the kind is P;
2. the row is landed;
3. datum_symbol is a mangled data symbol with an `?A0x@` scope and no hash;
4. its hash-stripped source name (anchor502 `key_of`) equals X;
5. in Ego_r, X has exactly one initializer proc, in exactly one object, and that object is the line's;
6. the proc is in the anonymous namespace;
7. checks 5 and 6 hold in FableWin too;
8. both objects have the same basename;
9. row_sha1 matches the row's text now.

**`proc_anchor_datum`** checks the datum:
- the row binds exactly one datum (from the table);
- some spelling there is datum_symbol modulo the hash;
- every spelling there is.

**Fail-closed.** The datum takes **agree_proc** only from agree_unverified. If a descriptive_names line is still present, the datum stays agree_descriptive and nothing moves (test D3), so the kit that adds the line must retire it (R10 (4)). There is one anchor per datum.

**R498-2.** agree_proc counts as agree_pdb only in two places:
- for the datum's own anchored initializer;
- for that initializer's Option S thin `_$E2` thunk. Its source is one `#include` of the initializer's file and nothing else; an einit_thunks `anch_th` line is accepted too.

The thunk closes through its own measured table binding of the datum (the thin row's object spells the static with its own hash), never through datum_witnesses. A thunk with no datum closes through `anch_th` only when its owner's datum is agree_proc. No other `_$E` row gets the benefit.

**Counting** (coordinator, 2026-12-16): agree_proc is **done**, like a one-PDB name.
- SUMMARY has its own `agree_proc` row, and the done total reads `agree_pdb + agree_std + agree_proc`.
- `AGREE_PROC.tsv`, beside `ONE_PDB.tsv`, lists `address  initializer_row  X  egor_object  fablewin_object  symbol_hash_stripped`.

No other tool reads tracker statuses (grep: `agree_descriptive` appears only in naming_status.py). `land_check.py` and `defcheck.py` read agree_pdb and agree_std only.

### Gate step 4p (`einit_proc_anchor.py KIT OUT`, the kit file `EINIT_ANCHORS.tsv`)

Each line is measured:
1. **The shared line check.** The row must be a kit row or owner (OUT/rows.txt), so step 4 compiled it.
2. **The row's step-4 object.**
   - It defines `_$E1`.
   - Every data relocation of `_$E1` is datum_symbol modulo the hash, and they all resolve (`pk_all.target_of` over retail's bytes) to one datum address.
   - The object defines that static exactly once.
   - The `_$E2` relocation gives the thunk address, which is printed.
3. **The tables after step 3.** `proc_anchor_datum` holds, at the same address as the relocation.
4. **The descriptive line.** No descriptive_names line remains at the datum after the kit's DESCRIPTIVE.tsv.
5. **Add-only.** An identical line is skipped. A row_sha1 refresh is allowed only for a row whose files the kit changes. A kit line of another kind stops, and so does a header that differs from the oracle's.

Any failure stops: "einit proc anchors (EINIT_PROC.txt): a line the objects or tables do not bear out". A kit without the file is a no-op. land_followon runs this land_check in the shared tree and fin.sh commits rebuild/, so the lines land exactly as TABLE_CHANGES, T3_ADD and step 4w's lines do. **No landing-script change is needed.**

### The generator (`einit_proc/lines.py OUT [--all]`, run from the tree root)

1. `place.py` is agent B's round-3 `p3_identity.py`, unchanged apart from its docstring. It runs with WITHHOLD=1 (pinned by order only, never by the row's own name).
2. It runs again with the PROVEN rows added as anchors, until the set stops changing. At 53f79e4811: pass 1 gives 32, pass 2 gives 32.
3. Filter: PROVEN, order_only, anonymous scope, X unique in both PDB lists, and X equal to the hash-stripped name the initializer binds in reloc_bindings now.
4. One line per row, with row_sha1 computed now. Each line goes through the same `proc_anchor_line` check.

The frozen inputs are:
- `p3_pool.tsv`: the 197 pool (3) rows of the round-2 screen;
- `dp_anchors.tsv`: anchor502's DP with every pool (3) key removed (round 3, `out_excl/ANCHORS.tsv`).

Output at the tip: **17 lines**, byte-equal to `EXPECTED_LINES.tsv`. They are the 17 rows that R10's rerun proved (`logs/lines_LINES.log`, which with `--all` also lists the 15 proven rows the filter drops and why).

## Results (all at 53f79e4811)

### Fast test: `test_p4b_tools_proc.sh WT [OUT]` (`logs/test_p4b_tools_proc.log`): **P4B_TOOLS_PROC_TEST_PASS**, 73 s

| # | Check | Result |
|---|---|---|
| - | every file parses; step 4p sits after 3, 4 and 4w and before 8; the helper is listed | PASS |
| A | shared checks (`test_predicate.py`). The positive is the SClockTurnAnim line. Each negative changes **one** condition and is rejected for that condition, with the reason printed: sha mismatch; hash-stripped name differs; hash not stripped; no anonymous scope; kind I; not landed; wrong Ego_r object; **X in two objects** (synthetic second object, and the real REACTION_MANAGER_DEF_INSTANTIATION_NAME in 33 objects); **basename mismatch** (synthetic: FableWin object renamed, the line follows); proc not anonymous (synthetic); **another spelling at the address** (real: EASY_KEY at the tip, plus a synthetic stand-in at SClockTurnAnim) | PASS |
| B | `lines.py` regenerates the 17 lines byte-equal | PASS |
| C1 | step 4p on the compiled 0x0121ED40: `_$E1` -> 0x013BAD3C, thunk 0x01229A00, table, no descriptive line; 1 added, nothing removed | PASS |
| C2..C11 | rerun is idempotent; a rewrite of an existing line stops; EASY_KEY (real) stops on the stand-in spelling; a descriptive line left at the datum stops; not a kit row; wrong row_sha1; kind I; wrong header; duplicate line; no file = no-op | PASS |
| D1..D3 | the tracker: dump diffs 1 and 2 below; fail-closed (with a descriptive line at the datum, neither the datum nor its initializer moves) | PASS |
| E1, E2 | dump diff 3 below, and the same staged state without the patch | PASS |

### The full naming_status dump diffs (`recdiff.py`: every record field, plus every output file; `logs/dump_*.txt`)

| Diff | State | Records changed | Moves |
|---|---|---:|---:|
| 1 | patch only | **0** | 0. Files: AGREE_PROC.tsv header, SUMMARY's agree_proc row (0) and done label |
| 2 | patch + the 17 lines on the unchanged tip | 2 | SClockTurnAnim: datum 0x013BAD3C agree_unverified -> agree_proc, initializer 0x0121ED40 standin -> agree_std. The other 16 datums still carry the thunk rows' stand-in spelling, so the rule does not fire. |
| 3 | patch + the staged pair-kit state | **51 = EXPECTED_MOVES_17.tsv exactly** | per row: datum -> agree_proc, initializer standin -> agree_std, thunk split_unknown -> agree_std |
| 3n | the same staged state, tracker WITHOUT the patch | 33 | thunks -> standin (shared `_$E2`), datums -> agree_unverified, initializers stay standin: nothing done |

Diff 3 by row (moves in their own column; `logs/dump_diff3.txt`):

| Row (X) | Initializer | Thunk | Datum | Moves |
|---|---|---|---|---:|
| GUI_FONT_NAME | 0121a330 | 01228b20 | 013b8788 | 3 |
| EASY_KEY | 0121a790 | 01228eb0 | 013b8af8 | 3 |
| WEAPON_TITLE_STRING | 0121ab94 | 01228ff7 | 013b8bb4 | 3 |
| SClockTurnAnim | 0121ed40 | 01229a00 | 013bad3c | 3 |
| CLOCKWISE_90 | 0121ed90 | 01229a40 | 013bad5c | 3 |
| ANTI_CLOCKWISE_90 | 0121edb0 | 01229a50 | 013bad60 | 3 |
| CLOCKWISE_180 | 0121edd0 | 01229a60 | 013bad64 | 3 |
| ANTI_CLOCKWISE_180 | 0121edf0 | 01229a70 | 013bad68 | 3 |
| DEFAULT_SLEEP_ANIM_NAME | 0121f760 | 0122a1d0 | 013bafd4 | 3 |
| PICK_UP_ANIM_NAME_LEVEL1 | 01221c20 | 0122a3f0 | 013bb71c | 3 |
| PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL1 | 01221c40 | 0122a400 | 013bb720 | 3 |
| PICK_UP_ANIM_NAME_LEVEL2 | 01221c60 | 0122a410 | 013bb724 | 3 |
| PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2 | 01221c80 | 0122a420 | 013bb728 | 3 |
| NAME_OF_BITCHIN_BOWL | 01221ca0 | 0122a430 | 013bb72c | 3 |
| OPEN_BRACKET | 012241d0 | 0122a8d0 | 013caa48 | 3 |
| CLOSE_BRACKET | 012241f0 | 0122a8e0 | 013caa4c | 3 |
| SEPARATOR | 01224210 | 0122a8f0 | 013caa50 | 3 |
| **total** | | | | **51** |

Beyond the 51, the only change is a derived count, which `recdiff.py` counts apart. 67 still-open atexit rows show `fix = shared name (188 addresses)` -> `(205 addresses)`, because the 17 thin thunks join the shared `_$E2` self spelling. Their status, tier and spellings are unchanged.

**The staged state is a measurement fixture, not a landing path** (`stage_pairs.py`, `logs/stage_pairs.log`). Per pair:
- the thunk row becomes a thin `#include` of the initializer;
- it is compiled, and its `_$E2` datum symbol is read from the object (each has its own hash);
- the stand-in table spelling it witnessed is deleted, and its measured spelling is added;
- the datum's descriptive line is retired (13 of the 17 datums have one);
- the `P` line is appended.

The pair kit that lands this is gated on its own.

## For the pair kit (step 2, after this is applied)

- **Rows and owners.** The 17 initializer rows are kit owners (OUT/rows.txt), so step 4 compiles them for 4p. The thunks become Option S thin rows (ruling R1), as in EP6.
- **TABLE_CHANGES.** Delete each `?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A` (16) and the old SClockTurnAnim thunk variant. Add each thin thunk's own datum spelling, witnessed by the thunk.
- **DESCRIPTIVE.tsv.** Delete the 13 datum lines (`was:<sym>`).
- **EINIT_ANCHORS.tsv.** Regenerate it with `lines.py` at the kit's tip, so row_sha1 is current. No DATUM_WITNESSES lines are needed for these thunks.
- **Expected moves.** EXPECTED_MOVES from the dry run; expected 51.
- **SClockTurnAnim** rides in the pair kit (coordinator), not in a 2-move kit of its own.

## Files

- **Patches.** `patches/01..04`.
- **Tests.** `test_p4b_tools_proc.sh`, `test_predicate.py`, `recdiff.py`, `stage_pairs.py`.
- **Expected data.** `EXPECTED_LINES.tsv` (the generator's output at the tip) and `EXPECTED_MOVES_17.tsv` (address, from, to, row).
- **Logs** (`logs/`): the test log, the four dump diffs, the generator log, the fixture log, and the last step-4p result file.
- **Nothing else.** No rows, table lines or T3 lines; no RENAME map.
