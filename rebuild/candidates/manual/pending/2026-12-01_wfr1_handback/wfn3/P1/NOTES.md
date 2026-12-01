# WN3A — wfn3 POOL_1 (F-B1-4, F-B1-5, F-B1-3; 12 pool addresses) — 2026-12-01, HEAD 15be84dc4f

Verdicts (VERDICTS.tsv; every address probed with a compile): **ported 3 pool rows + 4 co-rows / header_lane 9 pool rows**.

| item | ported (batch N1) | header_lane (ready, overlay-proven) |
|---|---|---|
| F-B1-5 | 0x0042D9A0 | - |
| F-B1-4 | 0x00453BA8 (+ co-row owner 0x0045264E) | 0x00453AF9 0x004563AD 0x004E0529 0x004E0DCF 0x004E0FB2 0x004E30AC 0x004E3E6D |
| F-B1-3 | 0x004DF9CC (+ co-rows 0x004DA5E2, 0x004DF9EF, 0x004DA5FE) | 0x004E108C 0x004E2D89 (one unit with owner 0x004E1105) |

Tracker dry run (same tree, REPO_STABLE): **agree_pdb 32,809 -> 32,812**, rtti_identified 1,971 -> 1,969, split_fixable 3,668 -> 3,669,
split_unknown 6,182 -> 6,180; exactly the moves written before the run (tracker/expected_written_before_run.txt), 0 new splits, no split
gains a spelling.

## What I found, item by item
- **F-B1-5 (0x0042D9A0).** engine/CDefPointeeBase.h serves as it is: a qualified `~CDefPointeeBase()` call in an anonymous-namespace
  harness expands the header's inline destructor, its vftable store makes VC7.1 emit `??_7CDefPointeeBase@@6B@` and with it
  `??_GCDefPointeeBase@@UAEPAXI@Z`, the leaf (36 / 36 raw-equal to HEAD's object). The object DEFINES ??_G (Ego_d carved names: one PDB)
  and its vftable references ??_E (FableWin), so the self is ??_G and the slot pair is spelled ??_E; the tracker folds the two.
- **F-B1-4.** No rename-only respell exists for these binders: the callee `??1C<X>Def@@UAE@XZ` is an implicit virtual destructor, so
  only the header class can name it; a cast of the stand-in `this` / `void*` is the 0x00815C40 / 0x0085ECF0 pull. The checkable form is
  the compiler-generated `??_GC<X>Def` of the header class, which VC7.1 emits only beside the vftable, i.e. in a TU that constructs the
  class. That needs a concrete class. Only engine/CHitLocationsDef.h declares the three overrides (Transfer / Copy / GetSizeofClass);
  the other seven headers leave the class abstract -> header_lane with exact opt-in text (ov/rtti/engine/) and ready drafts.
  The TU also emits a pick-any `??0C<X>Def@@QAE@XZ` (the implicit default constructor), and the landed ctor rows define that symbol
  strongly on row-local classes: a new LNK2005. So the ctor row is the unit's owner (it becomes the implicit constructor of the header
  class, byte-equal: pk EQ at all 8 ctor addresses) and the ??_G row is its Option S thin row (the landed 0x0044F65A pattern).
  I did not use 0x00459AA2's `delete new X(*p)` harness: its implicit copy constructor gains `??0?$vector@J..@ABV01@@Z`, NEQ at both of
  its table addresses (NF559-1). `delete new X;` gains nothing that reads NEQ (RN-WN3A-3).
