# 0x00B84B20 CEngineSubPrimitiveRenderer::SortSingleRadix -- B12B run 17

## What made it match (symptom -> source form)
- hand428's local-model draft (221v232: loop-1 registers source/count/index and a missing alignment pad) -> FableWin's /Od statement
  order on the shared header: memset(counts) instead of a zeroing loop, the digit as a named local in the histogram and scatter
  loops, `counts[digit]++`, `index = offsets[digit]++` -- the same spelling the landed RadixSort 0x00B847D0 uses for its inlined
  passes. RELOCATION_MATCH on the first grade.

## Lessons applied
- When a sibling row expands the same code (RadixSort inlines three passes), its landed text is the first candidate.
- FableWin (/Od) shows memset vs loop and named locals directly.

## Self-check
- vt.py PASS (a copy with `offsets[value]` not incremented FAILs). vland strict: RELOCATION_MATCH PASS; one WARN
  `RELOC_NAME: __chkstk -> 00bfea30 labelled '__chkstk'`: a checker artefact. reloc_identity.sym_identity('__chkstk') returns the alias
  'alloca_probe', which then disagrees with the identical label '__chkstk' (label_agrees('__chkstk','__chkstk') is False). The symbol
  is the compiler's own stack probe and 0x00BFEA30 is landed as __chkstk (self_symbols LIBRARY_MATCH); nothing to rename.
- Pick-any: the object defines only the leaf; pickany_vs_retail.py lists nothing.
- Header opt-in: FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SORTSINGLERADIX (hdr/README.md); pin_asserts pinned 0.
- Name: FableWin.pdb only (one PDB set; Ego_r has no copy) -- used as proven per the 2026-11-30 rule.
- Grades this run: 2 (count_grades.py).
