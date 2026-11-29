# NF503 item 5 (read only): what predicts a missing table line in NF501's sample

**Source and population.** NF501's `batches/w3/PAIRS_bs1.tsv` over its 991 graded sample rows (seed 5011). 85 of those rows have at least
one pair-level missing line: the leaf relocation's (symbol, target) pair is absent from `reloc_bindings.tsv`.

**Tool.** `tools/blind503.py` (full tables in `work/blind503.out`). The features come only from the working tree: the row text, the
source file's mtime, `reloc_audit.tsv`, and the table. Nothing was compiled, no git was used, and no bytes were read.

## Strongest single predictors (rate = rows with a missing pair / rows)
| Feature | Value | Rows | Missing | Rate |
|---|---|---:|---:|---:|
| table lines this row already witnesses | 1-2 | 312 | 64 | **20.5%** |
| | 0 | 601 | 18 | 3.0% |
| | 3+ | 78 | 3 | 3.8% |
| stand-in-shaped text (hex-suffixed names, AutoTiny, `Retail*`) | yes | 342 | 52 | **15.2%** |
| | no | 649 | 33 | 5.1% |
| row is in reloc_audit.tsv (audited when the table was built) | yes | 595 | 71 | 11.9% |
| | no | 396 | 14 | 3.5% |
| source unchanged since the 2026-11-23 restart checkout (mtime) | yes | 836 | 80 | 9.6% |
| | modified later (a landing since) | 155 | 5 | 3.2% |
| tool / era marker in the row text | auto-tiny generator | 75 | 11 | 14.7% |
| | unmarked | 563 | 60 | 10.7% |
| | plan-phase wave | 94 | 6 | 6.4% |
| | naming / header agents (NF / HP) | 217 | 5 | **2.3%** |
| row kind (Leaf) | `_$E` | 6 | 5 | 83% (the `_$E2` references R501-5 keeps out of the table: not table material) |
| | dtor `??1` | 35 | 5 | 14.3% |
| | ddtor `??_G` / `??_E` | 41 | 0 | 0% |

## Combined (witness lines 1-2, stand-in text, restart-era source)
| 1-2 lines | stand-in text | restart era | Rows | Missing | Rate |
|---|---|---|---:|---:|---:|
| yes | yes | yes | 94 | 37 | **39.4%** |
| yes | no | yes | 178 | 24 | 13.5% |
| no | yes | yes | 194 | 14 | 7.2% |
| no | no | yes | 370 | 5 | 1.4% |
| (the four modified-since strata) | | | 155 | 5 | 0-7.7% |

## What the missing pairs are (105)
- **Mostly `other_spelling` calls (DISP32 63 of 73):** the row binds a spelling other than the target's self, at agree_pdb 16,
  split_fixable 14, split_unknown 11, agree_std 9 and standin 8 targets.
- **12 dir32 `no_self` at untracked targets.**
- **By symbol shape:** 51 stand-in-shaped (`?Dtor@COk`, `list_T_0042ac25`, `Cleanup_00442190`), 45 other, 9 std.

## Reading
The missing lines are **not** spread evenly over landing tools or eras. They concentrate in old rows the table builder already visited
(audited, with 1-2 lines recorded) whose text still carries stand-in spellings. The likely cause: the table recorded the row's first
spellings when it was built, and later respells or second callees in the same leaf were not added.

Rows the NF / HP agents changed since the restart are nearly clean (2.3%; 3.2% for any later mtime), because their TABLE_CHANGES carried
the lines. Deleting destructors are clean (0 of 41), and the generator-era auto-tiny rows run high (14.7%).

## Order for the full witness pass (each stratum before the next)
1. Restart-era rows with 1-2 witness lines and stand-in text (about 9.5% of rows by the sample, 39% hit rate). Run these first.
2. Restart-era rows with 1-2 witness lines and no stand-in text (13.5%), then restart-era stand-in rows with no witness line (7.2%).
3. The auto-tiny generator rows (14.7% by marker; they overlap strata 1 and 2).
4. Last: rows modified since the restart, NF / HP rows, ddtors, and rows with 3+ lines (1.4-3.8%).

On the sample, strata 1 and 2 hold 75 of the 85 hit rows in 466 of 991 rows. So about 47% of the compile-hours (~11 of NF501's ~23)
would find about 88% of the missing lines, if the sample holds catalog-wide. That is an extrapolation, not a measurement.
