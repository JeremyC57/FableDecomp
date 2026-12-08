# 0x00B84B20 header overlay (B12B run 17)

## engine/CEngineSubPrimitiveRenderer.h -- FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SORTSINGLERADIX (add-only, nested in _RADIXSORT)
Copied from the repo header at run time; one new `#ifdef` inside the existing FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RADIXSORT
private section, right after RadixSort's declaration; default branch token-identical, no layout change.
- Adds the private declaration `void SortSingleRadix(const CSortElement* source, CSortElement* destination, unsigned long count,
  unsigned long radix);` = FableWin.pdb ?SortSingleRadix@CEngineSubPrimitiveRenderer@@AAEXPBVCSortElement@1@PAV21@KK@Z (0x02DB2AD0;
  one PDB name set). Retail 0x00B84B20 is its out-of-line copy (no callers).
- Parameter names: descriptive (source / destination / count / radix, the pass digit); the PDB's own were not read.
- pin_asserts: pinned 0.
