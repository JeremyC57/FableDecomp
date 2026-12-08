# 0x00507070 CWorldMap::BuildStaticMapGenerationVisibilityInfo -- HELD (B12A run 18)

Coordinator question (run 17 ruling): drop the `__declspec(noinline)` copy-ctor opt-in; is CArray<long>::CArray(const CArray&) an
out-of-line, non-inline function in retail (then a declaration-only opt-in gives the call)?

## Answer: no -- it is an inline function in Lionhead's header
- FableWin.pdb (llvm-pdbutil on the repacked FableWin.4k.pdb), module `debug\world_map.obj` (this row's own TU): S_GPROC32
  `CArray<long>::CArray<long>` type `(const CArray...)`, code size 28, S_FRAMEPROC flags = `marked inline`. All three CArray<long>
  ctors there are `marked inline`. The negative control of 00d886b0/HELD.md (an out-of-class LoadDataFromMarker has no `marked inline`)
  says the flag discriminates out-of-class non-inline definitions. (It does NOT discriminate user-written vs compiler-generated: the
  generated CSeaBodyDesc copy ctor / operator= and CMapDesc members in the same module are `marked inline` too.)
- So retail's call to 0x00514160 at the two CSeaBodyDesc copies inside SeaBodies.push_back is a VC7.1 inliner decision, not an
  out-of-line definition. A declaration-only copy ctor has no evidence.

## Inline controls measured (c2 decision trace, binl/, diagnostic only; a3 = HEAD PASS22 user-written copy ctor, plain C++)
- a3 graded: DIFFER(1640v1432) 58 hunks (the copy ctor inlines everywhere). a4 (noinline opt-in) regraded: DIFFER(1432v1432) 5 hunks.
- Target vector (a4 = retail's call shape): CArray copy called at both push_back sites, vector<long> copy expanded at both GetVisMaps sites,
  SeaPush/SeaOvf expanded, daSea=H0H1.
- /d2inlT10..100 (14 values) and /d2inlS5..100 (9 values) on a3: the CArray copy decision is never r=0 where it is considered
  (binl/sweep_b.log). Run 17's T/S sweeps on the implicit form were negative the same way.
- `#pragma inline_depth(2..16)` around the leaf, on a3 and on the implicit form (binl/sweep_d.log): CArray copy stays H1H1 at every depth;
  depth <= 4 only breaks other callees (daMap/daSea/resize).
- Every decision in every trace is on the heuristic (H) path. Retail's mixed treatment (the same inline callee called at two sites while
  its own body vector<long> copy is expanded at two others) is the budget-path (B) signature of 00ddd430 / 00ee91e0: compile-order family
  (EXTRA_RULES 2026-11-24 object mode). No row-local plain C++, flag or scoped pragma reproduces it; scaffolding is ruled out.

## Naming note for whoever lands it
- The repo binds 0x00514160 as ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z (reloc_bindings.tsv: 0x00F38770, 0x0051C110 and two
  local-model names). CArray<long>'s copy ctor and vector<long>'s are byte-identical COMDATs (ICF), so retail's call here may name either;
  a4's relocation names the CArray copy -> expect a RELOC_CONFLICT on vland unless the object-mode route calls the vector copy instead.

## Best source
- v/a4.cpp = differ/00507070.cpp, DIFFER(1432v1432) 5 hunks, needs the non-owner-listed noinline opt-in (not landable).
- Residue on a4: three empty-tag temporaries at frame base+6 where retail uses base+7 (0x00507089, 0x0050709F, 0x00507135; the later four
  tag uses already match), plus two identical-byte zero stores flagged by fg (0x00507179, 0x00507258).

## Added after advisor review: Lionhead's CArray::push_back layer (FableWin has CArray<CSeaBodyDesc>::push_back, 189 B, marked inline)
- Traced (binl/pb_*.txt; overlay CArray.h re-copied from HEAD + the run-17 block): HEAD FABLE_RETAIL_CARRAY_PUSHBACK and
  FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH, each on a3 (PASS22 user copy ctor) and on the implicit form. Stock: CArray copy H1 at every site
  (PUSHBACK: same vector as a3; FASTPATH: 3 copy sites, one vector<long> copy H0 inside the wrapper's vector::push_back -- not retail's
  single slot test). PUSHBACK + /d2inlT55/62/65/68/75, /d2inlS60: never r=0 for the CArray copy.
- In ~45 traces (flags, depth pragma, wrapper forms) the heuristic never declines the CArray<long> copy ctor once it is considered;
  retail declined it twice. Consistent with the budget (B) path only. Measured, not proven impossible: an object-mode TU is the test.
