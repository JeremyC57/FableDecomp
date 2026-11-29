# sal_round (0x00C6B240): the unit that gives retail's shape (NF497, research only; nothing lands)

## What retail and the SDK say
- **The SDK member.** CODAApi.lib member `.\Release\SalFrame.obj` (llvm-nm / llvm-objdump: symbol table and section sizes only) defines
  five functions, all in their own `.text` sections:
  - `?sal_round@@YAHM@Z`, storage class 3 (IMAGE_SYM_CLASS_STATIC, nm `t`), 0x0D = 13 bytes;
  - `_salFrameFloatToInt` (315), `_salFrameIntToFloat` (237), `_salFrameFloatToIntInplace` (307) and `_salFrameIntToFloatInplace` (219),
    all `T`.
- **Retail matches.** The sizes and order are retail 0x00C6B240 (13 bytes) / 0x00C6B260 / 0x00C6B3A0 / 0x00C6B490 / 0x00C6B5D0. The
  last four are landed under these SDK names (nf495 b2, nf496 b2).
- **Retail's 0x00C6B240 is that static.** It is `int __cdecl sal_round(float)`: a bare `fld` / `fistp dword` through a 4-byte local.
  salFrameFloatToInt (0x00C6B385) and salFrameFloatToIntInplace call it.
- **It is file-local in every SAL TU.** Thirteen CODAApi.lib release members each carry their own `t ?sal_round@@YAHM@Z`: Coda3DSource,
  CodaSource, SalFrame, SalLimiter, SalMixer, SalOpenAL3DVoice, SalRenderDisable, SalRenderHrtf, SalRenderHrtfMMX, SalRenderPan,
  SalRenderPanDelay, SalSw2DVoice and SalSw3DVoice. So it is a SalMath.h static, as `engine/SalMath.h` already models it.
- **CODAApiDbg.lib's SalFrame.obj has no sal_round symbol** (its four `T` functions only).
- **The name is one source** (the SDK release library; libpk has no PDB). It would be registered `one-source:gamecoda-sdk`, like its
  four neighbours.
- **The landed FtoL identity is wrong.** `libpk/FtoL.h`'s "Identity: FableWin.pdb ?FtoL@@YAJM@Z" points at another function:
  fablewin_obj_functions.tsv puts FableWin's only `?FtoL@@YAJM@Z` in `debug\Image.obj`, an engine TU (25 bytes), not in libpk. The
  `_FtoL` name of 0x00C6B240 is the registered descriptive `style` name (descriptive_names.tsv), not a proven one.

## HEAD today
- **0x00C6B240** (`global_FtoL_00c6b240.cpp`, MATCH, purity retail_asm) defines `extern "C" long __cdecl FtoL(float)` = `_FtoL` through
  `LIBPK_FTOL` (FABLE_LIBPK_FTOL_MACRO_ONLY).
- **0x00C6B490** (`global_ConvertFloat128BlockToIntInPlace_00c6b490.cpp`, the Option S owner of 0x00C6B260) defines the same
  `extern "C" FtoL` in its own TU, so the scalar loop keeps edx across `call FtoL`.
- **The duplicate.** Both objects define `_FtoL` strongly: the duplicate the nf496 b2 landing README records. The table has one line,
  `_FtoL 00c6b240 00c6b490`.

## The unit (retail's shape)
- **Owner 0x00C6B490** (already the owner of the S member 0x00C6B260). Replace its `extern "C" long __cdecl FtoL(float f)` with
  `static int sal_round(float value)`, the same body (`int result; LIBPK_FTOL(result, value); return result;`).
  - Place it first in the file, as now: retail order sal_round 0x00C6B240, salFrameFloatToInt 0x00C6B260, ..., 0x00C6B490.
  - Respell its two call sites, `FtoL(pfSource[i])` in salFrameFloatToInt and `FtoL(block[i])` in the 0x00C6B490 scalar loop, to
    `sal_round(...)`.
  - Two equivalent sources for the static:
    1. the row's own `LIBPK_FTOL` body (no header involved); or
    2. `engine/SalMath.h`'s landed opt-in `FABLE_RETAIL_SAL_FRAME_FLOAT_TO_INT_PASS29`, which already defines exactly this out-of-line
       static (`#pragma optimize("y", on)` around it). No row defines that opt-in today.

    Route 2 also brings sal_ftoi (forced inline, unused) and sal_gainToLevel (a non-inline static, unreferenced here; VC7.1 drops
    unreferenced statics with C4505). It needs the C++ FtoL, so the owner must drop FABLE_LIBPK_FTOL_MACRO_ONLY. Route 1 is the
    smaller change; objgate decides between them.
