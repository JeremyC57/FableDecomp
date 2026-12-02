# WM4TFM notes (wfm4, unit TFM, 2026-12-02)

## Outcome
- **Landed 2026-12-02 (lwm4f):** UNITS/TFM and NEW 0x0098E7D0. Round 3 hands back a follow-up, `UNITS/TFM_R3/`: a HAND table correction at 0x009901D0
  and a comment-only marker fix of the landed row. See "Round 3" below. UNITS/TFM_R3 landed at 06:41:50 (492bb4d94b); round 4 only
  corrects hand-back text (see "Round 4").
- **UNITS/TFM:** 7 co-rows, ready, severable. Land it first. Its gates are in `UNITS/TFM/README.md`.
- **NEW 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile:** ready (round 2, R-WM4TFM-1). Land it after the unit.
  - name_gate reads 3 FAILs. Each is a pre-existing split (0x0042A34E, 0x00464ACE, 0x009902D0) that shows (a) and (b) on its own
    and has its own DEBT line naming the binders. Every other line reads OK. See `NEW/GATES.md`.
  - Round 3: with the UNITS/TFM_R3 table correction it reads 4 FAILs. The 4th is the 0x009901D0 split, already in the objects; it has its own
    DEBT line, and R-WM4TFM-2 answered yes (06:33).

## Round 4 (verify_3, 2026-12-02)
- **State.** UNITS/TFM_R3 was landed by the coordinator at 06:41:50 (492bb4d94b) while this round read the verdict. The landed row equals
  `UNITS/TFM_R3/rows/0098e7d0.cpp` byte for byte, the test is unchanged, and reloc_bindings changed by exactly the HAND add and rewitness
  at 0x009901D0. OPEN.tsv now has `009901d0 split_unknown 2`.
- **Fix item (claims statement): the verifier is right; corrected.** Line 914 (`claimed`) and line 924 (`done`) have the same account and
  item; land_check `newest_claims` keeps the newest line per (account, item), and my own run of that logic at HEAD returns no open claim
  naming 0x0098E7D0. Round 3's "both still `claimed`, `pre` refuses the row" read the status column per line without the supersede
  rule. Corrected in UNITS/TFM_R3/README.md (Lander note), F-WM4TFM-11 and the round-3 lander-bookkeeping note below. COORDINATION_CLAIMS
  itself is not touched.
- **Stale ruling wording:** R-WM4TFM-2 was answered yes at 06:33 (COORDINATOR_RULING.md). The "asked" wording is updated in the README,
  NEW/GATES.md and these notes, and the line is removed from RULINGS_NEEDED.tsv (as R-WM4TFM-1 was).
- **Note (Inline-budget summary incomplete): accepted, not changed in the row.** The row is landed (492bb4d94b), so a comment edit now would
  be a new follow-up land for a comment only. The complete device is: the PASS30 region sets `#pragma optimize("y",off)` and
  `optimize("s",on)`, holds a FABLE_FORCEINLINE `fill_n<unsigned long*,unsigned int,unsigned long>` specialization, and wraps the
  `vector<unsigned long>::_M_insert_overflow` specialization in `#pragma auto_inline(off)`; `__copy_trivial` is FABLE_FORCEINLINE at header
  scope (fable_containers.h line 255). Recorded as F-WM4TFM-12 for the next edit of the row.
- **Note (HAND makes name_gate read one more split):** no action; it is R-WM4TFM-2's accepted move, and it is now landed.
- **Gate re-run at 492bb4d94b (06:44:05-06:44:07, no LANDING_IN_PROGRESS, HEAD unchanged across it):** name_gate on the landed row and test
  with the repo table reads NAME_GATE FAIL (4), the same lines as the round-3 HAND evidence (0x0042A34E, 0x00464ACE, 0x009901D0, 0x009902D0
  split_unknown, all with DEBT lines; every other line OK): `UNITS/TFM_R3/evidence/name_gate_new_post_landing_r4.txt`. Nothing else is
  re-run: this round changes no row, test, header or table line, and the landing applied the graded text and table lines unchanged.
