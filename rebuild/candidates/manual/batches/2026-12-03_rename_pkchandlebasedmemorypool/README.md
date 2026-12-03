# 2026-12-03 rename: CHandleBasedMemoryPool_012b4098 -> PKCHandleBasedMemoryPool (account A)

**Owner (2026-12-03):** rename the libpk pool stand-in to "a name based on what the class does and naming conventions of other
classes", and change every live use. Supersedes the 2026-10-31 decision (engine name + vtable address).

**Name:** `PKCHandleBasedMemoryPool`. libpk has no PDB or RTTI, and the engine copy (0x00A01D40..0x00A03AF0) owns
`CHandleBasedMemoryPool`, so the libpk build takes libpk's own class prefix: retail's libpk source-path strings name `PKC<Name>`
files (`.\PKCAutoFile.cpp`, `.\PKCFile.cpp`, `.\PKCSemaphore.cpp`, `libpk\PKCFrallocStatic.h`; `ghidra_out/naming_corpus.txt`), and
`rebuild/include/libpk/` already holds ten `PKC*` classes. Best-guess name: 20 lines in `rebuild/oracles/descriptive_names.tsv`, basis
`style:libpk-PKC-prefix` (`DESCRIPTIVE_ADDED.tsv`). Method names stay the Ego_r.pdb CHandleBasedMemoryPool set (all 17 checked).

**What changed**
- Header `libpk/CHandleBasedMemoryPool_012b4098.h` -> `libpk/PKCHandleBasedMemoryPool.h` (guard, comment); includers respelled.
- 64 row / test files moved to `PKCHandleBasedMemoryPool_<Method>_<addr>.cpp` (`PATH_MOVES.tsv`); catalog Source / TestSource and
  funclet `#include` paths follow.
- 31 catalog relabels (`RELABELS.tsv`): module `PKCHandleBasedMemoryPool`; 0x00C286F0 catalog corrected PartialDefragment ->
  GrowFreeArea (its self; 0x00C28870 is PartialDefragment); 0x00C28AE0 catalog `CVtable_012b37fc` -> the constructor, and its
  truncated `// Leaf: ??0CHandleBasedMemoryPool` (prefix-matched the old symbol) -> `??0PKCHandleBasedMemoryPool@@QAE@XZ`.
- Token respelled in self_symbols, reloc_bindings, data_vas (vtable 0x012B4098), auto-re-candidates, functions.tsv, the row sources,
  tests and fixture, and the symbol column of the tracked NAME_FIXES_QUEUE lines. Free-text decision lines, dated batches, journals,
  naming logs and `ghidra_out/labels_libpk_pool_2026-10-31.tsv` stay as history; `ghidra_out/labels_libpk_pool_rename_2026-12-03.tsv`
  supersedes the labels.

**Proof (`logs/`)**
- 102 rows (the header includer closure + funclets) graded at HEAD and after, ns and strict: every status equal; differences are
  improvements only (0x00C286F0 and 0x00C28AE0 lose STANDIN_LEAF, two RELOC_NAME WARNs gone). 0x00C28AE0 / 0x012134E3 regraded
  alone after the Leaf fix (`c_*`).
- `objcmp.py`: every row object's non-debug sections (bytes + relocations, symbol names under the rename map) equal to HEAD in ns and
  strict; the only differing objects are test objects, by the build work-dir path in `__FILE__` strings.
- Tracker vs the previous base: exactly the 30 moves in `EXPECTED_MOVES.tsv` (18 standin -> agree_descriptive, 12 standin ->
  agree_std incl. two funclets closed with their parent); agree_pdb 33,066 unchanged.

**Not changed (separate debt):** pool-range rows that still bind other local stand-ins for the same class
(`CHandleBasedMemoryPool_Methods`, `CHandleBasedMemoryPool_Retail`, `CStackOwner_00c287e0`, `CLandscapeFreeAreaList_00c282e0`,
`SubObjectAt360`, `CHandleVector_00c28a80`; queue line 1710) or differ in signature between self and caller: 14 class-member addresses
(0x00C27E60..0x00C28C20) and 7 std helpers stay split_unknown / standin. Fixing them changes row selves or callers (T3 ports), not a rename.

**Follow-up (same day, fix commit):** `rebuild/ARTIFACT_INDEX.tsv` paths and modules mapped through PATH_MOVES; the `self_symbols.tsv`
name column of 0x00C286F0 (GrowFreeArea) and 0x00C28AE0 (constructor) corrected; the new labels file also covers 0x00C295B0, 0x00C29B30
and 0x00C29C30 (std helpers labelled with the old token in older labels files). `crawl/purity.py classify`: all 102 rows `genuine`.
The Codex next-50 pack (`pending/2026-12-03_codex_next50`) never named the class. Agent 2's held 0x00C298D0 model (coordinator scratch)
was respelled to the new class for its landing.
