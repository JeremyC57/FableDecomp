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

| | functions | bytes |
| --- | ---: | ---: |
| complete | 55,674 of 102,127 (54.5%) | 9,586,313 of 11,086,649 (86.5%) |
| referenced, incomplete | 1,392 | 543,659 |
| unreferenced, incomplete | 45,061 | 956,673 |

- **Referenced, incomplete:** 319 of these have a manifest row. 1,073 have none: 1,012 have a second source
  (manifest-gaps.tsv or a Ghidra label) and 61 come from this scan alone.
- **Unreferenced, incomplete:** 22,909 are byte-identical to a landed function. The image's RSDS record shows it was linked
  with /DEBUG, which fits /OPT:NOREF and no COMDAT folding. That is a hypothesis, not proven.
- **Padding:** 3.69 MB in total, including one 2.95 MB int3 block at 0x00F3FE22. Unexplained bytes: 58.6 KB, of which
  53.6 KB is inside landed rows (code the scanner does not reach, such as MMX asm).
- **Calibration:**
  - Landed unit-start rows whose catalog length equals the span: 99.67%.
  - All 39 MIDSTART/PHANTOM rows are non-starts.
  - The two hidden-helper gaps give exactly 35 starts.
  - UNLISTED_STARTS: 412 of 414 found.
  - All 38 "several functions" OVERLONG rows split.
  - Residual error bar: 77 starts strictly inside landed rows (all from data-pointer evidence) and 57 conflicts.
- **EH thunks:** none of the 834 is covered by any landed row, so their bytes are verified by nothing. They are reported
  under their parent's status.

The tool does not change the dashboard, the manifest or the catalog. Whether unreferenced functions count toward the
denominator is the owner's decision.
