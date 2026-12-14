# Landing c33_evheaders (2026-12-14): the CSoundEvent unit's three libpk header additions

From the held-rows review (`pending/2026-12-14_codex_pass33_return/held5/units/eventunit63/HEADER.diff`, Codex's AFTER_MERGE for the
eventunit63 Option S unit): libpk/CSoundEventGroup.h, libpk/CSoundEventSet.h, libpk/CVirtualPlayer.h gain declarations under the new
opt-in `FABLE_RETAIL_STATE_OWNER_PASS33` (0 lines removed). Landed ahead of the unit, which defines the opt-in.

- Equivalence (`lane_merge/equiv_check.py`, HEAD include v the patched tree) over every landed row that reaches one of the three headers
  (c32x/work/incwalk.py, transitive, macros ignored; 116 rows, `includers_116.txt`): 0 differ.
- Planted-token control (a typedef after each header's include guard): 43 of the 116 flagged (`control_flagged_43.txt`); each of the other 73
  was preprocessed and none reaches any of the three headers (the includes sit in inactive `#if` blocks). So every row that sees the
  headers was tested, and none changes.
