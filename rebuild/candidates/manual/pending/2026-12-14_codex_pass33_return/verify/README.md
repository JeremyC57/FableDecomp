# Coordinator verification of the Codex pass 33 return (2026-12-14)

Repo tools only; nothing from the package was run. Tools in `tools/` (pass 32's, adapted): `file_subset.py` (the screened filing),
`replay_hdr.py` (applies hdr/PATCHES.json with our own code; pass 33 writes a create as an edit of a missing file with empty `old_text`),
`gen_payload.py` (rows from SELECTION.tsv only: the selected `source` and `driver`, extent = STATUS `true_extent`, names / modules from the
catalog or manifest), `vgrade.py` (verify_and_land recheck mode with the flag / pragma sweep off: a row grades on its own `// Flags:`).

## Headers (`headers/`)
- `hdr/PATCHES.json`: 591 ordered records, all apply to HEAD's `rebuild/include`: 317 files (298 changed, 19 new), 0 problems
  (`headers/touched.tsv`).
- 83 lines removed against HEAD (`headers/removed_lines.tsv`): `#ifdef X` rewritten as `#if NEW ... #elif X`, opt-in wrapping, comment
  rewrites (28 of them in CEnginePrimitiveManagerAnimatedMeshesBase.h).
- `lane_merge/pin_asserts.py` pinned 104 moved asserts (23 new asserts reported, not pinned: they are new).
- `__asm`: only the new engine/C3DBoundingBoxOBBSSE.h (17 blocks), the same header pass 32 held for the ASM_RULES path. Still held.
- Equivalence (`lane_merge/equiv_check.py`, HEAD include v the pinned tree, all 58,508 catalog rows). Run 1 had a `src` link beside the new
  tree and flagged 77 lines; most were `__FILE__` paths through that link (the tool's `-idirafter` already resolves `../src/compiled`, so the
  link is no longer needed: pass 32's note is stale). Run 2 without it, on those rows: 42 lines on 39 rows really preprocess differently
  (`headers/equiv_run2_real.tsv`; the STL sort / heap family at 0x0087xxxx, the CEnginePrimitiveManager render rows, CSoundMap
  TransferBinary, a few scripts).
- Those 39 rows were compiled both ways (`recheck.py` + `vland.py --recheck-landed`, with and without `FABLE_HDR_OVERLAY`): 39 / 39
  RELOCATION_MATCH PASS both times, identical grades and warnings; objects equal in code (objdump -dr, anonymous-namespace hashes `?A0x...`
  masked: they follow the compile directory) and in every data section (.rdata / .data / .bss / .CRT / .xdata). **0 differ.**
  The header set is ready to land as its own batch without engine/C3DBoundingBoxOBBSSE.h (the asm header; only row 0x00ADE080 includes
  it, bucket F). Rows were graded with the whole replayed tree, that header included.

## Rows, run 1 (`grade_run1.log`, `grade_run1_t1b.log`, `BUCKETS.tsv`, `rows_info.tsv`)
Strict headers (`LANDVERIFY_STRICT_HEADERS=1`) and strict leaf (`LANDVERIFY_STRICT_LEAF=1`), the replayed and pinned tree as
`FABLE_HDR_OVERLAY`, the RTM 3077 compiler, each row's own flags. The 7 Tier-1b rows have no manifest line, so they ran from a sandbox root
whose manifest copy carries their POOL_T1B.tsv lines.

**All 128 rows grade MATCH (2) or RELOCATION_MATCH (126) with the test PASS under the repo's test contract** (test alone, or test + row
object, MS link), one of them after a one-line fix: 0x009397E0 OnReplace was refused by the purity gate as `naked_asm` because its
`// Retail-asm:` line cites addresses but not the instruction (`ror`), which crawl/purity.py requires. With
`ror dword ptr [esp],0Dh` named in that line (scratch copy) it classifies `retail_asm` and grades RELOCATION_MATCH PASS
(`grade_run1_009397e0_fixed.log`). 0x0059FC17's test includes `compatibility/inventory_fixture.inc` (not filed) only under
`FABLE_TEST_WITH_INVENTORY_OWNERS`, off in the standalone test.

| Bucket (`BUCKETS.tsv`) | Rows | Meaning |
|---|---:|---|
| A_BYTES_TEST | 78 | bytes + test pass, no name warning in the grade. Packet gates still to rerun: test_port 14, no_test 14, TAIL 12, pk_all 8, SRC_FAIL 7, vtgate2 4 (+1 with tracker), strong extra 3, Codex hold 3, not_matched 3, LEAF_MISMATCH 2, DIFFER 2, naming 2, tracker 2, no_new_split 1 |
| B_NAMES | 39 | bytes + test pass; RELOC_NAME (a callee label differs from Codex's spelling, 47 lines) or STANDIN_LEAF (Codex's leaf replaces a placeholder catalog name, 22 rows); Codex's respell units / companion edits go in with the row |
| C_IN_PLACE | 4 | already in the catalog: C32_FIX 0x00BDC510 / 0x00BF4570, C32_BAKED 0x00C16580 / 0x00C22A00 (in-place route) |
| D_EVIDENCE_LINE | 1 | 0x009397E0 (the `// Retail-asm:` wording above) |
| E_OPTION_S_HOLD | 5 | held by the owner for Claude (`OPTION_S_REVIEW.md`) |
| F_ASM_HEADER | 1 | 0x00ADE080 InitialiseFromOBB: classifies `retail_asm` only through the new engine/C3DBoundingBoxOBBSSE.h (17 `__asm`), which needs the ASM_RULES review (FABLE_PORTABLE twin, dual-path test) before it lands |

What this run checked: grade (strict headers, strict leaf), purity, the test. **Not rerun** on the coordinator's tree: pk_all copies,
no-duplicate-strong (LNK2005 in the full link), RELOC_IDENTITY, names / tracker against the landed selves, vftables (vtgate2), and the
TAIL starts' catalog lines. Codex's 40 rows with companion catalog edits (PROGRESS.md) and its 1,038 respell units go the in-place route
with their callers.

Extents (`extent_check.tsv`, `extent_records.tsv`): every oracle was cut at Codex's `true_extent`. 86 end in padding before the next
manifest start, 19 end exactly at it, 23 are followed by code; for 17 of those the following code is a start `rebuild/manifest/manifest-gaps.tsv`
already records (as in pass 32). Six have unrecorded code after the extent and need an extent check at landing: 0x007FF460, 0x00986B10,
0x00A69180 (TAIL_NEW), 0x00879900, 0x00BF4570 (C32_FIX), 0x00D0FE80 (T1B).

## Naming changes (census only, 2026-12-14; owner: "apply all of codex's naming changes too along with the headers")
Tables: LABELS.tsv 128, NEW_NAMES.tsv 375, DESCRIPTIVE.tsv 360 (+ DESCRIPTIVE_SOURCES.tsv 335), REGISTRY_REMOVE.tsv 20, REGISTRY_REPLACE.tsv 2,
NAME_CONFLICTS.tsv / CONFLICT_REVIEW.tsv 408. Respell units: 1,351 (1,038 under `respell/`, 313 under `rows/<addr>/respell/`), 1,339 on landed
rows, renaming 1,404 distinct addresses (`respell_census.tsv`; Codex's BINDINGS.tsv come in ten column layouts, normalised there).
Self record v HEAD: 773 old == HEAD's self_symbols line, 343 callee-only (no self record), 2 already at the new name, 233 differ; 232 of the
233 are rows with no self_symbols line (check against the row's `// Leaf:` at landing). Two addresses get two different new names across
units: 0x0099A300 (`??1CAFile@@UAE@XZ` v `??1CBaseClassNonCopyable@@MAE@XZ`) and 0x007F6DF0 (two anonymous-namespace hashes of one name).
To land in place with the headers, after the held rows (land_check pre / land / post per run: tracker, pk, witness).
