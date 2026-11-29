# Landing p31d (2026-11-29, coordinator): 0x00C6B260 salFrameFloatToInt under ASM_RULES

Codex pass 31 held this row: its asm route was NOT_GENUINE, and the GameCODA 2.10 library route failed (one callee relocation, the CPU
detection 0x00C52E40, is another SDK build's body: 1040 bytes in the SDK against 1048 in retail). Codex could not work, so the owner
released the row to the coordinator.

## What landed
- **New shared header `rebuild/include/libpk/SalFrameFloatToInt.h`.** It holds the two hand-written SIMD loops, as
  `LIBPK_SSE2_CONVERT_FLOAT128_TO_INT` (cvtps2dq) and `LIBPK_SSE_CONVERT_FLOAT128_TO_INT` (cvtps2pi, then emms).
  - Each is a macro-wrapped `__asm` loop with a `FABLE_PORTABLE` twin, the same shape as libpk/MixKernelsSIMD.h.
  - Original-asm proof: the SDK's CODAApiDbg.lib SalFrame.obj records the inline-asm labels `sse2FtoiLoop` / `sseFtoiLoop`.
  - The MXCSR save / force-nearest / restore around each loop is plain C++ (`_MM_GET_ROUNDING_MODE` / `_MM_SET_ROUNDING_MODE`),
    not asm. The first attempt with stmxcsr inside the macro DIFFERed; the compiler picks the frame registers itself.
- **Owner 0x00C6B490** (`global_ConvertFloat128BlockToIntInPlace_00c6b490.cpp`) now also defines `salFrameFloatToInt`, in retail
  order between FtoL 0x00C6B240 and the in-place block.
- **Thin row 0x00C6B260** `global_salFrameFloatToInt_00c6b260.cpp` (Option S member, leaf `_salFrameFloatToInt`), with its own
  `// Retail-asm:` line citing the loop addresses and instructions.
- **Name:** `_salFrameFloatToInt` is the GameCODA 2.10 SDK symbol. It has one source and no PDB name, so it is registered in
  descriptive_names.tsv as one-source:gamecoda-sdk. It replaces the autoname FloatToLongConvert_Vectorized; the old name was in no
  source and no binding.
- **Dual-path test** `rebuild/tests/portable/test_SalFrameFloatToInt.cpp` (vc71-asm, vc71-dual, vc71-portable, g++ portable: all
  PASS in portable_twins_check).

## Attempts (ASM_RULES rule 4)
`ATTEMPTS_00C6B260.tsv`. It lists 12 intrinsic spellings of both loops, graded in the lane (all DIFFER, 299 to 401 bytes against 315),
and Codex's 30 plain-C++ spellings, which carry Codex's own grades (all DIFFER) and were not regraded here.

## Checks
- **Grades:** the thin row is RELOCATION_MATCH PASS under LANDVERIFY_STRICT_LEAF=1. The owner and its includers are rechecked:
  0x00C6B490 and 0x00C6B260 are both RELOCATION_MATCH PASS.
- **s_unit_check:** with `--objdir`, 208 units, 0 failed.
- **rowcheck:** the graded symbol is the leaf, no hard relocation, pk EQ, no vftable.
  - Its one strong duplicate is `_FtoL`. It is already in the owner at HEAD (0x00C6B240's row defines it too; this is existing debt,
    not added here).
- **Purity:** the thin row grades retail_asm.
  - The tools change in `crawl/purity.py`: a thin row that keeps its own `// Retail-asm:` line takes the helper calls of the owner TU
    it includes. Without it, the thin row would read `genuine`.
  - The whole landed set (57,413 rows) is unchanged under the change; only this row moves.
- **Tracker:** total +1, agree_descriptive +1, split counts unchanged (0 new splits).

## Tools
- `crawl/purity.py`: the Option S thin-row helper grade (above).
- `coordinator/s_unit_check.py`: accepts an extern "C" decorated leaf (`_name`, `_name@N`, `@name@N`) when the owner declares the
  function extern "C".

## Lead
The SDK names 0x00C6B490 `salFrameFloatToIntInplace`. It is currently descriptive (ConvertFloat128BlockToIntInPlace) and is a
name-fix candidate for the naming queue.

## Post-landing checks (2026-11-29, after the advisor review)
- **Strict headers** (`LANDVERIFY_STRICT_HEADERS=1` + strict leaf, recheck on HEAD): 0x00C6B490 and 0x00C6B260 both RELOCATION_MATCH PASS.
- **Portable build:** with `/DFABLE_PORTABLE`, the owner and the thin row both compile, and neither object holds a cvtps2dq / cvtps2pi /
  emms / stmxcsr / ldmxcsr instruction.
- **s_unit_check:** 208 units, 0 failed.
- **Rule 4 per loop:** the SSE2 loop has 12 distinct intrinsic spellings, and the SSE loop 10, i09 being i03 under /arch:SSE2. Two
  more SSE spellings were graded and added to ATTEMPTS_00C6B260.tsv: i13 DIFFER(385v315) and i14 DIFFER(412v315), which brings
  each loop to 12.
