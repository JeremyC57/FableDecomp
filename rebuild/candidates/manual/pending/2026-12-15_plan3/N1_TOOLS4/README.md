# N1_TOOLS4: gate step 1 accepts an ASM_RULES helper header and keeps banning `__asm` / `naked` / `_emit` everywhere else

Two patches against origin `838836f0f9` (`patches/`). Nothing changes until the coordinator applies them at an idle queue. Both pass
`git apply --check` on that commit, and they apply together. The test is `test_n1_tools4.sh WT [OUT]`; it prints `TEST_N1_TOOLS4_OK`
(`logs/test_n1_tools4.log`).

**Tracker moves: 0** (tools only).

## Why
- **The problem** (FINDINGS 2026-12-16, N2 round 13). Step 1 ran `grep -nE '__asm|\bnaked\b|\b_emit\b'` on every staged file, shared
  headers included.
- **What ASM_RULES allows.** Rule 3.2 and "Whole-function asm helpers" permit an isolated `__asm` in a shared header, provided it has a
  `FABLE_PORTABLE` twin and a dual-path test. No kit could stage such a header.
- **The S2_CPL workaround.** S2_CPL had to reword a comment-only hit in `engine/CEngineInternalPrimitiveBase.h`.

| patch | file | what |
|---|---|---|
| `01_asm_policy.patch` | new `coordinator/kit/asm_policy.py` | the step 1 test, below |
| `02_land_check.patch` | `coordinator/kit/land_check.sh` | step 1 collects the staged paths and runs `asm_policy.py` once after the copy loop (a header and its new portable test, staged by one kit, are both in the tree by then); the header comment names it |

The other tools kits whose patches touch `land_check.sh` (tools02, 02b, 02d, 02f, 02i, N1_TOOLS3) are already applied at `838836f0f9`, and these two apply on top of them. Checked over `pending/2026-12-15_plan3/*/patches`.

## The rule `asm_policy.py` applies
- **Row sources, behaviour tests, and every file outside `rebuild/include/`:** unchanged. It uses the same regex as the old grep, so the
  text `__asm`, `naked` or `_emit` anywhere, comments included, stops step 1 (ASM_RULES rule 5).
- **Shared headers (`rebuild/include/**`):** comments and string literals are not code, so a mention there passes (the S2_CPL case). Code
  that spells `__asm` or `naked` passes only when all six of these hold:
  1. there is no `_emit` token in the file;
  2. there is a `// Retail-asm-helper:` line;
  3. the header passes purity.py's own helper-header evidence rule (`_retail_asm(text, helper_header=True)`). That means a
     `// Retail-asm:` address and an instruction the asm contains, and no `naked` or `ret` unless a `// Retail-asm-function:` line is
     present;
  4. there is a preprocessor branch on `FABLE_PORTABLE` (the twin);
  5. every asm code line sits in a branch that `FABLE_PORTABLE` switches off. That is `#ifndef FABLE_PORTABLE`,
     `#if !defined(FABLE_PORTABLE) [&& ...]`, the `#else` / `#elif` arms of `#ifdef FABLE_PORTABLE` /
     `#if defined(FABLE_PORTABLE) [|| ...]`, or a `#define` body inside such an arm;
  6. a `rebuild/tests/portable/` file includes the header (the dual-path test).
- **Anything else stops step 1, as before.** The stop line is `CHAIN_STOP banned text (asm_policy.py; ASM_RULES)`, and the reasons
  appear above it as `path:line: reason`.

## Test (`logs/`)
- **A. Fixtures** (`fixtures/`, in a scratch root):
  - accepted: the comment-only header, and the helper header;
  - rejected: a row with `__asm` in a comment, a row with in-row asm, a test with `naked`, a header with bare asm (no FABLE_PORTABLE branch),
    a header with no helper tag, one with `_emit`, and one with no dual-path test. Each rejection prints its own reason (`A_all.txt`).
- **B. The tree at `838836f0f9`:**
  - All 80 files outside `rebuild/include/` that the old grep flags are rejected.
  - A sample of 200 rows without the text passes.
  - Of the 34 headers that spell asm, **30 are accepted and 4 are rejected** (`B_headers.tsv`). All of ASM_RULES' named examples are
    accepted.
- **C. The shared gate, end to end, in a worktree:**
  - Patched: kit T4POS, a comment line added to `engine/GFFloatToLongNear.h`, runs through to `KIT_T4POS_GATES_PASS` (`C_pos.log`).
  - Patched: kit T4NEG, a row source with `__asm` in a comment, stops at step 1 through `asm_policy.py` (`C_neg.log`).
  - Unpatched: T4POS stops at step 1, `banned text in rebuild/include/engine/GFFloatToLongNear.h` (`C_pos_unpatched.log`). That is the
    FINDINGS 2026-12-16 behaviour.

## The 4 rejected headers stay stopped, as today (for a ruling, not changed here)
- **3 headers put asm inside the portable twin.** `engine/GFGetCycleCount.h`, `engine/GFInitVectorMathCPUID.h` and `libpk/CpuIdentify.h`
  each put a `__asm {}` block (rdtsc / cpuid) inside the `fable_portable` twin, under `#elif defined(_MSC_VER)`. VC7.1 has no intrinsic for
  these, and the other compilers get `__rdtsc` / `__get_cpuid`. A `FABLE_PORTABLE` build with VC7.1 therefore still compiles that asm, so
  rule 5 above rejects it. Accepting that shape is an ASM_RULES question.
- **1 header has no dual-path test.** `engine/CEngineClothRendererSSE.h` passes every check except rule 6: no `rebuild/tests/portable/` file
  includes it.
- **Effect.** A kit that stages one of these 4 headers stops at step 1, exactly as every asm header does today.