- **Lock:** none taken this round (no row edit). The 0098e7d0 lock directory is absent.
- **Repo copy:** the 492bb4d94b commit carries the round-3 text under rebuild/candidates/manual/pending/2026-12-01_wfm4_handback/TFM/
  (NOTES.md line 54, FOLLOWUPS F-WM4TFM-11, UNITS/TFM_R3/README.md Lander note). Re-sync it from this folder; I did not edit the repo.

## Round 3 (verify_2, 2026-12-02)
- **State when the round started.** UNITS/TFM and NEW 0x0098E7D0 were landed by the coordinator at 06:17-06:20 UTC (lwm4f), while this
  round was reading.
  - The landed headers equal UNITS/TFM/HEADERS byte for byte.
  - The landed row equals NEW/rows except for the final newline.
  - The work/ and verify_2/work trees were cleared after the landing. So every round-3 gate was re-taken from scratch at the post-landing
    HEAD, in work/r3 (new small tools: ng_env.py, trk_r3.sh).
  - Fixes that touch the repo go in `UNITS/TFM_R3/`; UNITS/TFM and NEW/ are kept as the landed record.
- **Problem 1 (fix), the 0x009901D0 table: done in UNITS/TFM_R3/HAND_TABLE_CHANGES.tsv.**
  - Access letters checked per object, not from truncated greps:
    - 0x00991350 binds QBE (its row-local model declares a const `_M_lower_bound`; source unchanged since 2026-11-12, includes only stddef.h);
    - 0x00990CD0 binds ABE;
    - 0x009906B0 bound QBE at HEAD and binds ABE after UNITS/TFM (UNITS/TFM/evidence/callee);
    - the self is ABE.
  - The table had only `ABE ... 009901d0 00991350`. HAND adds `QBE 009901d0 00991350` and rewitnesses ABE to 0x00990CD0 (the landed emitter
    that does not move). It is a HAND file because a witness outside a run's rows would be dropped from TABLE_CHANGES (land_check).
  - Effect:
    - NEW name_gate FAIL (3) -> FAIL (4) (+0x009901D0 split_unknown; (b) holds);
    - co-row 0x009906B0 FAIL (10) -> FAIL (11);
    - tracker 0x009901D0 agree_std -> split_unknown 2, the only move.
  - The 4th DEBT line names binder 0x00991350 (F-WM4TFM-6). R-WFM4-4 (a) holds in the objects but not in the uncorrected base tracker,
    so it was asked in RULINGS_NEEDED (R-WM4TFM-2); the coordinator answered yes at 06:33 (counted on the corrected base).
- **Problem 2 (fix), 0x0098EFF0 / binder 0x0098F0E0:** DEBT and FOLLOWUPS (F-WM4TFM-9) lines added.
  - They name the respell 0x0098F0E0 needs: the PDB SetObjectPriority callee, `?Manager@CThreadedFile@@0VCThreadedFileManager@@A` for
    0x013BC870 (Ego_d carved name set only, one PDB; landed by 0x0098F090), and a real self.
  - Its current source declares only `Invoke_0098eff0` / `g_AutoTinyThunkObject_013bc870`, so the table's `?Invoke@` and
    `?g_AutoTinyThunkObject@@` lines witnessed by it look stale; a re-derive at that respell should delete them.
  - Not ported here (optional and severable under R-WFM4-4).
- **Problem 3 (fix), "impossible" wording:** reworded in DEBT (0098fca0, 009906b0) and F-WM4TFM-5.
  - Two member-function explicit-instantiation probes stop at C2248.
  - The 0x0098E770 class-template scaffolding route, paired with an `_M_upper_bound` body opt-in, is not probed. A header port is open.
- **Note, Inline-budget marker:** UNITS/TFM_R3/rows/0098e7d0.cpp rewords lines 3-4 to `<device> -- <sites; evidence>`. The device named is the header
  opt-in FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30: fable_containers.h `#pragma optimize("s",on)` region plus FABLE_FORCEINLINE
  fill_n / __copy_trivial.
  - The original sentence is kept verbatim after the `--` (the first wording at 06:23 had re-attributed the 216 B figure; it was replaced
    because that attribution was not checked). The line count is the same, so nothing shifts.
  - The final text was graded 06:31: vland ns + strict RELOCATION_MATCH PASS, test PASS; the compiled .cpp carries the new marker.
  - Object code-equal to the landed one: only `.debug$S` differs, by the work-dir path. Purity genuine.
