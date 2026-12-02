# WM4TFM notes (wfm4, unit TFM, 2026-12-02)

## Outcome
- **UNITS/TFM:** 7 co-rows, ready, severable. Land it first. Its gates are in `UNITS/TFM/README.md`.
- **NEW 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile:** ready (round 2, R-WM4TFM-1). Land it after the unit.
  - name_gate reads 3 FAILs. Each is a pre-existing split (0x0042A34E, 0x00464ACE, 0x009902D0) that shows (a) and (b) on its own
    and has its own DEBT line naming the binders. Every other line reads OK. See `NEW/GATES.md`.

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
