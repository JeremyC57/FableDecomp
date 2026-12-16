# N4_TOOLS2: the includer gate (gate step 1)

This is a tools kit from N4, round 2. It covers FINDINGS 2026-12-16, "N1_E1C broke two landed rows, and no gate saw it", and the
EXTRA_RULES entry "A row made thin carries its includers", under the advisor's ruling on N4_TOOLS2. The coordinator applies the patch;
nothing is applied here. Tracker moves: none, because this is a tools kit.

- **Patch:** `patches/01_include_gate.patch`. It adds `coordinator/kit/include_gate.py` and puts a 6-line hook plus 2 header lines in
  `coordinator/kit/land_check.sh`, right after step 1's `asm_policy.py` call. `git apply --check` passes at `09febdcc12`.
- **Test:** `test_n4_tools2.sh WT [OUT]` applies the patch to a clean worktree, runs 13 checks plus a control, and reverses the patch.
  Its last line is `N4_TOOLS2_TEST_PASS` (`logs/test_n4_tools2.log`, about 30 s).

## What slipped through

N1_E1C (b7a294abd6) renamed the sources of 0x009000F2 and 0x00900517, changing only the case, and made them thin rows of their ctor
units. The landed thin rows 0x0090010E and 0x00900533 `#include` the old lowercase names. Wine resolves includes case-insensitively, so
both rows started compiling the ctor units and went from RELOCATION_MATCH to DIFFER(52v27).

Two gaps let it through:
- step 4's `--with-includers` search (`naming_status.includers_of`) matches exact case;
- no step looked at a landed non-owner that includes a file the kit changes.

## The checks (`include_gate.py KIT`, run once after the FILES loop)

The helper reads the tree as HEAD plus the kit's FILES.tsv overlay, applied in memory, so it gives the same answer before the loop, after
it, or with no gate at all.

1. **Includer stop.** It takes every path the kit deletes or replaces under `rebuild/src` or `rebuild/tests` (a rename is an add plus a
   delete). One `git grep --untracked -i` over `rebuild/src` and `rebuild/tests` finds the includers.
   - Each hit is confirmed by resolving the include against the includer's directory and `rebuild/include` (the build's include path),
     then comparing case-folded paths.
   - The search is transitive: an includer of an includer compiles the changed text too.
   - Comment lines are skipped.

   What counts as carried (advisor ruling):

   | Kind | Carried when |
   |---|---|
   | delete / rename (any path change, case only included) | the includer's row is a kit owner or row (OWNERS.tsv / ROWS.txt). A file with no catalog row (a `rebuild/tests/portable` driver) is carried only if the kit stages it. |
   | replace (same path) | as above, **or** step 4's `recheck.py --with-includers` regrades it (naming_status.includers_of of a kit row's or owner's Source: exact case, transitive). Step 4 then needs it MATCH / RELOCATION_MATCH with PASS under strict leaf. |

   A step-4-carried includer whose catalog flags differ from the replaced row's is listed as `flags_differ`; it is not a stop. The stop
   names each includer's address, the includer file, the include text and the deleted or replaced file.
2. **Exact-case include check.** In every staged file and every owner's or kit row's Source / TestSource, an
   `#include "...src/compiled/..."` must name a file that exists in exact case. A target found only in another case, or not at all,
   stops.
3. **Case collision.** An `add` that differs only in case from a file the kit keeps stops, because a case-insensitive build reads either
   one. This is an addition to the brief: the same hole, one step earlier.

`land_check.sh` writes `$OUT/INCLUDE_GATE.txt` and prints its summary line. On a stop it prints every line that is not plainly carried.

## Results

### Fixture test (`logs/test_n4_tools2.log`, `logs/fixtures/`)

The fixture kits are generated at the tip from landed files: 0x0069F2B0's source, which five landed thin rows include, and the portable
driver of 0x00497890.

