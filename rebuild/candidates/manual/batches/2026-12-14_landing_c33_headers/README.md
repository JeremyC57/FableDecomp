# Landing c33 headers (2026-12-14): Codex pass 33 common header patch

Codex's pass 33 return (`pending/2026-12-14_codex_pass33_return/`) carries one header patch for all its rows, `hdr/PATCHES.json` (591 ordered
records). This lands it ahead of the rows, as pass 31 and pass 32 did (`batches/2026-12-11_landing_c32_headers`).

- 317 files under `rebuild/include` (`FILES.txt`): 299 changed, 18 new (`NEW_FILES.txt`). Held out: `engine/C3DBoundingBoxOBBSSE.h`
  (17 `__asm` lines, used only by row 0x00ADE080, which still needs the ASM_RULES path; nothing else includes it), as in pass 32.
- Replayed with the coordinator's own code (`pending/2026-12-14_codex_pass33_return/verify/tools/replay_hdr.py`; pass 33 writes a create as an
  edit of a missing file with empty `old_text`): 0 problems.
- `lane_merge/pin_asserts.py` pinned 104 moved asserts; 23 new asserts are new code and stay as written.
- One line beyond Codex's patch, from the held-rows review (`pending/.../held5/units/allocatorunit63/HEADER.diff`): engine/CMemoryAllocatorVariableSize.h
  gains the PDB member `IsNodeBlack` (FableWin.pdb `?IsNodeBlack@CMemoryAllocatorVariableSize@@IBE_NPBVCMemoryArea@1@@Z`) inside the existing
  opt-in `FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32`, which no landed source or test defines. Its 4 landed includers preprocess identically
  (`evidence/equiv_CMemoryAllocatorVariableSize_includers.tsv`, empty).
- The 83 lines removed against HEAD (`verify/headers/removed_lines.tsv`) are `#ifdef X` rewritten as `#if NEW ... #elif X`, opt-in wrapping and
  comment rewrites.
- Equivalence (`lane_merge/equiv_check.py`, HEAD include v this tree, all 58,508 catalog rows, `verify/headers/`): 39 rows preprocess
  differently. All 39 were compiled both ways (`recheck.py` + `vland.py --recheck-landed`, with and without the new tree): 39 / 39
  RELOCATION_MATCH PASS both times with identical warnings, and the objects are equal in code (objdump -dr, anonymous-namespace `?A0x`
  hashes masked) and in every data section. **0 landed rows change.** Planted-token control (a typedef after the include guard of
  C3DVector.h, 40 rows that include it directly): 40 of 40 flagged (`evidence/control_C3DVector_40.tsv`).
- `check_portable_spellings`: 0 bare `__forceinline` in the 317 files.
- Rows reaching any changed header (transitive `#include`, macros ignored, a superset): 32,527. Their input is unchanged except the 39
  above; a full VC7.1 regrade of all of them is the owner's call (days of compile time on the Linux lane).
- Spot check after landing (owner, 2026-12-14: "randomly choose a hundred of the other affected rows"): 100 rows drawn with
  `random.seed(20261214)` from the 32,486 affected catalog rows outside the 39 and the held3 units (`evidence/spot100_sample.txt`), each
  compiled against the pre-batch headers (4643ffbeaf's `rebuild/include` as overlay) and the landed ones: 100 / 100 grade the same
  (17 MATCH, 83 RELOCATION_MATCH, test PASS, identical warning lines; `evidence/spot100_*.log`), and all 100 objects are equal in code
  (objdump -dr, `?A0x` masked) and in every data section.
