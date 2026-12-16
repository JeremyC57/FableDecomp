# N4_FIX2: the ClipSubSectionsSIMD row driver ends with `DONE`

A PLAN3 fix kit from N4, round 2, work-order item 4. It closes the pre-existing failure that FINDINGS 2026-12-16 (N4_ASM1) recorded:
`00b98e10_ClipSubSectionsSIMD_driver vc71-row-dual FAIL "output lengths differ"`.

- One file changes: `rebuild/tests/portable/rows/00b98e10_ClipSubSectionsSIMD_driver.cpp` (a dual-path driver, not a row).
- No row, table, catalog or object changes. **Tracker moves: 0.**

## Root cause

`tools/decomp_pipeline/portable_twins_check.py` builds each row driver twice, as-is (the asm path) and with `/DFABLE_PORTABLE`. It
records PASS only when the two outputs are identical **and the last line is `DONE`**:

```
elif o1 == o2 and o1 and o1[-1].strip() == "DONE":
```

Every other row driver ends with `printf("DONE\n")`. This one ended with `std::puts("00b98e10_TEST PASS")`, the pass line of the behaviour
test it was derived from. So both builds ran, their 7,681 lines were identical, and the check still fell through to its diff branch.
There, `zip` over two identical lists yields no differing pair, so the message fell back to "output lengths differ". The outputs did
not differ at all.

| Build (`logs/dual.py`, the checker's own `vc71_runner`) | Before | After |
|---|---|---|
| as-is (asm) | RAN, 7,681 lines, last `00b98e10_TEST PASS` | RAN, 7,682 lines, last `DONE` |
| `/DFABLE_PORTABLE` | RAN, 7,681 lines, last `00b98e10_TEST PASS` | RAN, 7,682 lines, last `DONE` |
| identical / last line `DONE` | True / **False** → FAIL | True / **True** → PASS |

N4_ASM1's include tree is not involved; the header and the asm path are unchanged.

## The fix

The driver prints `DONE` after its pass line, and its header comment says why. This stays inside the test. The checker's misleading
empty-diff message is left as it is; it could say "identical output but no DONE line", but that is a tools change outside this test's
scope.

## Gate

Gated by agent B (PLAN4 wave 1, item B3) at f8792348e8, in its own worktree, through the shared land_check.sh (N4_TOOLS3b applied):
**KIT_N4_FIX2_GATES_PASS** in 28 s (`logs/gate_N4_FIX2.log`). Before the gate the driver's HEAD sha1 was checked at the tip: still
925685979b273f1de6b7aee4d3a6cf79eb8ff594, the FILES.tsv `head_sha1`, so the replace applies as built. Rows 0, owners 0; include_gate clean
(the driver is included by nothing); step 8: moves 0, expected 0; no table, T3, multi-target or LNK2005 effect; 6b reads no new self (no
OUTSIDE lines). FILES.tsv column 4 now names the kit's pending path (it named the lane folder's relative `stage/`).

## Files

- `FILES.tsv` / `stage/`: the one replaced driver.
- `logs/dual_before.log`, `logs/dual_after.log`: the two-build runs.
- `logs/dual.py`: the harness.

## Landing block

- Queue subject: `fix: N4_FIX2, the ClipSubSectionsSIMD row dual driver ends with DONE, so portable_twins_check reads its identical outputs as PASS`
- Body: `One test driver (rebuild/tests/portable/rows/00b98e10_ClipSubSectionsSIMD_driver.cpp) prints DONE after its pass line; the vc71-row-dual FAIL "output lengths differ" recorded in FINDINGS 2026-12-16 (N4_ASM1) was identical output without the DONE line. No row, table or object change; tracker moves 0.`
