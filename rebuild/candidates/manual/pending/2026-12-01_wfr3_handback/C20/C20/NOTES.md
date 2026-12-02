# C20 (wfr3 closure pool, porter W3C20): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C20` exists yet: land_check pre stops at holds (batches/C20/evidence/land_check_shape.txt); both screens (batch
   and this folder) are OK. The lock on 0x0046311F is released (LOCKS.txt; taken twice: probe + first gates, then the Entry respell regrade).
2. T3 (batches/C20/evidence/T3_SCAN_full.txt; T3_PULL.tsv): line 695 (nf303, target 0x0046313E column 2) is answered by this batch
   (pull_and_close); line 2775 (nf374, target 0x00431ED0 column 2, row 0x0046311F column 4) stays open on its other binders
   (pull_and_restore with 0x0046311F struck).
3. RENAME_MAP.tsv is in the run dir for land_check post stage 5b (two lines, binder 0x0046311F).
4. No rulings needed (RULINGS_NEEDED.tsv is header-only).

## Result
- 30 units probed (VERDICTS.tsv, one reason each): 1 ported (u19), 8 header_lane (u2, u8, u9, u10, u11, u12, u21, u30; exact
  declarations in FOLLOWUPS.tsv C20-F1..F7, F10), 21 held, 0 not_naming. Triage: work/tri.txt (tracker dump lwm4g/post_trk, read only) and
  work/holdscan.txt (T3_PORT_QUEUE, HEADER_QUEUE, COORDINATION_CLAIMS, pending/2026-11-29_research/HOLDS.tsv, nf465 POOL_HOLDS).
- Held, by reason: the binder's own self is a stand-in (u1, u14, u23-u29; u3 / u7 / u22 / u27 / u29 are also in T3 column 2);
  whole-row migrations of header-served classes (u4, u5, u6, u15, u16, u17, u18); identity in doubt (u20); family port named
  by T3 (u13).
- One land_scripted run dir, `batches/C20/`, 1 row: 0x0046311F (u19), one unit. No relabel (catalog CSimVoicesDef::Copy unchanged).
- Tracker dry run (base then new in one session, both REPO_STABLE with one stamp; spec with the batch's own TABLE / HAND files via
  apply_tables; evidence/trkdiff_C20.txt): exactly EXPECTED_MOVES.tsv, written first (evidence/expected_written_before_run.txt):
  0x0046313E split_fixable -> agree_pdb. 0x00431ED0 narrows split_fixable 5 -> 4 spellings (same status; R513-2 narrowing). 0 new
  splits. Counts at that base: agree_pdb 32,994 -> 32,995; split_fixable 3,557 -> 3,556.

## Route (u19, target 0x0046313E CSimVoice::operator=)
- 0x0046311F CSimVoicesDef::Copy: HEAD kept a row-local `class CDefClassBase` with the made-up Copy_00431ed0 (strict
  SHARED_HEADER_AVAILABLE CDefClassBase) and a stand-in `struct SubVoices { void Copy(const SubVoices*); }` at +0x3c. New: the landed
  0x004E60EE / 0x00477288 / 0x00462B10 recipe, a local CSimVoicesDef over engine/CParentDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE,
  the RTTI direct base), calling the header's out-of-line CParentDefClassBase::operator= (0x00431ED0, already tabled under 0x00471E17),
  then `Entry = other->Entry` through the PDB CSimVoice::operator= (no engine header: a bodiless row-local declaration). The base is
  rtti_bases.tsv `.?AVCSimVoicesDef@@` -> CParentDefClassBase@0; the member is Ego_r.pdb CSimVoicesDef `CSimVoice Entry` (PDB +64 =
  retail +0x3c). A first gated draft named the member `Voice`; it was respelled to `Entry` and every gate below was rerun on that text
  (runpair, strict, name_gate, g569, laymove, objeq; the tracker spec regenerates identical, so the dry run stands; the definer link
  ran on the Voice object; the Entry object has the same defined / undefined symbol sets (syms/ regenerated) and only member names
  differ in the source, so the link sets are unchanged).
- Probe 1 DIFFER(31v31): the member landed at +0x39 (the parent is pack(1), 0x39 bytes, and an empty CSimVoice has alignment 1).
  Probe 2 adds `unsigned char _pad39[3]` -> RELOCATION_MATCH. Two statements are kept instead of the recipe's implicit
  `*this = *other` (that would also assign the pad bytes).
