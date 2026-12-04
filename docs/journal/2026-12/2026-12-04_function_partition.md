# Function partition of retail .text (2026-12-04, account A)

Owner ask: "do a rescan of the entire exe / catalog to properly seperate by functions rather than rows. so we know clearly
what is complete and what isnt".

`tools/function_partition.py` splits the retail `Fable.exe` .text into units from the image bytes alone. No manifest or
catalog row is used as a start. It then grades each unit with the dashboard's own landed sets (`landed_metrics.compute_sets()`).
Output: `rebuild/manifest/function_partition/` (`SUMMARY.md` plus lists). Regenerate it; never hand-edit it. The run takes about 4 min:

    python3 tools/function_partition.py --sets-cache /tmp/sets.pkl

## Method
- **Starts:**
  - The entry point.
  - Call and tail-call targets of the scans.
  - Code pointers in data, kept only when the target follows padding or a terminator and is not padding itself.
  - EH unwind funclets and `__ehhandler` thunks from the 834 FuncInfo records.
  - Function bodies found by walking unreached bytes after padding.
- **Scanner:** recursive descent with jump tables and SEH/EH handlers (`bounds/extent.py`), iterated to a fixpoint.
  - A start that falls mid-instruction inside another scan is always dropped.
  - A start reached inside another body is kept as a conflict only if it has call or data evidence.
- **Unit span:** the scanned extent, clipped at the next start.
- **Unit status:**
  - COMPLETE: every byte is covered by a genuine landed row.
  - COMPLETE_NONGENUINE: covered, but only by non-genuine rows.
  - PARTIAL: some bytes covered.
  - MISSING: no bytes covered.
- **Referenced:** reachable from the roots (entry, data code pointers, EH) over calls, tail calls and code pointers.

## Results (run of 2026-12-04)

| population | complete functions | complete bytes |
| --- | ---: | ---: |
| referenced | 46,217 of 47,627 (97.0%) | 8,678,380 of 9,227,761 (94.0%) |
| no reference found | 9,457 of 54,500 (17.4%) | 907,933 of 1,858,888 (48.8%) |
| all | 55,674 of 102,127 (54.5%) | 9,586,313 of 11,086,649 (86.5%) |

- **Referenced, incomplete:** 1,410 functions (549,381 B). 319 have a manifest row. 1,091 have none: 1,028 have a second source
  (manifest-gaps.tsv or a Ghidra label) and 63 come from this scan alone.
- **No reference found, incomplete:** 45,043 functions; 22,900 are byte-identical to a landed function. The RSDS record shows
  /DEBUG, which fits /OPT:NOREF and no COMDAT folding. That is a hypothesis, not proven.
- **How the split was checked:**
  - **Data dwords:** a dword in .rdata/.data that names a start is a root if the start has the shape of a function start, or
    if the dword is part of a table (a neighbouring dword also points into .text). The table rule added 33 vtable slots that
    the shape test rejected, e.g. `CFrontendGameComponent::Run`. One unreferenced function is still named by a data dword.
  - **Operands in referenced code:** every 4-byte window in .text that equals an unreferenced start was decoded in
    referenced code. Only 4 are real operands, all `test edx, imm` flag constants. The rest are byte overlaps inside
    other instructions.
  - **Call targets:** all 2,031 raw call targets among the unreferenced functions are called only from other unreferenced
    functions.
- **Padding:** 3.69 MB in total, including one 2.95 MB int3 block at 0x00F3FE22. Unexplained bytes: 58.6 KB, of which
  53.6 KB is inside landed rows (code the scanner does not reach, such as MMX asm).
- **Calibration:**
  - Landed unit-start rows whose catalog length equals the span: 99.67%.
  - All 39 MIDSTART/PHANTOM rows are non-starts.
  - The two hidden-helper gaps give exactly 35 starts.
  - UNLISTED_STARTS: 412 of 414 found.
  - All 38 "several functions" OVERLONG rows split.
  - Residual error bar: 77 starts strictly inside landed rows (all from data-pointer evidence) and 57 conflicts.
- **EH thunks:** 811 of the 834 are covered by no landed row, so their bytes are verified by nothing. Their parents are
  827 COMPLETE, 4 PARTIAL and 3 MISSING. The list is in `OTHER_INCOMPLETE.tsv`.

The tool does not change the dashboard, the manifest or the catalog. Whether unreferenced functions count toward the
denominator is the owner's decision.