- **Note, g_allocatorLock:** DEBT line plus F-WM4TFM-10 (find the retail name or register a descriptive line for 0x013CAA70).
- **Note, lander bookkeeping:** checked after the landing.
  - The HOLDS.tsv and UNMATCHED_ROWS.tsv lines for 0x0098E7D0 are already gone.
  - (Corrected in round 4.) COORDINATION_CLAIMS line 914 (wfm2 landing prep, `claimed`) is superseded by line 924 (same account and item,
    `done`), so no open claim names the row. F-WM4TFM-11 says so.
- **Lock:** 0098e7d0 held by WM4TFM while UNITS/TFM_R3/rows was graded, released at hand-back. No other lock taken.
- **Packaging:** a land_scripted run dir, `UNITS/TFM_R3/`. It holds:
  - rows.txt, rows/ and orig/ (HEAD source and test);
  - head/payload.json (recheck.py, no bytes);
  - RESULTS ACCEPT, UNITS, SELF_SYMBOLS and an empty TABLE_CHANGES;
  - the HAND file, EXPECTED_MOVES in the lander's format (status names without counts, as lwm4f's EXPECTED_MOVES.tsv), and T3_PULL (nf340);
  - README and evidence.
  It is used because the edited row is now a landed row, and land_all applies HAND files only from a run dir. The draft folder was moved
  to work/r3/R3_FIX_draft.
- **Gotchas met:** the coordinator cleared work/ and verify_2/work after the landing, so the round-2 tools (name_gate_env.py, trk_tfm.py,
  census.py) are gone. Round 3 re-made only what it needed:
  - work/r3/ng_env.py: the TBL hook only;
  - work/r3/trk_r3.sh: a symlink shadow with a table copy and a git-free naming_status copy.

## Round 2 (coordinator ruling R-WM4TFM-1, 2026-12-02)
- **Ruling applied:** R-WFM4-4 is read per line.
  - DEBT.tsv has one line per split, each naming the binders that opened it:
    - 0x0042A34E: 9 binders.
    - 0x00464ACE: 3 binders.
    - 0x009902D0: opened by 0x0098EB20 / 0x0098EFF0, which the unit moves; held open by 0x0098F1E0 alone.
  - The 0x009902D0 line was checked against the table: after TABLE_CHANGES the only non-std witness there is 0x0098F1E0's
    `?find@CObjectMap@@QAE?AUCObjectIterator@@ABK@Z` (`work/r2/rederive2.tsv`, HAVE line).
  - NEW is set to ready. The R-WM4TFM-1 line is removed from RULINGS_NEEDED.tsv.
  - The LOCAL_OK.tsv for the 0x0098E770 scaffolding class is accepted by the same ruling and stays in the unit.
- **Regrade at the moved HEAD:**
  - HEAD moved three times during the regrade:
    - wfr3 C15 (05:31): 0x004A2D70 plus one table delete at 0x009E4BC0.
    - wfr3 C14 (05:42): 0x004B0310, 0x008546A0, 0x008ED4D0, 0x008ED510; none of its 10 table lines names a TFM address.
    - wfm4 STAM (05:51): 0x00643CDA, 0x00645292, 0x0064546F, 0x00652FA4, 0x0057A939, and a header change in
      `stlport/fable_containers.h`. fable_map.h includes that header.
  - None of the three touched a TFM address, a TFM source, CThreadedFileManager.h, fable_map.h or CMemoryAllocator.h. STAM did
    change a header in the include closure, so the whole gate set was re-run after it.
  - The final evidence is all from that one run, after STAM, 05:53:56 to 05:57: reloc_bindings `49b425867dbb`, catalog
    `60ec55841149`, build_candidates `55e17f29c1b3`, self_symbols `63120e2c328b`, the `rebuild/include` tree `dbf53bea61b2`.
    These were pinned at the start and at the end and are unchanged (`work/r2/pin_f0.txt`, `work/r2/pin_end.txt`). No
    LANDING_IN_PROGRESS during it.
  - Results, all equal to round 1:
    - **apply_table --dry:** 11 / 6 / 1, 0 misses, 21 -> 21. The re-derive is identical.
    - **name_gate:**
      - NEW: at HEAD 6 FAILs, on top of the unit 3.
      - Co-rows HEAD -> new: 3 -> PASS, 11 -> PASS, 10 -> 1, 16 -> 1, 9 -> 7, 15 -> 14, 12 -> 10.
    - **Split census:** 10 / 10 / 10, 4 / 4 / 4 and 3 / 2 / 2.
    - **NEW vland:** ns, strict, and strict with the catalog label: all RELOCATION_MATCH PASS.
    - **Co-row vland, HEAD v new, ns and strict:** the same verdicts as round 1.
    - **Leaf and object compare:** leaf raw-equal for all 7, `.drectve` equal, no DIFF symbol.
    - **Includer objeq sample:** 9 / 9 RAW_EQUAL, `.drectve` equal.
    - **pk:** 0 NEQ, identical to round 1 apart from a per-TU `?A0x` hash.
    - **Definer link (objects rebuilt):** control 1/1, real 0. Every owner selection is Any / Any.
    - **Mutations:** all 10 FAIL, and the 3 controls PASS.
    - **Tracker:** stage 1 is exactly EXPECTED_MOVES. Stage 2 has 0 moves and 0 new splits.
    - **Purity:** genuine.
  - T3_PORT_QUEUE.tsv loses lines with every landing, so the T3_PULL line numbers were updated: nf340 is at line 2660, nf374 at
    line 2835 (queue sha1 `fbb0c3d0b3a6`). FOLLOWUPS F-WM4TFM-7 was updated the same way.