- **0x00C6B240 becomes an Option S thin row:** `// Leaf: ?sal_round@@YAHM@Z`, its own `// Retail-asm:` line kept (GOTCHAS p31d: purity
  counts the owner TU's helper calls for a thin row), `Option S` text, and `#include "../src/compiled/00/c6/global_ConvertFloat128BlockToIntInPlace_00c6b490.cpp"`.
  Its test stays standalone. Catalog: Module `_global`, label `sal_round`; the file name may stay.
- **Table.** `_FtoL 00c6b240 00c6b490` is deleted. A static is TU-local, so a `?sal_round@@YAHM@Z 00c6b240 00c6b490` line names a
  storage-class-3 symbol: does the table record TU-local call targets? pk_all resolves them by the grader mapping only. That needs a
  ruling (below).
- **Registry.** self_symbols `00c6b240 _FtoL MATCH FtoL` -> `?sal_round@@YAHM@Z`; descriptive_names line 994 (`_FtoL style`) ->
  `?sal_round@@YAHM@Z one-source:gamecoda-sdk`.
- **What it fixes.** The `_FtoL` duplicate goes: one TU, no external definition left.

## Checks the unit must pass (not run here: research only)
- **Grader on a static leaf.** `verify_and_land.obj_text` picks the leaf by label in `llvm-objdump -d`, and statics are labelled.
  Still, s_unit_check `--objdir` wants the Leaf as a DEF symbol of the unit object. Whether its DEF set counts storage class 3 must be
  checked; it may need a one-line tool change (coordinator).
- **The usual gates.** vland HEAD = new for 0x00C6B240 (STRICT_LEAF), 0x00C6B260 (the existing S member) and 0x00C6B490. Then objgate,
  pk of the owner's sal_round copy at 0x00C6B240, the /FORCE link (duplicates 1 -> 0 for `_FtoL`), and purity (the thin row keeps
  retail_asm through its Retail-asm line).
- **Census of `_FtoL` (sources).** Only the two rows above spell `extern "C" ... FtoL`, and the table has the one line (witness
  0x00C6B490). The 33 other includers of `libpk/FtoL.h` use the forced-inline C++ `FtoL` (`?FtoL@@YAJM@Z`, never emitted out of line
  in retail) or the `LIBPK_FTOL` macro. A compiled census (ref_scan over the 35 rows) is still owed before landing.

## Who includes libpk/FtoL.h (35 landed rows; directly, by grep of rebuild/src/compiled)
00c3ff70, 00c3ff90, 00c40f50, 00c41fb0, 00c42f50, 00c54c10, 00c57f20, 00c57f60, 00c57fc0, 00c593c0, 00c59b00, 00c5a500, 00c6a460, 00c6aef0,
00c6b050, 00c6b240, 00c6b490, 00c6b7c0, 00c6b8c0, 00c6b9d0, 00c6bae0, 00c6bdc0, 00c6be60, 00c6c000, 00c6cef0, 00c6de60, 00c6eba0, 00c705b0,
00c70f80, 00c76e90, 00c770b0, 00c77b30, 00c77fc0, 00c78150, 00c880a0.

Through `engine/SalMath.h`, six more rows include it: 00c418f0, 00c41990, 00c41a20, 00c41a70, 00c41bb0, 00c5ca60. 0x00C41FB0 includes both
headers.

## Does libpk/FtoL.h need an edit (HP pass)?
**No, not for the bytes.**
- The owner spells the static itself, with the existing `LIBPK_FTOL` macro, or takes engine/SalMath.h's landed opt-in.
- `FABLE_LIBPK_FTOL_MACRO_ONLY` stays valid. After the unit no row defines it (the owner no longer defines `_FtoL`). Leave it in or
  retire it in a header pass.

**Comment-only debt for HP3**, none of it blocking:
- the "Identity: FableWin.pdb ?FtoL@@YAJM@Z" line names an engine `Image.obj` function, not libpk's;
- "the out-of-line copies that define the C symbol _FtoL themselves (0x00C6B240)" becomes stale;
- "one copy per libpk TU" should say the copy is SalMath.h's static `sal_round`.

## Rulings this would need
1. A storage-class-3 leaf: may an Option S member grade a static symbol, and does s_unit_check's DEF set count it?
2. The table line for a TU-local callee: delete `_FtoL` and add nothing (the call is TU-internal), or record `?sal_round@@YAHM@Z`?
3. Route 1 (row-local static over LIBPK_FTOL) or route 2 (SalMath.h opt-in PASS29).