- **F-B1-3.** The pooled unit cannot land whole. 0x004E2D89's only rule-conforming respell is the ??_G of the header class
  CTavernGameShoveHaPennyDef, whose header lacks the Transfer / Copy overrides (the emitted vftable would bind CTavernGameDef's):
  header lane (F-WN3A-2, overlay-proven with owner 0x004E1105). Without that respell 0x004E108C's new PDB self would be a new split.
  What lands now is the callee half, as two units: {0x004DF9CC, 0x004DA5E2} and {0x004DF9EF, 0x004DA5FE}. The two vector destructors
  take their FableWin `std::vector<..>::~vector` selves (narrowings). Their own callees, the __fastcall range destructors
  0x004DA5E2 / 0x004DA5FE, were landed under stand-in selves, so the header binding `??$__destroy_aux@PAV<T>@@@std@@YIX..` would have
  been a real name on a stand-in target (R499-2, the very reason wfb1 held 0x004E108C): they are co-rows, explicit instantiations of
  the header `__destroy_aux` (MATCH). After N1 the later header-lane unit has no stand-in callee left. RN-WN3A-1 asks about an
  interim form of 0x004E2D89 I built and did not hand to land.
  wfb1's 0x004E108C draft needed two more opt-ins (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE, .._DESTROY_AUX_FASTCALL_DECL): as
  saved, its pick-any ~vector<CPrizeScoreDef> copy called a cdecl __destroy_aux and would have read NEQ at 0x004DF9CC.

## Run dir batches/N1 (land_scripted; 7 rows, 4 units; RESULTS.tsv verdict ACCEPT x 7)
Units (UNITS.tsv): 0042d9a0 | 0045264e (owner) + 00453ba8 (kind S) | 004df9cc + 004da5e2 | 004df9ef + 004da5fe. The four units are
independent of each other. No header edit. One edited test (tests/004da5e2_test.cpp: the HEAD test linked the row under its old
symbol); the other six HEAD tests are standalone and unchanged (D-WN3A-4). orig/ cmp-equal to the working tree (orig_cmp.txt).
relabel.tsv: the four std rows (catalog `_global::StdList_Dtor_..` / `DestroyRange_Elem0x30_..` -> std::vector<T>::~vector,
std::__destroy_aux<T*>); with it vland's `RELOC_NAME .. labelled DestroyRange_Elem0x30_..` warning on the two vector rows goes.
Gates (batches/N1/evidence/):
- **vland --recheck-landed HEAD v new** (vland/vland_N1{h,n}.txt): RELOCATION_MATCH PASS x 5 and MATCH PASS x 2 (the relocation-free
  __destroy_aux rows) on both sides; the new graded symbol of every row is its `// Leaf:` (WINS lines), and llvm-nm shows each Leaf
  defined by its new object (SUMMARY.txt `defined=[..]`).
  The thin row 0x00453BA8 was graded with FABLE_HDR_OVERLAY (new side only) resolving its `../src/compiled/..0045264e.cpp` include to
  the new owner (tools/PATCHES/README.txt, F-WN3A-7); in the working tree the include resolves by itself. s_unit_check.py on the
  dry-run tree with the new objects: `OK owner 0045264e .. members 00453ba8 .. (DEF ok)` (s_unit_check.txt).
- **strict r449d** (vland/strict_N1{h,n}.txt): HEAD HEADER_POLICY x 3 (0042d9a0, 0045264e, 00453ba8) + PASS x 4 -> new PASS x 7.
- **leaf compare** (objcmp/, maskcmp/, SUMMARY.txt): RAW_EQUAL and RELOC_OFFSETS_EQUAL on all 7 (36, 29, 28, 35, 28, 35, 28 bytes);
  maskcmp MASKED_EQUAL with the relocation renames listed. `.drectve` equal on 5; 004df9cc / 004df9ef gain the compiler's
  /alternatename line of the declaration-only `std::__destroy_aux` (D-WN3A-6: NF531-1's three conditions checked; the landed
  0x005BC0D3 has the same line).
- **pk_all --leaf** on every new object, HEAD objects too (pk/, pk_addrs/SUMMARY.txt): 0 NEQ, `# leaf` = each self. With --addrs for
  the names no table line carries yet: ??_GCDefPointeeBase EQ 36 / 36 at 0x0042D9A0, ??1CHitLocationsDef EQ 31 / 31 at 0x00453BC4
  (leafref y / reach y from the ??_G leaf), ??0CHitLocationsDef EQ 29 / 29 at 0x0045264E, ??_GCHitLocationsDef EQ 28 / 28 at 0x00453BA8,
  ??1vector<long> EQ at its table address 0x00CD2D0B. Everything else is NOADDR, leafref n / reach n (R524-1). The vector rows call
  __destroy_aux as an undefined symbol (no copy).
- **name_gate like for like** (name_gate/): FAIL(5) -> PASS, FAIL(3) -> PASS, FAIL(3) -> PASS; the vector rows FAIL(4) -> FAIL(2), the
  __destroy_aux rows FAIL(2) -> FAIL(1). What remains: 0x004DA5E2 / 0x004DA5FE are still split_unknown targets (other landed binders
  keep stand-in spellings: F-WN3A-4) and the catalog label line that relabel.tsv corrects. Not worse anywhere.
- **laymove r3** (layout/laymove.tsv, 11 lines, all numeric): 5 member lines SAME_OFFSET (0045264e `m_data` 40 -> `HitLocations` 40; the
  vector rows' stand-in `resource` 0 / `reader` 4 -> `_M_start` 0 / `_M_finish` 4); 3 sizeof lines equal (CHitLocationsDef 52 = 52; the
  __destroy_aux rows' element, whose sizeof is the loop stride, Elem 48 = CPrizeScoreDef 48 = CShoveHaPennyRegionDef 48). 3 sizeof
  lines DIFF, each a HEAD stub truncated after the last member the row reads against the full header class (NF531-2; no sizeof use
  in those rows, leaves raw-equal; layout/SIZES.tsv gives the header assert and the Ego_r derivation, RN571-4): 0042d9a0 4 v 28
  (D-WN3A-2; the vfptr, the one touched member, has no name to give a member line) and the two vector rows 8 v 12.
- **vftables** (slots/, vt_definer_sets.txt; witness501s slots_obj + derive against the dry-run table and records): the new objects emit
  ??_7CDefPointeeBase@@6B@ (10 slots; 0042d9a0, 0045264e, 00453ba8) and ??_7CHitLocationsDef@@6B@ (25 slots; 0045264e, 00453ba8), each
  resolved to its retail vftable (0x01230BA0, 0x01232CB4). 80 slots read: 66 slot_match_exact (the symbol is the target's self), 2
  self_target, 12 = 6 pairs x 2 objects whose target self is a stand-in (CDefClassBase slots 10 / 14 / 15 / 16 / 24 and Copy
  0x00454993): withheld (R527-1), D-WN3A-1, F-WN3A-3 (slots/SLOT_TABLE_CHANGES_1.tsv is the derive output, NOT applied).
- **definer link with planted control** (link_N1_expected.txt written first; link_N1.txt, link_N1plant.txt): HEAD 1 duplicate (the shared
  stand-in self of the two vector rows), new 0; with the plant HEAD 2, new exactly 1 (the planted harness symbol). The only landed row
  outside the run whose self the units gain is 0x00453BC4 (??1CHitLocationsDef, pick-any on both sides): in both sets.
- **callee pairs** differential (callee/*_diff.txt) and absolute (callee_abs.txt against the dry-run records: every new pair's symbol is
  the target's self; only the two vftable data symbols print, as PDB-named targets with no landed row).
- **table**: re-derive of every HEAD line the 7 rows witness and every new pair (below); apply_table --dry on TABLE_CHANGES,
  HAND_TABLE_CHANGES and both together: misses 0, multi-target 21 -> 21 (apply_table_dry.txt).
- **old-spelling census** (oldspelling_census.tsv = compiled symbol census of the landed retail callers, callers.txt = the E8 / E9 scan):
  ?CHitLocationsDef_dtor: 0x00453BA8 is the only caller of 0x00453BC4 -> deleted. ?g_vtable@@3PAPAXA -> 01230ba0: 25 other landed
  objects emit it -> rewitnessed to 0x0042DAB0 (HAND). ?AutoTinyFinishRead_004da5e2 / _004da5fe: 0x004EABC2 / 0x004EAF10 still emit
  them -> rewitnessed (HAND).
- **hash-keyed lists** (hash_lists.txt): no row's HEAD row_sha1 is in any oracle or naming list. **purity** (purity.tsv): genuine ->
  genuine x 7. **includers** (includers.txt): no landed row includes any of the seven files (the thin row is in the run).
- **PDB attribution** (pdb_sets.tsv, exact-field greps of the three sets): ??_GCDefPointeeBase Ego_d carved only; ??_GCHitLocationsDef
  FableWin only; ??0CHitLocationsDef Ego_r + FableWin; the two vector destructors FableWin only: one-PDB or better, no descriptive line.
  The two __destroy_aux selves are in no PDB set and std-scoped (NF530-7; landed precedent 0x0056DBF0, agree_std): DESCRIPTIVE.tsv
  lists them as informational lines, not for registration.
- **tracker** (tracker/): base and N1 sandboxes on the same tree (trk_sandbox_wn3a.py = trk_sandbox25 + the batch's own table files
  through apply_table; REPO_STABLE both). My base's totals equal the coordinator's lwb1 after.json, which the final per-address diff
  uses (trkdiff_N1.tsv); no record dump is kept. 5 status moves = EXPECTED_MOVES.tsv; 4 spelling-only changes (0x0045266B / 0x0046C6E0
  gain the slot witness; 0x004DA5E2 / 0x004DA5FE swap their stand-in self for the header spelling at the same count, 4 and 3).
- **T3** (T3_PULL.tsv, evidence/T3_SCAN.txt: every column, with and without 0x, 43 addresses = rows, HEAD and new relocation targets,
  table-change targets and witnesses, the two vftables and their 35 slot targets): no line names a row of the run in any column; seven
  lines name a relocation or slot target (pull_and_restore).
- **lander shape** (land_check_shape.txt: land_check.py's screen, results and holds stages run by import, without its git calls):
  screen OK (run dir and the hand-back folder), RESULTS OK, holds = only the coordinator's own open claim `wfn3 pool 1` (three pool
  rows); no T3 line in columns 2 / 3, no live lock.

## Table (TABLE_CHANGES.tsv 7 lines, HAND_TABLE_CHANGES.tsv 4 lines)
- unit 0042d9a0: HAND rewitness (?g_vtable@@3PAPAXA, 01230ba0) -> 0042dab0; HAND add (??_ECDefPointeeBase@@UAEPAXI@Z, 0042d9a0), witness
  the landed 0x00453B15 - the R527-1 slot pair, to be applied only with this unit (RN-WN3A-4). The unit's three leaf pairs are tabled
  under other witnesses (NF517).
- unit 0045264e: delete the stand-in dtor line; add (??1CHitLocationsDef, 00453bc4), the three slot pairs with a PDB-self target
  (slot 0 ??_E -> 00453ba8, 18 Transfer, 20 GetSizeofClass). The owner's HEAD line (??_7CHitLocationsDef@@6B@, 01232cb4) reproduces.
- units 004df9cc / 004df9ef: add the header __destroy_aux pair (= the co-row's new self); HAND rewitness of the AutoTiny line.

## Census of the ??_7CDefPointeeBase@@6B@ emitters (evidence/vt_census/, README.txt there)
3,705 landed rows compiled at HEAD: all 210 rows whose retail body holds 0x01230BA0; of the 6,053 rows that name the def macro or the
class, 783 consecutive rows in full, the 1,420 others that pass a source test and a 1-in-12 control; of the 3,119 rows that reach the
macro only through a header, the 550 that pass the test and a 1-in-6 control. 149 emitters: 126 with the ??_E slot (103 of them with
the retail 36-byte ??_G copy), 23 with a row-local slot spelling. Both controls (742 rows): 0 emitters. 46 debt rows in DEBT_ROWS.tsv
(R525-1; F-WN3A-6). The scope is not every landed row: RN-WN3A-5.

## Things the coordinator should know
- **Slips.** (1) One census resume was started with a shell `&` instead of run_in_background (it ran census_loop.sh, a compile-only
  loop, and stopped on my pause file; every other long job used run_in_background). (2) A `source env.sh` in the middle of one command
  line changed directory to the repo and a following `mkdir -p .. work/laydump` created the EMPTY directory
  /home/user/FableDecomp/work/laydump (the untracked work/ tree; nothing else was written there; I cannot remove it under the no-rm
  rule: please remove it). (3) An early probe (004df9ef with a wrong include) hung in cl.exe until vland's own timeout.
- I did not run land_check.py itself: its stale stage calls git, which a porter must not run. Its other pre stages are in
  land_check_shape.txt.
- 0x00846100 graded DIFFER(687v686) at HEAD in the census compile (catalog flags through nf.py compile_one): not one of my rows, not
  investigated; worth a recheck.
- The harness functions are anonymous-namespace (per-object ?A0x hash): the owner and its thin row do not collide.
- work/ is emptied (objects, sandboxes and the tracker dump are gone); the tracker run logs are tracker/{base,N1}_run.log.
- Locks: all 16 released (LOCKS.txt).