- **Gotchas met in the regrade:**
  - The landed co-rows' `// Leaf:` lines are abbreviated, and 0x009F26B0 has none. The HEAD name_gate leaf must come from
    self_symbols.tsv (`work/r2/head_leaf.tsv`); otherwise name_gate refuses the run.
  - The three rows whose strict grade is HEADER_POLICY get no strict object, so their pk_all runs on the non-strict object.
  - mutations.txt in evidence/ drops mut.py's "row grade" lines, which carry instruction bytes.
- **Locks:** none taken in round 2, because no co-row source changed. All 8 unit locks read `released`.

## Blocker at launch, re-checked at HEAD
- The wfm2 P1 draft was RELOCATION_MATCH in ns + strict (840 B). name_gate read FAIL (7):
  - 0x0042A34E and 0x00464ACE: std self spellings, pre-existing splits;
  - 0x0098FCA0 and 0x0098FE70: the typed-node return v the landed `_Rb_tree_node_base*`;
  - 0x009902D0: stand-ins in binders 0x0098EB20 / 0x0098EFF0;
  - 0x0143FE0C and 0x0143FE10: binder 0x009F26B0's stand-ins `g_clearFn0/1`.

## Names (R-WFM4-2)
- The PDB name sets hold only the Dinkumware names of these maps. No STLport `_M_find` / `_M_upper_bound` spelling exists in egor,
  fablewin or egod carved.
