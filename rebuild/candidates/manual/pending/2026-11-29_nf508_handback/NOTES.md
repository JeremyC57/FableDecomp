# NF508 hand-back (2026-11-29): grouped census (R507-3), tavern unit + V5_hold, P3-shape datums, destructor pilot

**Status:** items 1-3 done (hand-back point). Item 4 blocked (F508-4: no libvorbis vendor tree under FABLE_THIRDPARTY). Item 5 not
started (F508-6).

| Batch | Rows | Verdict | Tracker dry run (same tree, catalog lines first) |
|---|---:|---|---|
| TAV (tavern unit, F507-1) | 6: self 0x005EA010 + callers 0x007D0850 / 0x007D4410 / 0x007D5730 / 0x007D6F70 / 0x007D8AB0 | ACCEPT 6 | exactly 0x005EA010 agree_unverified -> agree_pdb; 0 new splits |
| V6 (V5_hold rerun) | 1: 0x008EA220 | ACCEPT 1 | exactly 0x008EA220 agree_unverified -> agree_pdb; 0 new splits |
| V6_hold | 1: 0x007498E0 | HOLD (R502-2, F508-1) | not run |
| P4 (datum 0x013CAA28, binder 0x00406E30) | 1: 0x00406E30 | ACCEPT 1 | 0 moves, 0 new splits; the datum stays split (3 more stand-in binders F508-9, 0x009A60D0 F508-5) |
| D8_hold (dtor pilot, CLoadingMemoryFailureHandler) | 1: 0x009D5EE0 | HOLD (definer link +1, sub-shape D-e, F508-3) | not run |

Landing-ready: TAV, V6, P4 (8 rows, 8 addresses). Each run dir has rows.txt, head/payload.json (checked equal to orig/ and orig/ to
HEAD at hand-back), orig/, a `// Leaf:` line on every self row, SELF_SYMBOLS.tsv, RESULTS, UNITS, TABLE_CHANGES (TAV: 1 replace;
V6: none; P4: none, its `rewitness` to 0x00407040 is in HAND_TABLE_CHANGES.tsv because the witness is outside the run), DATUM_WITNESSES (P4: 1 line, also in ./DATUM_WITNESSES.tsv), evidence/.

## Item 1: the grouped census (CENSUS.md)
- gcen508.py groups the closure-only rows by the class's declaration as cpp preprocesses each row (equiv_check's pass). Group counts,
  stated before compiling: CTCTavernGame 6 (key A) / 10 (key B) over 9,194 closure rows, CTCNoise 1 / 1, CModeStrafe 1 / 1. The headers
  that put most rows in the class sets name the classes only in comments: 9,180 / 4,224 / 3,240 closure rows are ABSENT (no class token
  after cpp).
- **Control (both sides on one stamped tree, after the Q1 / V5 / P3 landing):** full 246 v grouped (A 110, B 112, sound 115 rows):
  member hits 3 = 3 identical, class-wide hits 114 = 114 identical, NOT_COMPILED 0, 0 files changed during the run. Content hashes in
  CENSUS.md. The control cannot exercise one-row-per-group (no closure-only row hits on either side), so the U1 census compiles the
  sound list: naming rows + every class-present closure row + one ABSENT representative (293 rows for the three classes, about 15 min
  of compile instead of NF507's ~12.7 h estimate). Rulings R508-1 (tests), R508-2 (the ABSENT rule as R507-3's form).
- TAV and V6 details: LETTERS.md. V6_hold: 0x007498E0 has a LEAF-REFERENCED NEQ strong copy of its own stand-in GetDef body (pk_all
  with `--leaf`; the `# leaf` headers checked after the coordinator's pk_all note: H = HEAD self, N = new self on every row of TAV / V6 /
  P4 / D8, all through pkgate438, which passes `--leaf`).

