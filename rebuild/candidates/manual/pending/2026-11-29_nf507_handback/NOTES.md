# NF507 hand-back (2026-11-29): Q -> U caller wave, V5 class-scoped census, destructor letters, tp-binder pilot, F3 read

**Status:** item 1: the Q -> U caller wave's tool lands (access507 `--qual-virtual`, lgen507 double rename) and Q1 passes every gate
(2 units, 4 rows); the tavern unit (0x005EA010 + 5 callers) is generated-ready but its 9,429-row class-scoped census is not run (F507-1);
V5 is rerun on today's tree (every gate PASS for all 4) and its R506-3 census is complete for 2 of its 4 rows: 0x007888B4 / 0x008728C0 land, 0x007498E0 / 0x008EA220 wait on their class census. Item 2: pilot of 3
classes, 0 land (stop rule), sub-shapes with routes (LETTERS.md, R507-2). Item 3: pilot 1 datum, 1 of 1 passes (P3, DATUMS.md), closing the datum and its Reset callee in the tracker. Item 4: read
only (F507-2: `_vorbis_ftoi@8` is EXTERNAL in all four definers, so the spelling is the defect). Item 5 (0x00B7F3B0) not started.
Item 6: both patches with tests that fail before the fix (tools/PATCHES/).

| Batch | Rows | Verdict | Lands on | Tracker dry run (same tree, catalog lines first; expectations in tracker/EXPECT_507.txt) |
|---|---:|---|---|---|
| Q1 | 4 (units 0x00556200 + caller 0x005570F0; 0x00852160 + caller / second self 0x00852FD0) | ACCEPT 4 | R507-1 (two-self unit: lint only) | exactly 0x00556200, 0x00852160, 0x00852FD0 agree_unverified -> agree_pdb; 0x005570F0 no move (already agree_pdb from its Leaf); 0 new splits |
| V5 | 2 (0x007888B4, 0x008728C0) | ACCEPT 2 | nothing further | exactly the 2 agree_unverified -> agree_pdb, 0 new splits |
| V5_hold | 2 (0x007498E0 CTCNoise, 0x008EA220 CModeStrafe) | HOLD | their R506-3 class census (4,233 / 3,264 rows, F507-6); every other gate PASS | not run (held) |
| P3 | 1 (0x00687F80, datum 0x013CAA40) | ACCEPT 1 (pilot, 1 of 1) | nothing further (RHP1-3 / RHP3-4 pick-any form) | 0x013CAA40 and 0x00413520 split_fixable -> agree_pdb; the datum's initializer pair 0x012241C0 / 0x0122A900 standin -> agree_std (chain rule); 0 new splits |
| DT_hold | 3 dtor letters (pilot) | HOLD 3 (stop rule, 0 of 3) | R507-2 (extends R487-1), F507-4 / F507-5, the 9 outside objects naming ??1CPhysicsMeshInfo@@QAE@XZ | not run (held) |

Census cache at hand-back: work/symcache507 holds 325 rows (header-aware keys); measured throughput ~0.37 rows/s (cen507 chunk 1:
250 rows in 684 s). work/cen507_pause is set; `python3 tools/cen507.py all work/cen_order.txt` resumes (F507-1 / F507-6).

## Coordinator messages
- V3 / V4 landed while I started: every item 1 caller was re-read from the tree after the notice (0x005570F0 and the five tavern
  callers now carry their U Leaf). The census cache is content-keyed (source + header closure), so nothing read before the landing is
  reused for a changed row.
- The 12 reverted letter rows (R502-2 hold) are none of my rows. pk_all ran on every row's new object (all rows are strict-debt:
  HEADER_POLICY both sides): Q1 0 NEQ, V5 0 NEQ, P3 0 NEQ (3 pick-any copies: 1 EQ, 2 NOADDR, none leaf-referenced), DT 0 NEQ.

## Setup
- Tools copied from NF506's hand-back folder (agentNF506 -> agentNF507, lock owner NF507), sandboxes from setup489.sh, NF506's symbol
  cache copied; tracker copy tracker/ns507.py regenerated (mkns502.py) in queue1 before the base run.
- New tools: cen507 (resumable, header-aware class-scoped census), refs507 / refsx507 (census -> REFS.tsv, unit rows left out),
  qualcall507 (+ selftest), access507, lgen507, rgate507 (a target respelled in the batch is compared against its new self),
  newname507 (reads the class-scoped census for DEF / UND), gen507 (no duplicate table line for a unit caller), queue1_507 / queue2_507.

## Departures (RHP4-7)
- The P3 row / test clang prechecks (two light clang runs) ran while the census compile (cen507, heavy) ran in the background; and
  the Q1 / V5 / DT landed tests were prechecked AFTER their locks were taken (the brief asks for the test first). Every precheck passed.
- rgate507 (object reads, no compile) was rerun on Q1 while queue1's V5 chain compiled.
- Hand edits: the DT and P3 rows are pilots (hand-written edits, each recorded in its LETTERS / DATUMS section); Q1 is generated.
  Q1's finish was run twice: the first finish held unit 0x00852160 on the stock new-name census (UNREAD, 1,222 header-waived sources)
  and trimmed the batch; I restored the unit's files from the finish's own Q1_hold copy, then reran newname507 + gen507 finish.
- 0x005570F0's SELF_SYMBOLS / RESULTS line was corrected by script to its landed V3 self (UAE): finalize wrote the stale HEAD
  self_symbols.tsv line (QAE, F507-3).

## Locks
See LOCKS.txt: every NF507 lock is released at hand-back.
