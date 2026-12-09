# Run iterp2 (DEF62, F61-3 / F62-2): 0x005B1AFD with the size pragma below the include

The coordinator asked for this run (2026-12-09) after DEF62 found F61-3 still open: the landed `std::__distance` row 0x005B1AFD
(rebuild/src/compiled/00/5b/std_distance_005b1afd.cpp) had `#pragma optimize("s", on)` above `#include "stlport/fable_map.h"`.
`batches/2026-12-08_landing_def61_iterp` fixed only 0x0042A8BD / 0x0042B44A.
- orig/ = the landed source and test (identical in the main checkout and $W).
- rows/ moves the pragma below the include (GOTCHAS 624) and adds a three-line comment. Same self, leaf and row bytes. Test unchanged.

Why: above the include, the header's inline `_Rb_tree_base_iterator::operator!=` is emitted as an 18-byte /Os pick-any copy that is NEQ at
its /O2 owner 0x0041C830 (22 bytes). Below it, the copy is EQ (evidence/PK_ROW.txt).

## Tables
- TABLE_CHANGES / HAND_TABLE_CHANGES / CATALOG_CHANGES / relabel / EXPECTED_MOVES: empty.
- T3_PULL: none. No T3_PORT_QUEUE line names this object's 0x0041C830 copy.
- SELF_SYMBOLS: the unchanged self. RESULTS: 1 ACCEPT line (source refresh; old = new, the full symbol).

## Gates (evidence/)
| gate | result |
|---|---|
| grade | HEAD and new: RELOCATION_MATCH, strict and non-strict, test PASS |
| pk_all | HEAD 1 EQ / 1 NEQ / 2 NOADDR -> new 2 EQ / 2 NOADDR. The NEQ was `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` at 0x0041C830 (18 v 22); it is now EQ (22 v 22). No `??_G` / `??_E` |
| relsym | 1 object, 0 problems |
| purity / ppcheck / vtgate2 | genuine / same / OK |
| tracker | no move (TRACKER.txt empty) |
| land_check pre | screen OK; it stops at the coordinator's DEF62 claim. lcrest PASS |