## Item 2: P3-shape datums (DATUMS.md)
- 0x013CAA28 first (2 binders). 0x00406E30 passes every P3 gate (P4). 0x009A60D0 is a new sub-shape S4 (another class releases the
  datum; local CCountedPointer template; the header's only writer Set -> declaration-only Reset): stop rule, route F508-5 (the stop is on record as a clang failure of a scratch copy, evidence/S4_SYNTAX.txt). 0x013CAA68 not started.

## Item 3: the destructor pilot (LETTERS.md D8)
- CLoadingMemoryFailureHandler (0 outside namers of the old `??1`, no shared-header class definition). Probe tables ALL_RETAIL with slot
  0 flipped (control flags), both added `??_G` copies pk EQ at their slot-0 addresses, leaf RAW_EQUAL, but the definer link adds one
  duplicate: the `??_G` row 0x009D8140 defines the same destructor strongly (sub-shape D-e). Held, route Option S (R508-4). I added
  slot 1 to both local models so the tables can be all-retail (R508-3).

## For the coordinator
- HOLDS.tsv (2026-11-29_research): the 0x008EA220 line (R506-3 class census) is answered by V6: close it. The 0x007498E0 line's reason
  changes to R502-2 / F508-1 (the GetDef stand-in body). The 0x009D5EE0 line (NF507 DT_hold) changes to sub-shape D-e / F508-3.
  0x005EA010 has no HOLDS line.
- P4 has a HAND_TABLE_CHANGES line (rewitness) to apply with the run; lint499 is OK on TAV, V6 and P4.
- Header read (R491-1) for TAV / V6: engine/CTCTavernGame.h:83 and engine/NCreatureMode_CModeStrafe.h:21 already declare the members
  `virtual` (the new spelling), so neither unit is a header edit (evidence/HDR_DECL.tsv); slotcheck506 OK for both (SLOT_CHECK.tsv).
- No oracle.tsv (retail bytes) in batches/, evidence/ or tracker/.

## Coordinator messages
- Q1 / V5 / P3 landed (ffe0722a1c), HP13 (9429ab609e, a82fdee50a): the control ran after the landing on one stamped tree; every batch
  was regenerated / origchecked on the tree after it (origcheck at hand-back: 0 stale in all five run dirs).
- pk_all `--leaf`: pkgate438 passes `--leaf=<Leaf>`; every pkall.tsv `# leaf` line names the row's self; the one R502-2 verdict
  (0x007498E0) stands with it.
- CTCPhysicsBase.h (4d9a92e37c): the U1 census was re-keyed (2 rows recompiled, hits identical); the control's cache is from before it
  (43 of 246 rows reach it; your equiv 0 of 782). Stayed off 0x007232E0 / 0x00723320 / 0x00723360 / 0x00724F80 and the 0x004374F0 group.
- Item 4: agreed that the keyword is in the rows; still blocked on the vendor tree (F508-4).

## Departures (RHP4-7)
- TAV's TABLE_CHANGES: I first merged HIDDEN_ADDS into it by hand (lgen507's docstring says finish does), the overlay's apply_table
  then reported `MISS dup add` and wrote nothing; I removed the adds again (F508-7). The tracker compare in tracker/compare is the rerun.
- V6 was split by tools/trim508.py (rows moved to V6_hold, deletions through clean.py).
- D8's edit and P4's edit are hand edits (pilots), recorded in the rows and LETTERS / DATUMS. D8 adds slot 1 (R508-3).
- The census compiles row sources only (R508-1); 0x00BE8E60 / 0x00BFBD80 (brief stay-off) were left out of D8's definer-link set.
- The heavy-job queues (queue1/2/4/5_508) ran serially; light reads (leafraw508, vt508, pk503 on finished objects) ran while no compile
  was running, except leafraw508 on P4 / TAV / V6 while D8's chain compiled (object reads, no compile or clang).

## Tools (tools/)
gcen508.py, census508.sh, ctl508.sh, base508.sh, chain508.sh (chain505 + rgate507), queue1-5_508.sh, trim508.py, leafraw508.py (partial
Leaf completed from the rec dump; datum renames in selfren are not selves), vt508.py (probe-table reader, weak externals resolved),
src508.py; tracker/trackdry508.sh (ns508.py). NF507's tools copied with paths / lock owner fixed.

## Locks
All released (LOCKS.txt).
