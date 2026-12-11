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

## Rows, run 2 (`GRADES_run2.tsv`, `grade_run2.log`, `ROWS_C32.tsv`)
Run 1's defects fixed: no `/Oy-` added to `/Os` rows (all three now RELOCATION_MATCH), catalog / manifest names and modules,
`LANDVERIFY_STRICT_LEAF=1`, rows with no fixture marked NO_TEST. Headers are now the landed tree (batch `2026-12-11_landing_c32_headers`).

| Bucket (`ROWS_C32.tsv`) | Rows | Meaning |
|---|---:|---|
| A_BYTES_TEST_PASS | 104 | MATCH / RELOCATION_MATCH on the row's own flags, strict headers and leaf, test PASS (3 tests print the address in upper case; the pattern needs lower case) |
| B_TEST_PORT | 62 | bytes match; Codex's test does not build under the repo contract (test alone, or test + row object, MS link): it links extra owner objects with lld-link, `/opt:ref` and `/alternatename` |
| C_NO_TEST | 22 | bytes match; no fixture supplied |
| D_HARNESS_OR_GATE | 22 | needs a private overlay, sibling `.inl`, Codex's own parent source or `/Ireplay` (SRC_FAIL, 14); LEAF_MISMATCH 2; DIFFER 2 (0x00A571A0 also DIFFERs on Codex's own tree; its own .grade says 26 bytes differ); NOT_GENUINE 0x009397E0; NOT_PORTABLE 0x0090EBE0; RELOC_IDENTITY 0x00EE91E0 |
| not run | 6 | the six rows Codex reports still differing |

Bytes matching is not landing: pk_all, vftables, link duplicates, names, tracker splits, extents (`extent_records.tsv`: the code after a
shorter extent is a start the repo's own boundary records already list in most cases) and units (BINDINGS, respells) remain per row.

## Landed so far (2026-12-11, agent C32V on bucket A; `../c32v/README.md`)
26 of bucket A's 104 rows landed in four records: `batches/2026-12-11_landing_c32v_r1` (9), `_r3` (6), `_r5` (2, with the two tail
starts 0x0099E750 / 0x006BB4A0 catalogued), `_r2` (9). 22 of them have a test that runs the row; 4 (0x00797740, 0x00797750, 0x0062D190,
0x00DA8BF0) land on bytes with a model-only or body-copy test (R-HOSTMODEL). 0x00A868C0 passes its gates but waits on its 7-caller unit
(T3 nf298). 77 are held, gate per row in `../c32v/AGENT_HELD.tsv`. Buckets B, C and D (106 rows) have not had the remaining gates run.
