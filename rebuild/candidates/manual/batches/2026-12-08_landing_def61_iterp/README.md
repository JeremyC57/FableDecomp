# Landing def61_iterp (2026-12-08): the iter rows' size pragma moves below the include (F61-4)

Agent DEF61, coordinator account A. Agent README: AGENT_README.md (if present) and the run's evidence/.
- 0x0042A8BD / 0x0042B44A (landed with `_def61_iter`): `#pragma optimize("s", on)` now comes after `#include "stlport/fable_map.h"` (GOTCHAS line 624).
  Selves, leaves, row bytes and tests are unchanged.
- The gained pick-any copy `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` goes from NEQ (18 v 22 bytes) to EQ at 0x0041C830 in both objects
  (evidence/PK_ROW9.txt). The two T3 debt lines booked by `_def61_iter` are pulled (T3_PULL.tsv).
- Lander: 2 landed, 0 held. Multi-target lines 21 -> 21. Tracker: 0 moves (as expected). pk: no NEQ. Witness: 0 of 2 rows miss a pair.
- The landed 0x005B1AFD has the same pragma placement (F61-3, queued under `PRIORITY def62`).