| Case | Expect | Result |
|---|---|---|
| A: case-only rename, no includer carried | stop naming all 5 includers | PASS |
| B: the same, with the 5 includers as owners | no includer stop; the 5 stale lowercase includes stop the exact-case check | PASS |
| B2: B with the includes respelt | pass | PASS |
| C: same-path replace, row an owner | the 5 includers carried by step 4 | PASS |
| C2: same-path replace, row not in the kit | stop (step 4 would not regrade them) | PASS |
| C3: same-path replace reached by a non-owner through a case-changed include | stop on 0x006A0730 (step 4's exact-case search misses it) | PASS |
| D: an owner's include respelt in lower case | exact-case stop | PASS |
| E: add the case-renamed file, keep the old one | case-collision stop | PASS |
| F: rename a source the portable driver includes | stop, includer `-` | PASS |
| G: add only | pass | PASS |
| H: the tip's stale 0x0090010E include, carried as an owner | exact-case stop | skipped: N1_E1FIX (511d3d241f) fixed it |
| control: step 4's own search on the case-renamed file | 0 includers (5 for the old name) | PASS |

### Text replay over every plan3 kit with a delete or replace (`replay/replay_text.sh`, `logs/text_replay/`)

There are 117 kits. Each landed kit ran at its landing commit's first parent, with the kit's files taken from the landing commit (the
tree after the gate's loop). Each pending kit ran at the tip.

- **1 kit stops: N1_E1C**, on 0x0090010E and 0x00900533 (2 not carried).
- 15 kits have includer lines, 49 in all:
  - 41 are carried as owners;
  - 6 are same-path replaces carried by step 4: N1_IDB 0x00A6C000, N1_TCP0 0x006A0730, S2_PMC 0x00BB18E0 / 0x00BBBBA0 / 0x00BB9980, and S2_SIG1 0x00AA9600;
  - 2 stop (N1_E1C).
- **`flags_differ`: 0.**
- N1_E1FIX (then queued, since landed as 511d3d241f) passes: 3 includer lines, all owners, and its 3 `src/compiled` includes are in exact case.
- Before the ruling, under "replace needs an owner", N1_IDB, N1_TCP0, S2_PMC and the superseded S2_PGC would also have stopped.

### Real gate replays (`replay/replay_gate.sh`, `logs/gate/`)

The tip's patched `coordinator/kit` folder is overlaid on each checkout, because the patch is written against the tip; the logs say so.

| Replay | Tree | Result | What it shows |
|---|---|---|---|
| N1_E1C as committed | `b7a294abd6^` | **CHAIN_STOP at step 1** (`include graph`), +36 s; names 0x0090010E and 0x00900533 | the includer stop catches the landed break |
| N1_E1C with the two parents keeping their old names (`repl`: kind `replace`) | `b7a294abd6^` | step 1 carries both includers (step 4 regrades them); **CHAIN_STOP at step 4, `regrade 76/78`**: 0x0090010E and 0x00900533 read `LEAF_MISMATCH(??0CAIStateGroup_...)` under strict leaf (`recheck.txt`: `includers: 0090010e 00900533`) | the ruling's test: for a same-path replace, step 4's regrade is strict-leaf, so carrying a replace through step 4 is safe |
| N1_TCP0 | `6d6f5c374b^` | **GATES_PASS** (37 s); step 4 regraded includer 0x006A0730 | a parent port with an exact-case thin row passes |
| N1_IDB | `897af36fc0^` | **GATES_PASS** (55 s); step 4 regraded includer 0x00A6C000 | same |
| N1_E1FIX | `511d3d241f^` | **GATES_PASS** (43 s); 3 includer lines, all owners; 3 exact-case includes | the fix kit is not stopped |
| N1_E1A (clean thin-row kit, no includers) | `598d34c008^` | **GATES_PASS** (323 s); 76 changed paths, 0 includer lines, 38 exact-case includes | a clean thin-row kit still passes |

Two notes on the overlays:
- For N1_TCP0 and N1_IDB, the tree predates `rebuild/oracles/nohome_copies.tsv`, which the tip gate reads. The replay gives it a header-only
  copy, committed locally in the detached replay checkout (never pushed); the logs say so.
- A first N1_E1FIX run (08:49) stalled in step 6b, which compiled over 700 candidates, and was stopped. A rerun at 09:12 passed in 43 s,
  and the coordinator's own run at 08:29 passed in 43 s too. The likely cause is the census cache changing under the first run;
  `uncached` (rows the census never read) are 6b candidates. This is unrelated to step 1.

## Files

- `patches/01_include_gate.patch`: the patch.
- `test_n4_tools2.sh`: the fixture test.
- `replay/replay_text.sh`: the 117-kit text replay.
- `replay/replay_gate.sh`: the real gate replays (`repl` mode turns N1_E1C's two case renames into same-path replaces).
- `logs/`: the test log, the fixture logs, the text replay (`SUMMARY.txt` and the per-kit logs that have includer lines) and the gate logs.
