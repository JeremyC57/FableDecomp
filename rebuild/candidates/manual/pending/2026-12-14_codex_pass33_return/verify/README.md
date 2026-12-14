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
  The header set is ready to land as its own batch (C3DBoundingBoxOBBSSE.h excluded).

## Rows, run 1 (`grade_run1.log`, `grade_run1_t1b.log`, `BUCKETS.tsv`, `rows_info.tsv`)
Strict headers (`LANDVERIFY_STRICT_HEADERS=1`) and strict leaf (`LANDVERIFY_STRICT_LEAF=1`), the replayed and pinned tree as
`FABLE_HDR_OVERLAY`, the RTM 3077 compiler, each row's own flags. The 7 Tier-1b rows have no manifest line, so they ran from a sandbox root
whose manifest copy carries their POOL_T1B.tsv lines.

**127 of 128 rows grade MATCH (2) or RELOCATION_MATCH (125) with the test PASS under the repo's test contract** (test alone, or test + row
object, MS link). The one exception, 0x009397E0 OnReplace, is refused by the purity gate as `naked_asm`: it calls the GF_ROR13 helper, and its
`// Retail-asm:` line cites addresses but not the instruction mnemonic (`ror`), which crawl/purity.py requires. A wording fix.

| Bucket (`BUCKETS.tsv`) | Rows | Meaning |
|---|---:|---|
| A_CLEAN | 79 | bytes + test pass, no name warning |
| B_NAMES | 39 | bytes + test pass; RELOC_NAME (a callee label differs from Codex's spelling, 47 lines) or STANDIN_LEAF (Codex's leaf replaces a placeholder catalog name, 22 rows); Codex's respell units / companion edits go in with the row |
| C_IN_PLACE | 4 | already in the catalog: C32_FIX 0x00BDC510 / 0x00BF4570, C32_BAKED 0x00C16580 / 0x00C22A00 (in-place route) |
| D_GATE | 1 | 0x009397E0 (purity evidence line) |
| E_OPTION_S_HOLD | 5 | held by the owner for Claude (`OPTION_S_REVIEW.md`) |

Grade and test are the first two of the eight landing gates. Not run yet, per row at landing: pk_all copies, no-duplicate-strong
(LNK2005 in the full link), names / tracker against the landed selves, vftables, extents (12 TAIL rows), and Codex's 40 rows with companion
catalog edits (PROGRESS.md) plus 1,038 respell units, which go the in-place route with their callers.
