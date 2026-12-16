# N4_ASM1: the four shared asm headers that gate step 1 rejected now meet ASM_RULES

PLAN3 kit (N4, round 1). Owner priority, 2026-12-16: "fix them", not "accept as exceptions". The rule applied is ASM_RULES as tightened:
- asm only in the branch that FABLE_PORTABLE switches off;
- a portable twin;
- a dual-path test.

The kit changes no row, table, catalog line or tracker status. It replaces five shared headers and four portable tests, and adds one test.

Gate: `KIT_N4_ASM1_GATES_PASS` at `b72a2ce6e4` (`logs/gate.log`):
- rows 0;
- step 4b: 9 includers, 0 differ;
- 0 tracker moves.

## What changed

| File | Change |
|---|---|
| `engine/GFGetCycleCount.h` | The portable twin's `#elif defined(_MSC_VER)` (VC7.1) branch held an `__asm rdtsc` block. It now returns the CRT's `clock()`. `FABLE_PORTABLE_CYCLE_COUNT_IS_TSC` is 1 where the twin reads the TSC (`__rdtsc`) and 0 under VC7.1. |
| `engine/GFInitVectorMathCPUID.h` | The twin's VC7.1 `__asm cpuid` branch is removed. Under VC7.1 the twin takes the existing no-CPUID answer: the flag is left unchanged, meaning no SSE. `FABLE_PORTABLE_CPUID_SSE_PROBE` is 1 or 0. |
| `libpk/CpuIdentify.h` | The twin's VC7.1 `__asm cpuid` branch is removed. Under VC7.1 the twin takes the existing no-CPUID answer: every register reads 0. `FABLE_PORTABLE_LIBPK_CPUID` is 1 or 0. The comment now names the landed test path. |
| `engine/CEngineClothRendererSSE.h` | Comment only: it names the new dual-path test. |
| `libpk/ReadTimeStampCounter.h` | Comment only. Its twin calls `fable_portable::GFGetCycleCount`, so its VC7.1 portable build now uses the CRT-clock fallback too. This header was not one of the four, but its test had to follow. |
| `tests/portable/test_CEngineClothRendererSSE.cpp` | **New.** Five fixed cases checked three ways: the build's path against an independent lane loop written from the instruction list, and the twin against the asm. |
| `tests/portable/test_GFGetCycleCount.cpp`, `test_ReadTimeStampCounter.cpp` | Where the twin reads the TSC, the interleaved asm <= twin <= asm check is unchanged. Where it cannot (VC7.1), the twin's own reads are checked for order. |
| `tests/portable/test_GFInitVectorMathCPUID.cpp`, `test_CpuIdentify.cpp` | Where the twin runs CPUID, asm and twin are compared as before. Where it cannot, the twin must leave the flag unchanged or read all zeros. |

**The retail branch is untouched:**
- Every `#else` (non-FABLE_PORTABLE) block and macro is byte for byte the HEAD text. Only the twin sections and the comments changed.
- Step 4b shows the 9 landed includers preprocess to identical text against HEAD's include tree.

The cloth test inputs:
- dyadic values, so every result is exact and comparisons are bit for bit;
- two cases with a repeated corner index, which check the asm's load-all / add / store-in-order semantics;
- an infinite `p2.x`, which makes lane 3 NaN.

The reference states lane 3 from the product's bits, because VC7.1 /O2 folds a written `p - p` to 0. The first run showed exactly that.

## The VC7.1 portable behaviour chosen, and why

`tools/decomp_pipeline/portable_twins_check.py` compiles every twin with VC7.1 in two modes: `vc71-dual` (/DFABLE_DUAL_PATH_TEST) and
`vc71-portable` (/DFABLE_PORTABLE). An `#error` would break both for these headers, so the coordinator's rule calls for a plain-C++
fallback.

The fallbacks follow each header's existing "no route" branch, so VC7.1 behaves like any host without the intrinsic:

- **CPUID:** the twin reports no features, exactly as on a non-x86 host. GFInitVectorMath leaves g_SSEAvailable 0, every NVectorMath
  function takes its C++ loop, and the SSE helpers' twins compute the same results either way. libpk reads all zeros: leaf 0 reports no
  leaves and an empty vendor.
