# Coordinator verification of the Codex pass 32 return (2026-12-11, in progress)

Repo tools only; the package's scripts were never run. Run 1 is a first pass and has known harness defects (see the end).

## Headers
- `hdr/PATCHES.json` (433 records) replays onto HEAD's `rebuild/include` with `tools/replay_hdr.py` (own code): 204 files (179 changed, 25 new).
  14 more new headers exist in Codex's `pass32/include` without a create record; they were copied in. Apart from those, the replayed tree
  equals Codex's `pass32/include`.
- 102 lines are removed against HEAD (`headers/removed_lines.tsv`, hunks in `headers/removal_hunks.txt`): assert pins
  (`FABLE_STATIC_ASSERT_AT`), `#ifdef X` rewritten as `#if NEW ... #elif X`, opt-in widening (`#if X || NEW`), comment rewrites and one
  member wrapped with an identical default (CNavRegion.h). Two comment-address corrections agree with landed rows (CQ_TraderConflictEvilScript.h
  UpdateLiveEnemies 0x00DF9B80 / PlayCutscene 0x00DF9E00; CCategory.h 0x005BC99C is GetSelectedItem, as landed 0x005BCA87 already says).
- `lane_merge/pin_asserts.py` pinned 3 more asserts Codex had moved (CEnginePrimitiveManagerRepeatedZSprites.h, CEnginePrimitiveWeatherMask.h,
  CThingPhysicalDebugInfo.h).
- Equivalence (`lane_merge/equiv_check.py`, HEAD include v the pinned tree): 58,410 rows, **0 differ**. Control: a planted typedef at the
  top of C3DVector.h flagged 40 of 40 sampled includers. (A first run reported false differences: unwind rows include
  `../src/compiled/...` relative to the tree, so the new tree needs a `src` link beside it; GOTCHA already recorded for AUTH21.)
- `__asm`: the existing retail_asm header C3DBoundingBoxSSE.h gains a use for 0x00BF4570; the new C3DBoundingBoxOBBSSE.h (17 `__asm`,
  for 0x00ADE080) is held for the ASM_RULES path.

## Rows, run 1 (`GRADES.tsv`, `grade_run1.log`)
`tools/gen_payload.py` builds a vland payload from each row's source, its first fixture, its `// Leaf:` and `// Flags:` and an oracle cut
from Fable.exe at Codex's proven extent; `tools/vgrade.py` runs verify_and_land with the flag / pragma sweep disabled under
`LANDVERIFY_STRICT_HEADERS=1`, in a sandbox root whose `rebuild/include` is the pinned tree. 210 rows (the 6 still-differing rows were not run).

Known defects of run 1, fixed in run 2: `/Oy-` was added to `/Os` rows; rows ran under placeholder names (`sub_<addr>`); strict leaf was off;
rows with no test count as LINK_FAIL; rows that need a private overlay, a sibling `.inl` or Codex's own parent source fail to compile.
Codex's tests often need objects beyond the row's own (LNK2019 / LNK2005 under the repo's test contract: the test alone, or test plus the
row object).

`extent_check.tsv`: Codex's extent against the next manifest start. PAD = only padding follows; CODE = code follows (an uncatalogued
start, or a short extent).