- Self unchanged (agree_pdb). No header edit, no overlay, no test edit.

## Gates (batches/C20/evidence)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS on both sides (vland/). Strict (r449d): HEAD HEADER_POLICY
  (SHARED_HEADER_AVAILABLE CDefClassBase) -> new RELOCATION_MATCH / PASS (strict/).
- objcmp (objcmp/0046311f.txt, SUMMARY.txt): leaf RAW_EQUAL 31/31, relocation offsets equal, `.drectve` equal, defined-symbol sets
  equal (only the leaf), undefined sets differ by exactly the two renames (syms/0046311f_diff.txt). Whole-object check
  (objeq_mapped.txt, coordinator/objeq.sh): SYMS_DIFF 4 / SECTIONS_DIFF 4 raw, 0 / 0 once RENAME_MAP.tsv is applied to HEAD: the
  R521-1 rename-only proof (the full gates were run anyway).
- Leaf `?Copy@CSimVoicesDef@@UAEXPBVCDefClassBase@@@Z` is defined by the new object (exact).
- name_gate: HEAD FAIL (7) -> new FAIL (2): both left lines are LOCAL_CLASS for the header-less CSimVoice / CSimVoicesDef (DEBT C20-D2).
- purity: genuine both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf: neq 0 HEAD and new, no copies either side (pk/).
- Definer link (expected counts written first, link_C20_expected.txt; owners 0x0046313E and 0x00431ED0 as HEAD objects): C20
  0 / 0 duplicates; HEAD unresolved the two stand-ins, new none. C20plant 1 / 1 (the planted leaf). All as stated.
- Callee pairs: differential (callee/0046311f_diff.txt: exactly the two moved pairs) and absolute (rederive.tsv: the two stand-in lines
  GONE; ??4CParentDefClassBase -> 0x00431ED0 tabled under another witness (no add, NF517); ??4CSimVoice -> 0x0046313E untabled -> add).
- Old-spelling census (census/oldspelling_census.txt; source and mangled tokens over rebuild/src, include, tests, oracles): SubVoices
  appears only in this row, its self-contained HEAD test and a RECONCILE.tsv field note; Copy_00431ed0 appears in this row and in the
  comments of 0x00477288 / 0x004E60EE (both already on engine/CParentDefClassBase.h, NF70). No other landed object emits either pair
  -> 2 deletes, 1 add (TABLE_CHANGES.tsv). HAND_TABLE_CHANGES.tsv empty.
- apply_table --dry: delete 2, add 1, misses 0, multi-target 21 -> 21 (sandbox copy and the live repo table).
- Layout (laymove r3, layout/laymove.tsv): CSimVoicesDef sub (HEAD) / Entry (new) at 60 v 60, SAME_OFFSET.
- Hash-keyed lists (hash_lists.txt): the row is in none of datum_witnesses / einit_anchors / einit_thunks; no landed row includes its source.
- Tests: none edited; the HEAD test is a self-contained model (DEBT C20-D1, R-WFB1-TEST).

## Process notes
- 0x00431ED0 (a relocation target outside the pool whose stand-in line this batch deletes) was hold-scanned separately: no line in
  pending/2026-11-29_research/HOLDS.tsv, the nf465 POOL_HOLDS, HEADER_QUEUE.tsv or COORDINATION_CLAIMS.tsv; T3 line 2775 only.
- u10 was first read as a fold; the binder body (a forwarder to the +0x90 priority stack) and its single PDB spelling make it a
  wrong catalog label instead: header_lane (C20-F10).
- The first runpair was launched with `nohup ... &` from a foreground call rather than the run_in_background tool (it finished in
  seconds; at most two compile jobs ran at any time). Later long jobs used run_in_background.
- Tools are C18's (copied, renamed to C20; tri.py pointed at the newest dump on disk, lwm4g/post_trk, since lwm4o is gone).
- Every lock, orig copy, compile and tracker step checked LANDING_IN_PROGRESS first; at most two compile jobs at a time; one tracker
  dump pair, compacted then cleaned. Compile dirs, sandboxes, objects and dumps removed with clean.py; work/ keeps only logs.
- No rm, rmdir, sleep, kill, git, or writes outside this folder.