- **Cycle counter:** standard `clock()` from `<time.h>`. The engine uses only differences scaled by a rate that
  GFRecalibrateFastSubFrameTimer measures against GFGetTime, so any monotonic, steady counter works. Under the VC7.1 CRT, `clock()` is
  elapsed wall time since process start in 1 ms ticks: coarse, and it wraps after about 24.8 days (32-bit `clock_t`).
  - Rejected: `QueryPerformanceCounter`. It would pull `<windows.h>` into a shared header that rows include alongside their own Win32
    stand-in types.

A VC7.1 portable build is never a retail build. Retail builds take the untouched asm branch, and every other portable compiler (VC8+,
GCC, Clang) keeps the real TSC / CPUID through intrinsics.

## Proof

1. **Step 1** (`asm_policy.py`):
   - All four headers now pass. At HEAD, GFGetCycleCount.h, GFInitVectorMathCPUID.h and CpuIdentify.h stop with "asm code outside the
     branch FABLE_PORTABLE switches off", and CEngineClothRendererSSE.h with "no dual-path test".
   - With the kit applied, all 34 shared headers that spell asm are accepted (`logs/step1_headers.tsv`; N1_TOOLS4 measured 30 of 34).
   - N1_TOOLS4's nine step-1 fixtures read as before: 2 accepted, 7 rejected (`logs/step1_fixtures.txt`). `asm_policy.py` itself is
     unchanged.
2. **The landed includers.** There are 9, not 7: the 7 that include the four headers, plus 0x00C52A80 and 0x00C52CE0 through
   ReadTimeStampCounter.h.

   | Row | Function | Regrade (with the kit) |
   |---|---|---|
   | 0x009E1C70 | GFGetFastSubFrameTimer | RELOCATION_MATCH, test PASS |
   | 0x009E24B0 | GFRecalibrateFastSubFrameTimer | RELOCATION_MATCH, test PASS |
   | 0x009E2540 | CPUAheadCounterCallback | MATCH, test PASS |
   | 0x00A5B850 | GFInitVectorMath | RELOCATION_MATCH, test PASS |
   | 0x00A9EB90 | BlendAnimations | RELOCATION_MATCH, test PASS |
   | 0x00BB1F50 | CalculateVertexNormals | RELOCATION_MATCH, test PASS |
   | 0x00C52A80 | CPUAheadCounterCallback (libpk) | MATCH, test PASS |
   | 0x00C52CE0 | MeasureCpuFrequency | RELOCATION_MATCH, test PASS |
   | 0x00C52E40 | DetectCpu | RELOCATION_MATCH, test PASS |

   - **Step 4b:** 9 includers, 0 differ (`logs/eqrows.txt`).
   - **Objects:** each of the 9 was compiled with its catalog flags at HEAD and with the kit. Every non-debug section is identical:
     name, size, raw bytes, and relocations by symbol (`logs/objects_head_v_kit.txt`).
   - **Regrade:** `logs/regrade_kit.txt` is the default regrade.
   - **Strict regrade:** under LANDVERIFY_STRICT_LEAF, 0x009E2540, 0x00C52A80 and 0x00C52CE0 read `LEAF_MISMATCH` (a C-name leaf). It
     is the same at HEAD; `logs/regrade_head_strict.txt` and `regrade_kit_strict.txt` are identical.
3. **Dual-path tests** (`portable_twins_check.py`, full run, `logs/portable_twins.tsv`): 142 PASS, 315 OK, 38 SKIPPED, 1 FAIL.
   - The five affected tests pass in vc71-asm, vc71-dual, vc71-portable and gxx-portable. The five headers pass in vc71-hdr-asm,
     vc71-hdr-portable and gxx-hdr.
   - gxx-m32 is SKIPPED: the host has no 32-bit glibc headers.
   - The one FAIL, `00b98e10_ClipSubSectionsSIMD_driver.cpp` vc71-row-dual ("output lengths differ"), is not this kit's. Its include
     tree is the driver plus `engine/CEnginePrimitiveManagerRepeatedStaticMeshesClipSubSectionsSIMD.h` (which includes only
     `<string.h>`), and neither file is touched here.
4. **The gate:** `KIT_N4_ASM1_GATES_PASS`, 0 moves (`logs/gate.log`, `logs/STEPS.tsv`).

## Files

- `stage/`: the staged headers and tests.
- `FILES.tsv`: 9 `replace` lines with HEAD sha1s, and 1 `add`.
- Empty table files.
- `land_check.sh`: the stub.
- `logs/`: the outputs above.
