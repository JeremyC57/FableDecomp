# Landing nf495 b2 (2026-11-29): 0x00C6B490 takes its GameCODA SDK name

- 0x00C6B490 `?ConvertFloat128BlockToIntInPlace@@YAXPAM@Z` (descriptive) becomes `extern "C" _salFrameFloatToIntInplace`, the
  GameCODA 2.10 SDK symbol (CODAApi.lib member SalFrame.obj; same function order as retail, and the same 307-byte size).
  - Only the declaration, the Leaf and the comment changed.
  - Registered one-source:gamecoda-sdk; the registry line was replaced, and the catalog and manifest were relabelled.
  - self_symbols gets its first line for 0x00C6B490.
- **land_scripted:** 1 landed. The Option S includer 0x00C6B260 regraded RELOCATION_MATCH PASS.
- **Coordinator checks:**
  - s_unit_check `--objdir` (the owner's extern "C" leaf): 208 units, 0 failed.
  - Purity: retail_asm for both rows.
  - Tracker: 0 new splits.
- Hand-back: `pending/2026-11-29_nf495_handback/`.
