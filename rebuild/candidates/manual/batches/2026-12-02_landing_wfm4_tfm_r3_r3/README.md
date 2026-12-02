# wfm4 landing (2026-12-02): TFM follow-up R3 — table correction at 0x009901D0

Follow-up to `2026-12-02_landing_wfm4_tfm_tfm` (the TFM checker's "fix" items). Hand-back: `pending/2026-12-01_wfm4_handback/TFM/` (UNITS/TFM_R3); ruling R-WM4TFM-2 in COORDINATOR_RULING.md there.

## Changes

- **HAND table correction:** add the public QBE `_M_lower_bound` at 0x009901D0, witnessed by 0x00991350 (its row-local const `_M_lower_bound` binds it; the table had no line). The private ABE line is rewitnessed from 0x00991350, which does not emit it, to its real emitter 0x00990CD0.
- **0x0098E7D0:** comment only. The `// Inline-budget:` line now names its device (the header opt-in FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 region). Object code-identical to HEAD's.

## Move (R-WM4TFM-2)

0x009901D0 agree_std -> split_unknown 2. The landed objects already held both spellings; the uncorrected table hid one. agree_std 5,365 -> 5,364. DEBT line: binder 0x00991350 (F-WM4TFM-6).

Gates: lander 1 landed; hand 1 add + 1 rewitness, 0 misses; tracker exactly the 1 expected move; pk 0 NEQ; witness 3 of 3, control 2 of 2.

## Note

The R3 README's lander note says COORDINATION_CLAIMS lines 914 / 924 keep 0x0098E7D0 open. That is wrong: line 924 (same account and item) is `done`, and land_check keeps the newest line per item, so nothing holds the row (checker finding).

## Follow-ups still open

0x0098F0E0 stand-in binder of 0x0098EFF0 (F-WM4TFM-9); the 0x0098E770 scaffolding route for 0x0098FCA0 / 0x009906B0 (F-WM4TFM-5); `g_allocatorLock` 0x013CAA70 descriptive name (F-WM4TFM-10).
