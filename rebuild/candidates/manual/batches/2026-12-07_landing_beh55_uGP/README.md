# Landing BEH55 (2026-12-07): CDiskFileWin32::GetPosition out of line (R54-2), CDiskFileWin32::Write, the CCompressorZlib Decompress pair

Three runs land (14 rows). 0x009A3460 was held at uGP's landing recheck and re-landed alone as `..._uGPr` (ruling 6).

| record | rows | kind |
|---|---|---|
| this (uGP) | engine/CDiskFileWin32.h declares GetPosition out of line for every includer, with the body under `FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY` (owner 0x0099ABD0 only), as R54-2 ruled. 0x0099ABD0 is respelt to `?GetPosition@CDiskFileWin32@@UBEJXZ` (Ego_r + FableWin), and the made-up IAT global at 0x0143FDE8 is deleted. Nine tests that linked the former inline body now define it; their row sources are unchanged. 0x00507C30 takes the existing `FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE` | respell + header |
| `..._uGPr` | 0x009A3460: uGP's test-only re-land, with the leaf in prefix form | test |
| `..._uWR` | 0x0099AA90 respelt from the made-up `CDiskFileWriter` to `?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z`. 1 hand rewitness (`??0CStringFileArgument@@QAE@ABU0@@Z` → 0x0099AC90). T3 nf283 0x0099AA90 retired | respell |
| `..._uCZ` | 0x00A3ABE0 Decompress (BEH54's port) and 0x00A3AB00 InternalDecompress on CCompressorZlib.h, calling the PDB statics Alloc / Free (add-only opt-in `FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS`; includer proof 43 / 43 SAME). Three made-up lines deleted (`_Retail` InternalDecompress, ZlibAlloc, ZlibFree). The 7 CACompressor / CCompressorZlib slot lines landing beh53 skipped are applied after the land (all PDB names, matching the landed selves). T3 nf320 / nf321 0x00A3ABE0 retired | port + respell |

## Rulings
1. **R55-1, accepted.**
   - T3 nf283's 0x0099A960 line named the landed binder 0x0055D070 in 0x form (the landing def35 gotcha). It is re-keyed onto 0x00B2C8E0, the
     binder still on a local model, with the landed addresses written without 0x.
   - The 2026-12-03 next50 claim on 0x009A3460 (account B) is released by A under the owner's 2026-12-04 takeover. It is appended as a B line,
     because land_check keys claims on account + item.
2. **R55-2, accepted:** 0x00507C30 takes `FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE`.
   - That is retail's class shape: IsOpen is in-class in both PDBs, at slot 10, COMDAT 0x00401680.
   - The TU emits no vtable, and the object stays HEAD's.
   - R54-2's rejection of per-TU macros was about GetPosition across 25 rows. This is one row and a different member.
3. **R55-3, accepted:** identical preprocessed output (clang -E -P, with and without the header) proves the 2,371 unchanged includers. The 96
   addresses whose input changes were regraded at object level (95 identical to HEAD; 0x00507C30 per ruling 2). Those are R38-2's terms.
4. **R55-4, adopted (queued `PRIORITY beh56`):** the Ego_d statics `?InflateStream@CCompressorZlib@@0Uz_stream_s@@A` /
   `?InflateInitialised@CCompressorZlib@@0_NA` for the descriptive `g_staticInflate` at 0x013D27EC (+0x38 = 0x013D2824).
   - Unlike R54-3, the mapping is no choice among same-typed names. The class has one static z_stream_s and one static bool, and the only user is
     InternalDecompress.
   - One PDB, used as proven under the owner's rule.
   - uCZ keeps the landed name. The respell and the struct split are BEH56's.
   - The descriptive_names basis lines for 0x013D27EC and 0x013BCA00 are corrected: neither name is absent from Ego_d.
5. **R55-5, waived (coordinator): uGP's post pk FAIL on 0x00507C30.**
   - The gate reported three already-NEQ pick-any copies "not identical in HEAD and new".
   - Its HEAD baseline compiled HEAD's source against the NEW header, which `head_vland.log` grades DIFFER(7661v7661). That is the very case
     ruling 2 fixes.
   - Compiled at one path, HEAD's source + HEAD's header and the landed source + header give identical disassembly
     (`evidence/pk_00507c30_baseline.txt`).
   - The witness stage then ran alone: 63 of 63 lines reproduced, 0 missing pairs.
6. **R55-6 (coordinator): 0x009A3460 was held at uGP's landing recheck.**
   - Its self is in an anonymous namespace, and the run's RESULTS carried the agent's full `?A0x4553b1e9` spelling. The landing build hashes its
     own path.
   - It was re-landed alone as `uGPr`, with the `?A0x` prefix its source's `// Leaf:` line already uses (GOTCHAS).
   - pre / land / pk / witness OK.

## Coordinator checks
- Headers: CDiskFileWin32.h (uGP = uWR, identical copies) and CCompressorZlib.h are unchanged since the agent's worktree.
- T3: 3 lines retired, 1 re-keyed.
- land: uGP 10 + uGPr 1, uWR 1, uCZ 2.
- HAND lines applied after the land, and the hand-line gate confirms them: uWR 1, uCZ 7.
- pk: OK on uWR / uCZ / uGPr; uGP per ruling 5.
- Witness: OK on all four (uGP 63 / 63, uWR 3 / 3, uCZ 1 / 1).
- Derived slot lines: 3, all `??_E` (2 conflict with the made-up CDiskFileWin32 scalar-deleting self at 0x004016B0). None applied
  (`DERIVED_skipped.tsv`).

Tracker: exactly 6 moves.
- 0x0099ABD0 → agree_pdb.
- 0x0143FDE8 → agree_std.
- 0x00A3ABE0, 0x00A3AB00, 0x00A3A9C0 and 0x00A3AA00 → agree_pdb.

agree_pdb is now 34,048 and agree_std 5,540.

## Open (`PRIORITY beh56`)
- R55-4's inflate statics, and `?DebugMessage@@3P6IXPBD@ZA` → `m_harddiskErrorCallback`.
- 0x00B2C8E0 / 0x0055D070 (nf283).
- The R522_7 leads 0x004AFB00 / 0x004C7CF0.
- 0x005248B0.
- R54-3.
- BEH50's eight vftable leads.
- The 0x00859A20 FinishAction callers.
- The older queue lines, the scope-4 leads, and the pool (57).
