# C25 (wfr3 closure pool, porter W3C25): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C25` exists. land_check pre passes both screens (the batch and this whole folder) and then stops at holds on the
   missing claim line, as for C17 / C19 / C21 / C23 (batches/C25/evidence/land_check_shape.txt).
2. Apply: the row 0x0091D120 (batches/C25/rows/), TABLE_CHANGES.tsv (1 delete). HAND_TABLE_CHANGES.tsv, relabel.tsv and DESCRIPTIVE.tsv
   are header-only / empty. No header change, so the pre stage grades HEAD as is. No test edited.
3. T3 line 1136 (nf311, 0x0091D0A0) is answered by this batch: T3_PULL.tsv `close`.
4. The new object gains one compiler `/alternatename` line in `.drectve` (NF531-1; the three conditions are stated in
   batches/C25/evidence/SUMMARY_GATES.txt). Nothing else in `.drectve` changes.
5. One ruling is asked (RULINGS_NEEDED.tsv C25-R1, u17): may a port change an existing /alternatename line, which NF531-1 does not cover.

## Result
- 23 units, each with a verdict (VERDICTS.tsv, one reason each): **1 ported** (u21), 21 held, 1 header_lane (u8), 0 not_naming.
- One land_scripted run dir, `batches/C25/`, 1 row: 0x0091D120 (u21), its own unit.
- Tracker dry run (base and new in one session, both REPO_STABLE 30387ddd...; spec applies TABLE / HAND via apply_tables;
  evidence/trkdiff_C25.txt): exactly the one move of EXPECTED_MOVES.tsv, written first: 0x0091D0A0 split_fixable -> agree_pdb. 0 new
  splits. agree_pdb 33,001 -> 33,002; split_fixable 3,550 -> 3,549.

## Route (u21, 0x0091D120 CAIStateGroup_MinionReactToApology::IsRunnable)
- Removed: the row-local `class CTCEntityEvents { bool GetEvent(const CEventHitBy**, const CEventFilter_None&); }` and the global
  `struct CEventHitBy` / `struct CEventFilter_None`.
- Added: `#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL` + engine/CTCEntityEvents.h (the flattened branch, as the row was not on the
  retail CThing graph), with `NEntityEvents::CEventApologyReceived` (forward) and `NEntityEvents::CEventFilter_None` (user ctor) as the landed
  sibling 0x0091D190 declares them.
- The local becomes `NEntityEvents::CEventApologyReceived* pEvent = 0;`. The PDB says the instance at 0x0091D0A0 is the ApologyReceived one;
  the stand-in's "hit by" was wrong, and the comment now says so.
- The call binds ??$GetEvent@VCEventApologyReceived@NEntityEvents@@VCEventFilter_None@2@@CTCEntityEvents@@QBE_N...@Z, which 0x0091D190
  already binds, so the target closes.
- Owner models (CAIStateGroupBase, CAIBrain, CBaseIntelligentPointer) are unchanged text (DEBT C25-D2).

## Gates
batches/C25/evidence/SUMMARY_GATES.txt lists each gate with its file. In short:
- vland RELOCATION_MATCH / PASS both sides; strict HEADER_POLICY both sides; leaf RAW_EQUAL 104/104 with the one relocation moved.
- name_gate FAIL(9) -> FAIL(7); purity genuine; pk 0 NEQ.
- Definer link 0 / 0, def 0 / 0, plant 1 / 1, all as written first.
- Census: the old token has no other emitter, so 1 delete. apply_table --dry: misses 0, multi-target 21 -> 21.
- T3: line 1136 only. Hash lists: no hit.

## Not ported (VERDICTS.tsv has one reason each)
- held, binder in T3 column 2 / 3: u1, u4, u5, u6, u9, u12, u18, u20.
- held, NF531-1 (a `drectve unit` T3 line names the callee): u13.
- held, folded instance (NF520): u11.
- held, the binder's own self needs research or a whole-row port first: u2, u3, u14.
- held, a same-TU stand-in body that the bytes depend on (only u22 was probed: the declaration-only template DIFFER 293v293; the others are
  predicted from it and from their siblings' body routes, not probed). The agreeing
  siblings all reach the instance through a header body. That route adds a gained pick-any copy that must read EQ (R524-1), on top of the
  retail class graph: u10, u15, u16, u19, u22, u23. u23 also needs the out-of-pool 0x00942EE0, which defines the same stand-in.
- held, ruling: u17 (RULINGS_NEEDED C25-R1).
- held, two T3 decisions in column 4 (a same-TU strong copy of the target's self; the vtable decision): u7.
- header_lane: u8 (FOLLOWUPS C25-F1, exact declarations).

## Process notes
- Tools are C23's, copied with the folder name changed (tools/). Added: link25.sh.
- LANDING_IN_PROGRESS was absent at every check: before setup, the locks, orig/, the probes, runpair, the HEAD-object compile, the link and
  the tracker. The repo stamp did not move between the two tracker runs.
- At most two compile jobs at a time: the u21 / u22 probes ran in parallel, everything else ran sequentially.
- Locks (LOCKS.txt): 0x0091D120 and 0x0090C1A0 were taken before their drafts and are both released.
- No rm, rmdir, sleep, kill, git, or writes outside this folder.
- Compile dirs, sandboxes, objects, HEAD objects and tracker dumps were removed with clean.py. At most one tracker dump existed at a time.
- drafts/ holds the u21 draft (= the batch row) and the u22 probe draft with its log (drafts/held_u22/).
