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

## Pilot: landing the byte-identical lookalikes (owner: "try", 2026-12-04)

Pool: 22,900 functions with no reference found, each byte-identical to a landed function.
- 224 are not real twins. They contain a rel32 call or jump out of the body, so the same bytes reach a different callee.
- 1,711 refer to absolute addresses. 20,965 are self-contained.
- 87% are under 16 bytes. Together they repeat only 863 distinct landed bodies: `c3` 2,782×, `8b01c3` 2,177×,
  `8bc1c20400` 1,253×, and so on.

Start evidence: 18,126 have padding on both sides; 3,619 directly follow a terminator and abut the next start.

**Dry run (nothing landed).** 30 sampled addresses were given temporary `_partition_twin` manifest rows and run through
`verify_and_land.py` without `--land`, using the twin's landed source and flags. The manifest was restored afterwards.
- 29 of 30 compiled to MATCH.
- The one DIFFER was the leaf-name fallback grading the wrong symbol.
- Under `LANDVERIFY_STRICT_LEAF=1` all 30 fail on the leaf name. Each twin source defines the twin's symbol, so one name
  would serve two addresses.

**What blocks landing at scale:**
1. **Naming.** Only 21 of the 22,900 have any label, some of them `FUN_`. Neighbouring named functions share a class
   for 3,201, but class-plus-shape is not a name, and a `ret` between two CCountedPointer members says nothing about
   which member it is. Every row needs its own symbol (one address, one name), so landing means about 22,900 made-up
   names. The 2026-11-10 rule bars address-only placeholders such as `sub_`.
2. **Start evidence.** `MANIFEST_GAP_RECOVERY.md` requires an xref for a discovered start. That rule rejected this
   population, 43,780 gap starts, in 2026-08. Here the evidence would be padding and shape instead.
3. **Dashboard.** These rows would change both the numerator and the denominator of the coverage figure.

All three are owner decisions. Byte-matching itself is not the obstacle.

## Referenced incomplete functions: work queue and Alloc pilot (owner: "do these", 2026-12-04)

`tools/function_partition_queue.py` sorts the 1,091 referenced functions that have no manifest row into tiers and writes
`rebuild/manifest/function_partition/REFERENCED_QUEUE.tsv`. The name is the symbol the landed callers bind, and
it is checked against the three PDB name sets.

| tier | rows | bytes |
| --- | ---: | ---: |
| 1: one bound PDB name, under 64 B | 606 | 17,435 |
| 1b: one bound PDB name, 64 B or more | 184 | 110,312 |
| 2: bound name in no PDB set, or a stand-in | 35 | 4,744 |
| N: no binding (needs a name) | 215 | 77,598 |
| F: tail-call or padding evidence only | 27 | 7,012 |
| L: library signature (strmbase adjustor thunks) | 19 | 420 |
| X: held helper gap or conflict | 5 | 1,076 |

No binding has two symbols. 65 rows overlap `never_attempted/UNLISTED_STARTS.tsv`. The other 319 referenced incomplete
functions already have manifest rows and are tracked in UNMATCHED_NOW.

**Tier 1 is 530 `?Alloc@<Def>@@SIPAVCDefClassBase@@XZ` factories.** Their shapes:
- 218 are `new` followed by a tail jump to the out-of-line constructor.
- About 300 have the constructor inlined.

The first pilot generated 40 rows on the shared class headers, copying each class's landed-sibling preamble, and
dry-ran them under strict leaf, headers and relocs. With the manifest rows added temporarily, the result was
4 RELOCATION_MATCH, 3 DIFFER (inlined-constructor shape) and 33 SRC_FAIL. The SRC_FAIL rows hit C2259 `cannot
instantiate abstract class`: the class headers do not yet declare the CDefClassBase pure virtuals the class overrides
(Transfer, Copy, GetSizeofClass).

A second generator resolved those declarations through each header's existing opt-ins. Several class headers made
`cl.exe` spin for more than 150 s under Wine (killed), so the run did not finish. Nothing was landed, and no header or
manifest change was kept.

The work is per class: a header opt-in for the overrides, the constructor declared out of line or modelled inline,
and a behaviour test. It suits chunked agents better than one generator.
