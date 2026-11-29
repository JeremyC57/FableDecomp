# HP11 headers (2026-11-29): three derived-class override lists (RHP10-2, RHP11-1)

gen_virtuals.py generated each block with no hand edit, and rerunning it on HEAD reproduces each file. The blocks are add-only, under
a new opt-in that no landed row defines yet. The hand-back is in `pending/2026-11-29_hp11_handback/` (SLOTS.md).

| Header | Opt-in | VC7.1 probe (RHP10-7, with HP11's scope check), rerun by the coordinator on today's tree |
|---|---|---|
| CGameScriptThing.h | FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS | new: 79 / 79 (DTOR 1, EQ 59, PDB2 19). HEAD: DIFF 57, DIFF_SCOPE 19. Dropping slot 46: that slot alone DIFF |
| CCombatSequenceGeneric.h | FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_VIRTUALS | new: 20 / 20 (DTOR 1, EQ 15, PDB2 4). HEAD: DIFF 8, DIFF_SCOPE 3, MISSING 1. Dropping slot 15: that slot alone DIFF |
| CScriptGameResourceObjectScriptedThing.h | FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS | new: 31 / 31 (DTOR 1, EQ 23, PDB2 7). HEAD: DIFF 21, DIFF_SCOPE 7, MISSING 1. Dropping slot 14: that slot alone DIFF |

- **equiv at HEAD:** the includer closure of the three headers is 79 rows; 0 differ. A token planted in each header flags 79 of 79.
- **Lines:** 163 added, 0 removed (numstat).
- **The CombatSequence base:** its pure slots 1, 2 and 15 resolve to `__purecall` on the base, and to the descendant's own
  OnCreate / GetName / GetZone on the new probe.
