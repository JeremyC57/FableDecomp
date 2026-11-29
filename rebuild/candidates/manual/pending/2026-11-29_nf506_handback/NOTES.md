# NF506 hand-back (2026-11-29): virtual letters scaled, tp datum binders, F2 Option S, witness-pass follow-ups

**Status:** item 1: 84 of 94 virtual letters land now (V3 41, V4 43), 88 (94%) once V5's unscoped new-name census runs; item 2 done for 0x00436FB0 (D1) and the seven Instance-form binders of
0x013CAA40 / 0x013CAA68 (D2); the other tp datums' binders are a different shape (DATUMS.md); item 3 (F2) passes every R505-4 gate but
the stock s_unit_check's text-order check (ruling R506-1); item 4: 0x00C89BE0 as an Option S thin row of ov_read (F3), MULTI_TARGET read
(evidence/MULTI_TARGET_READ.tsv), F505-7 dropped (done by the coordinator). Items 5 not started.

| Batch | Rows | Lands on | Tracker dry run (same tree, catalog lines first) |
|---|---:|---|---|
| V3 | 41 virtual letters (4 in V3_hold: layout F506-2; 2 not generated: F506-1) | nothing further | exactly 41 agree_unverified -> agree_pdb, 0 new splits |
| V4 | 43 virtual letters | nothing further | exactly 43 agree_unverified -> agree_pdb, 0 new splits |
| V5 | 4 virtual letters (scoped old-spelling census, R497-4) | **HOLD: the unscoped new-name census (R505-1) is not run** (2,029 candidates, 1,743 uncompiled; RESULTS HOLD) | exactly 4 agree_unverified -> agree_pdb, 0 new splits |
| D1 | 0x00436FB0 (datum 0x013BA854) | R505-1 pull / restore of T3 nf374's 0x00436FB0 line (T3_PULL.tsv) | 0x013BA854 split_fixable -> agree_pdb; 0x0121DF10 / 0x01229190 standin -> agree_std |
| D2 | 7 binders (datums 0x013CAA40, 0x013CAA68) | R505-1 pull / restore of T3 nf308 (0x00414C90) | no status change, 0 new splits; both datums NARROWED (RHP7-7): 0x013CAA40 3 -> 2 spellings, 0x013CAA68 5 -> 4 (the Instance spelling gone; the stand-in globals of F505-2 remain) |
| F2 | 0x00B7EEC0, 0x00B7F3B0 (Option S thin rows) | ruling R506-1 (RESULTS HOLD) | 2 agree_unverified -> agree_pdb, 0 new splits |
| F3 | 0x00C89BE0 (Option S thin row of 0x00C8BB20) | ruling R506-2 (RESULTS HOLD) | 0x00C89BE0 split_unknown -> standin AND 0x00CA3B10 agree_unverified -> standin (shared-name rule): the reason F3 holds |

## Coordinator messages
- F505-7 is done (landing nf505_rewitness): dropped from item 4.
- NF505 S1 / V1 / V2 / HS rows are in HEAD: stayed off.
- B2 (0x00404440, 0x0042E3CE) waits on the coordinator's unscoped PClass census: left alone. 0x00436FB0 (F505-1) is mine, with an
  unscoped census of the new PClass spelling (every row whose source or test names CEngineManager's singleton, plus the includer
  closure of the headers that do; R505-1).

## Setup
- Tools copied from NF505's hand-back (agentNF505 -> agentNF506, lock owner NF506). Sandboxes from setup489.sh; symbol cache copied
  from NF505 (content-keyed). Tracker copy tracker/ns506.py (mkns502.py), regenerated before each compare.

## Departures (RHP4-7)
- Census compiles (unchanged HEAD rows, no locks, objects only) have no separate precheck, as NF504 / NF505.
- 0x0069E980's landed test (orig/tests) fails the clang precheck outside the toolchain headers ("explicit specialization of 'Get' after
  instantiation", a clang conformance check); VC7.1 `cl /Zs` passes it (work/zs_V3.log), and its HEAD grade is in the chain (RHP7-2).
- lint499 flags a "hex run" in V3's orig/tests/0069e980_test.cpp and V4's orig/tests/00b1b710_test.cpp: each is the landed test's own `SHA256` comment (the tree's file; no retail bytes),
  as NF505's V2.

- Light jobs ran beside a heavy compile job: one VC7.1 `cl /Zs` of one test (V3's 0x0069E980) and the tracker dry runs (no compiles),
  while a census / chain was running. Every compile batch (census, chain, link) ran alone, serially, in tools/queue{1,2,3,4}_506.sh.
- pkgate438.py was edited (the HEAD-leaf fix) while queue2 ran: V3 was re-graded with it by hand (pk only) and re-finished; V4 / V5 / D1 /
  F2 reached their pk step after the edit and used the fixed tool.
- V3's LEDGER line for 0x00728470 was corrected by script after the second finish (the ledger kept the first finish's HOLD; RESULTS.tsv
  has ACCEPT).
- F3's thin row is graded with its owner's CompilerFlags through a SANDBOX catalog line (work/rsroot copy only, tools/catsandbox506.py);
  the repo catalog change is CATALOG_FIELDS.tsv for the coordinator.
- HP11 landed three header batches (19:02-19:10) after queue2's sandbox refresh: the changed headers (CCombatSequenceGeneric.h,
  CScriptGameResourceObjectScriptedThing.h, CGameScriptThing.h, closure 3) are included by no batch row, test or thin owner; orig/ was
  re-checked equal to HEAD for every batch after the landing (origcheck506: 0 stale).
