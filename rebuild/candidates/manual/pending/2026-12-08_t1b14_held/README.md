# T1B14 held rows (2026-12-08): tier-1b triage with the c2 inline oracle

Agent T1B14 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B14.md`), coordinator account A.
- It classified all 10 rows of T1B14_ROWS.tsv (CLASSIFY.tsv).
- One row landed: 0x0052AD00 CThingMarker::Alloc (`batches/2026-12-08_landing_t1b14_b1`). The other nine are held (HELD.tsv, NOTES.md).

## Classes
- **compile_order (1): 0x00EEA240 FollowThread.**
  - T1B3's plain drafts v2 and v4 (eea240/) compile EQ 384 (call sequence 0, 0 slot pairs) under one forced set:
    - ~CScriptGameResourceObjectScriptedThingBase on c2's budget path at every site;
    - ~CScriptThing on the budget path at the follow-exit site only.
  - Held for object mode (R-T1B13-1).
- **frame (2):** 0x00E8D2D0 (27 slot pairs) and 0x00D767F0 (8). The forces leave them unchanged.
- **source (5):** 0x00D27D20, 0x00E200B0, 0x0062D190, 0x0062CBB0 and 0x00985A60. No forced set reaches retail; the closest shapes are in NOTES.md.
- **undecided (1): 0x00986830.**
  - Retail reloads the creature after the out-of-line LowerBound call. binl hooks only inline decisions, so it cannot test this.
  - The hypothesis is that retail compiled LowerBound after this function.

## Rulings (coordinator)
- **R-T1B14-2 (per-site set):** whatever the answer, 0x00EEA240 is held for object mode, and object mode settles it.
  - The c2 budget is a running total within each function (FLAGS.tsv: it resets per function, starting at the caller's own size). So whether a
    site is expanded depends on the sites before it, and a per-site outcome is what compile order inside one function would produce.
  - An emulating device is never landed (R-T1B13-1). No row lands on the forced set.
- **R-T1B14-1 (0x00986830):** open for the object-mode work. Not blocking.

## Tools
- binl/binlf2.py: T1B13's binlf plus a per-site option (`idx`) that forces only chosen site ordinals.
- binl/trf.sh: runs it in about 16 s.
