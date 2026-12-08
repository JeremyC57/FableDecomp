# C2B (2026-12-08): VC7.1 c2.dll's live-range split barrier rule, and 0x00A2F740 to RELOCATION_MATCH (for account B)

Agent C2B (Fable; brief BRIEF.md), run for account B's owner-relayed request (`docs/journal/2026-11/COORDINATION_LOG.md`, 2026-12-08 B->A). Diagnostic
only: A landed nothing. The three rows (0x00A2F740, 0x005F59C7, 0x00F1EED0) are B's claims.

## Result
- **0x00A2F740 C3DMeshStats::InitialiseFromFileData grades RELOCATION_MATCH as a plain compile** (agent grade, not a landing):
  `rows/00a2f740/BEST_s3.cpp` = B's c0.cpp with two existing opt-ins changed:
  - `FABLE_RETAIL_CCRC_CALC_BODY` -> `FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27` (FableWin's early-return CRC text, `if (n == 0) return seed; for ...`):
    fixes the whole register allocation, point loop included;
  - `+ FABLE_RETAIL_STLP_MAP`: fixes the frame slots (byte-neutral on c0, which is why earlier agents recorded it as a negative).
  3051 bytes, 0 bytes differ outside the 79 relocation fields, all 100 jump targets equal, the leaf's relocation symbol sequence equal to c0's.
  Not checked (the lander's job): relocation target addresses, the test, the strong same-TU copies, the stale `// Inline-budget:` line.
- 0x005F59C7: still DIFFER(2649v2652). Its first wrong decision (`textBank` priority 56 coloured before `const 0` 48) comes before any split, so the
  barrier rule does not decide it. Leads in ROWS.md.
- 0x00F1EED0: not this class (SIB operand order from a symbol-number hash).

## The rule (RULE.md; section 7 is written for docs/pipeline/MATCHING_PLAYBOOK.md)
1. When a colouring step leaves three or more candidates without a register in a function of 100 or more blocks, c2 splits them together in the
   group pass 0x107A8F54 (helper 0x10740EBC). 0x107A9634 / 0x107A9518 only handle fewer than 3 candidates or fewer than 100 blocks.
2. The pass walks blocks in layout order and groups them into regions that share a free register (block +0x54 is a set of register numbers): a block
   joins the region of the first predecessor in its predecessor list that has a region and still shares a free register; else a numbered successor's;
   else it opens a new one.
3. Barrier tuples go on every edge between two regions. The test does not read priorities, allowed sets or reference positions.
Verified by replaying the rule offline (`tools/grpsim.py`) on all ten traced group calls across three sources: region numbers, register sets and
ordered barrier sites agree exactly. How c2 orders a predecessor list was not read (observed only).

**Visible signature in retail:** two different jump targets where our compile has one (0x00A2F740: `je 0x00A2F8CA ... jbe 0x00A2F8C6`). The graders
normalise jump targets, so this was invisible; `tools/jcmp.py` compares them.

## Corrections to B12F's TERMINAL.md
- The barrier writer for this split is 0x107A8F54, not 0x107A9634 / 0x107A9518.
- Block +0x40 / +0x54 are register-number sets, not candidate ids ("the live sets do not explain it").
- Of the 38 second-split tuples only 16 list all five candidates (14 list {42, 89, 92}, 6 {42, 87, 89, 92}, 2 {92}).
- wi1 was "retail outside the point loop" only because objcmp.py masks `[esp+N]`; a frame-slot residue was underneath.

## Files
RULE.md, ROWS.md, ATTEMPTS.log (15 grade lines), tools/ (gdb scripts: grp.py / grp_host.py / grpshow.py / grpsim.py / jcmp.py and others; command
lines in tools/README.md), rows/00a2f740/ (c0, the f / v / s / m variants, BEST_s3.cpp, frame-packer notes), rows/005f59c7/b0.cpp. The agent's c2.dll
copy, objects, disassemblies and diffs hold toolchain or retail bytes and stay out of the repo.

## Suggested next steps (agent's; B's call)
1. B lands 0x00A2F740 from BEST_s3.cpp on B's own headers (R3 / strong-copy notes in TERMINAL.md).
2. RULE.md section 7 into MATCHING_PLAYBOOK.md; grp.py / grpshow.py / grpsim.py / jcmp.py into lane_tools.
3. Re-trace other parked colouring rows with grp_host.py + grpshow.py and compare retail's jump targets with jcmp.py; rows with an inlined GetCRC
   under FABLE_RETAIL_CCRC_CALC_BODY first. Treat negatives measured under a wrong split as void.