- 0x00436FB0's test takes `friend int main();` (main reads the member, R490-3 with the member private as in the row); D2's tests keep
  the renamed member public instead (TEST_NOTES.tsv): both compile and bind nothing in the table. One form would be tidier; noted, not
  changed after the gates ran.

## Tool fixes (all in tools/ / tracker/, handed back)
- **pkgate438.py:** the HEAD side took the NEW `// Leaf:` and, when the HEAD object did not define it, fell back to the largest function
  (0x00728470: HEAD pk read ?GetInterface@CThing, so V3's first finish held the row on "COPIES 6 -> 5"). The HEAD leaf is now mapped back
  through selfren.tsv; rerun: 5 -> 5 copies, 0 NEQ, and the row accepts. NF505's batches ran the old pkgate: a HEAD row whose largest
  function is not its self had its HEAD copy count read off another function (a report, not a gate it could have passed wrongly: the NEW
  side was always read at the new leaf).
- **mkovl504.py:** a batch row with no self_symbols.tsv line yet (0x005360B1, 0x005CC6F3 in V3) had its SELF_SYMBOLS line dropped from the
  overlay; it is now appended, as the landing does (V3's dry run moved both rows anyway, from their Leaf lines).
- **leafraw506.py** (LEAF_RAW_EQUAL by script), **slotcheck506.py** (RHP7-10 slot rule by script), **origcheck506.py** (orig/ = HEAD before
  each chain), **tpcensus506.py** (the R505-1 unscoped census set), **datum506.py / datum506g.py** (datum binder units), **thin506.py**
  (Option S thin rows on a definer), **deflink506.py** (thin-owner aware definer link), **sunit506.py** (s_unit_check with an overlay and
  the proposed SUNIT_INLINE_IMPLICIT rule), **catsandbox506.py** (one catalog field in a sandbox catalog copy).

## Definer links (RHP8-6; deflink506 + deflink504; the planted copy's strong definitions written to evidence/deflink_expect*.txt before each run, R504-8)
| Batch | HEAD -> new duplicates | planted copy: added (stated) | unread definers |
|---|---|---|---|
| V3 | 0 -> 0 | +1 (1) | 0 |
| V4 | 0 -> 0 | +1 (1) | 0 |
| V5 | 0 -> 0 | +2 (2) | 0 |
| D1 | 0 -> 0 (with the datum initializer 0x0121DF10 and the four PClass binders) | first plant (the row) +0 (0, vacuous); rerun D1r with 0x00435530: +2 (2) | 0 |
| D2 | 2 -> 2 (HEAD: CQuestManager LNK4006 in the census objects, unrelated) | +1 (1) | 0 |
| F2 | 0 -> 0 (HEAD side: the two self rows + both owners; new side: the thin objects, which ARE the owner TUs) | +1 (1) | 0 (owners compiled in queue4) |
| F3 | 14 -> 14 (HEAD: the vorbisfile slice rows' existing LNK4006 set) | +9 (9) | 0 |
- F2: each thin object equals its owner's HEAD object section for section (evidence/THIN_V_OWNER.txt: OTHER_SAME, symdelta 0, `.drectve`
  equal), so pk's copy count (10 -> 65 / 78) and rgate's definers_FAIL are the owner TU's own HEAD state read through the thin row.

## Item 2 / 3 / 4 gates (beyond the tables above)
- D1 / D2: vland HEAD = new RELOCATION_MATCH PASS; strict HEADER_POLICY both sides (RHP6-1 debt by class: the rows' local CTBaseSingleton
  models); objgate ALL_EQ under exactly the one Instance -> PClass rename per row (no other symbol changes); name_gate NO_WORSE; pk 0 NEQ;
  rgate differential / absolute PASS, definers PASS, control flags; every leaf binds its datum (PAIRS_NEW.tsv), so each row has one
  DATUM_WITNESSES line (raw sha1 of the new row, none existed). The batch linkgate's "new names defined 0/1" is the datum definer being
  outside the batch, as NF505's B2.
- Stay-off screen (tools/stayoff506.py) over D1 / D2 / F2 / F3 and the owners: T3 nf374 (0x00436FB0) and nf308 (0x00414C90) name Get's
  binders, not the datum: pull / restore (T3_PULL.tsv, R505-1). F2's rows and owners are on research HOLDS.tsv with exactly the R505-4
  route this batch runs. Everything else CLEAR.

## Final checks
- orig/ = HEAD for every batch after the locks were released (origcheck506, 0 stale). No batch row or thin owner has a
  datum_witnesses / einit_anchors / einit_thunks line at HEAD; D1 / D2 add 8 new DATUM_WITNESSES lines (DATUM_WITNESSES.tsv).
- Top-level CATALOG.tsv / CATALOG_FIELDS.tsv / DESCRIPTIVE.tsv are header only (CATALOG_README.txt): the only catalog change is F3's, held.
- Not started: item 5 (F505-3 layout holds, F505-4's caller read is answered in F506-1), the remaining tp datum shapes (F506-4), the
  MULTI_TARGET respells (F506-6: each touches a `??_7` emitter, a decision per the brief).

## Locks
All 99 NF506 locks are released at hand-back (LOCKS.txt: every row `released`). Landable now: V3 (41), V4 (43), D1 (1), D2 (7) = 92 rows;
held with every other gate passed: V5 (4, unscoped new-name census), F2 (2, R506-1), F3 (1, R506-2).
