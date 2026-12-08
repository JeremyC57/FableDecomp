# Run iterp (DEF61, F61-4): the landed iter rows with the size pragma below the include

This refreshes the sources of 0x0042A8BD (`std::__distance`) and 0x0042B44A (`std::distance`), which `batches/2026-12-08_landing_def61_iter` landed.
- orig/ is the main checkout's landed sources and tests.
- rows/ moves `#pragma optimize("s", on)` below `#include "stlport/fable_map.h"` (GOTCHAS 624) and adds a two-line comment saying why.
- Nothing else changes: same selves and leaves, same row bytes, tests unchanged.

Why: with the pragma above the include, the header's inline `_Rb_tree_base_iterator::operator!=` is emitted as an 18-byte /Os pick-any
copy, NEQ at its /O2 owner 0x0041C830 (22 bytes). Those are the two `def61_iter 0x0041C830 debt (pick-any copy)` T3 lines. Below the
include the copy is EQ.

## Tables
- TABLE_CHANGES / HAND_TABLE_CHANGES / CATALOG_CHANGES / relabel: empty.
- SELF_SYMBOLS: the two unchanged selves.
- RESULTS: 2 ACCEPT lines (source refresh).
- EXPECTED_MOVES: empty.
- T3_PULL.tsv: the two exact `def61_iter 0x0041C830 debt (pick-any copy)` lines from naming/T3_PORT_QUEUE.tsv (main checkout), which this run retires.

## Gates (evidence/)
| gate | result |
|---|---|
| grade | HEAD (landed) and new: RELOCATION_MATCH x2, strict and non-strict, tests PASS |
| pk_all | 0x0042A8BD: HEAD 1 EQ / 1 NEQ / 2 NOADDR -> new 2 EQ / 2 NOADDR. 0x0042B44A: HEAD 2 EQ / 1 NEQ / 2 NOADDR -> new 3 EQ / 2 NOADDR. PK_ROW9.txt: `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` at 0x0041C830 goes from NEQ (18 v 22) to EQ (22 v 22) in both objects. No NEQ remains; no `??_G` / `??_E` |
| relsym | 2 objects, 0 problems |
| purity / ppcheck | genuine x2 / same x2 |
| witness | no table lines; 0 of 2 rows miss a pair |
| tracker | iter + iterp gives the same moves as iter alone (TRACKER.txt), so iterp adds none (EXPECTED_MOVES empty) |
| land_check pre | screen / holds(rows) / results OK; it stops at the DEF61 claim. The stale stage reports "orig differs from HEAD" for both files. orig/ is byte-for-byte the main checkout's working-tree file (the landed source), so `git show HEAD:<path>` in the main checkout does not match its working tree. The agent may not run git; the coordinator should check the checkout and HEAD. |

Graded against wt_T1B2. The headers these rows include (stlport/fable_map.h, fable_containers.h, fable_algorithm.h, fable_string.h,
fable_compiler.h) are byte-identical to the main checkout's; the head payload came from recheck.py run in the main checkout.