- So the row adopts the landed owner spelling: private, `_Rb_tree_node_base*` return, non-template `_M_find` (0x0098FE70's self),
  private `_M_upper_bound`.
- This uses opt-in `FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS` in fable_map.h.
- The header's "STLport 4.6.2 returns the typed node" comment cannot be checked on this lane. It is a lead (F-WM4TFM-1).
- 0x0098FCA0's landed self was public (QBE) from its row-local model.
  - Binder 0x00990CD0 binds it private (ABE).
  - Table census: 14 of 14 `_M_upper_bound` lines are ABE, and the siblings 0x009901D0 / 0x0098FE70 are private.
  - So the owner was respelled private. Binder 0x009906B0 follows, so NEW's pick-any `equal_range` copy is RAW_EQUAL to its
    object.
- PDB spellings now used:
  - RemoveObjectFromPendingMap `AAEXPAVCFileObject@1@@Z` (Ego_r 00AE9420 / FableWin 0300DBE0);
  - SetObjectPriority `QAEXKW4EThreadedFilePriority@@@Z` (Ego_r 00AE9D40 / FableWin 0300FF00);
  - ClearPerformanceStats `@CMemoryAllocator@@QAEXXZ` (NF161 opt-in).
- No descriptive names.

## Routes and probes
- **0x0098FCA0 owner on the header: 2 probes, both C2248.** One names the instance directly, the other goes through the map's
  `_Rep_type`: VC7.1 checks access in an explicit instantiation of the private nested CPendingObjectSortKey / CFileObject.
  - Fell back to the R522-7 access-only respell. DEBT D (0x0098FCA0); F-WM4TFM-5.
- **0x0098EFF0 header port: p1 to p5.** p1 to p3 scheduled the key store early. The STLP_MAP and sort-key default-ctor variants
  changed nothing. p4 matched once the `device` local was declared after the Priority store (landed form).
- **0x0098EB20 header port: p1, p2.** p1 kept the found iterator in a register. p2 matched with
  `FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL` (find declared only, so retail's re-read of the iterator from its frame slot
  at 0x0098EB8B is reproduced).
- **0x0098E770 header port: p1, p2, p3.**
  - p1: out-of-line definition through `REMOVE_FROM_PENDING_DECL`. RELOCATION_MATCH, but its NoDuplicates leaf collides with NEW's
    pick-any copy (the header's inline body; retail inlines it into 0x0098E7D0, same TU). Definer link: LNK2005, now the planted
    control.
  - p2 (landed): the in-class body plus the EXTRA_RULES 2026-11-20 explicit-instantiation scaffolding, which emits it pick-any.
  - p3: a function-template scaffolding to avoid name_gate LOCAL_CLASS. It does not parse on VC7.1 (C2909, C2248). So the class
    form stays, with LOCAL_OK.tsv.
- **0x0098F1E0 header port: p1 to p3 DIFFER** (207 / 203 / 191 B v 181: loop rotation, two stack slots v one).
  - Kept HEAD's model with the SetObjectPriority callee respell only. F-WM4TFM-2.
  - The PDB has `?IsObjectFinished@CThreadedFileManager@@QBE_NK@Z` (const). A const find would add a spelling at 0x009902D0.
- **0x00991350:** respelled access-only (ABE `_M_lower_bound`), then pulled from the unit.
  - pk_all shows a leaf-referenced NEQ copy, `insert_unique` 0x00990DC0 (40 v 610 B). It is the same at HEAD (R-WM4STAM-1 /
    RN-W2B-1). F-WM4TFM-6.
  - Its QBE binding was untabled, so 0x009901D0 does not move.
- **Strict RELOC_IDENTITY** on 0x0098E770 / 0x0098EB20 came from the stale catalog labels of 0x00990CD0
  (`_global::CThreadedFileManager_RemovePendingObject`) and 0x00990430 (`_unattributed::Remove_00990430`).
  - relabel.tsv gives both the std `_Rb_tree` erase names. The module string is copied from the 0x009905D0 / 0x009902D0 labels.
  - Strict was graded with a shadow FABLE_ROOT carrying only that relabel.

## Header changes (UNITS/TFM/HEADERS_TFM.diff, add-only)
- **fable_map.h:**
  - PENDING_BASE_LOOKUPS: the `_Rb_tree_node_base*` `_M_find` and a declared `_M_upper_bound`, for the PASS30 pending map.
  - OBJECT_FIND_DECL: the PASS30 find declared only.
- **CThreadedFileManager.h:**
  - CTHREADEDFILEMANAGER_SETOBJECTPRIORITY: a public declaration.
  - CTHREADEDFILE_REMOVE_FROM_PENDING_DECL: RemoveObjectFromPendingMap declared only, for the out-of-line callers 0x0098EB20 /
    0x0098EFF0.
- Two opt-ins from failed probes were removed before hand-back: an `_M_upper_bound` owner body, and a WaitForObjectToFinish
  declaration.

## Disk and operations
- **Disk:** about 100 MB free at the end. To save space:
  - the tracker sandbox moved the relabel shadow's catalog copy in, instead of copying a third catalog;
  - no record dump was written;
  - stage 2 reused the stage-1 sandbox.
- **Blocked command:** one command was blocked by the permission classifier because it began with a stray `rm -f /dev/null`.
  - That was against the brief (no rm, never /dev/null as a file argument). The command was re-sent without it; nothing was
    removed.
  - An earlier `rm -rf 2>/dev/null` with no operand (a no-op) is recorded for the same reason.
  - Compile dirs are cleaned with naming_batch/clean.py only.
- **Locks:** 0098fca0, 009f26b0, 0098e770, 0098eb20, 0098eff0, 0098f1e0, 009906b0, 00991350 held as WM4TFM, released at hand-back.
