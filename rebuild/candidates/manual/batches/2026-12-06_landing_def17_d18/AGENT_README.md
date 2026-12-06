# runs/d18 (agent DEF17, 2026-12-06): PRIORITY def18, 0x0067BFB0 + 0x004AB420 (2 port rows)

land_scripted run dir, worktree wt_DEF17 (HEAD 81d9989781). One header change: stlport/fable_containers.h, an add-only opt-in
FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE (ruling 2 of landing_def16_d17). Apply it as the unified diff `fable_containers_LIST_BASE_CTOR.diff`
(against the main tree, which equalled the worktree copy at hand-back), never as the whole file: BEH20 holds a separate `_BITSET_CTOR` block in the
same file. HEADERS/stlport/fable_containers.h is the full overlay copy used for grading. Land the two rows in one commit with the header diff,
TABLE_CHANGES (2 deletes), relabel.tsv (2 lines) and the HAND_TABLE_CHANGES rewitness.

- **0x0067BFB0** `?TransferReactionMatchList_0067bfb0@CPersistContext@@QAEXPAUCReactionMatchList@@@Z` (descriptive, row-local list / traits stand-ins) ->
  `??$Transfer@V?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@CPersistContext@@QAEXAAV?$list@...@std@@@Z`, the TLC one-argument
  Transfer<T> (DEF15 ruling 3) over engine/CPersistContext.h FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY: DEF16's held draft plus the new
  opt-in. The traits' DefaultVal list is built as retail builds it: malloc the head, self-link it, then store it (no `_M_node(a, 0)` null store first).
  The opt-in spells the constructor as `_M_node(allocator<_List_node<_Tp> >(), _M_create_head())` with a static helper `_M_create_head()` (allocate +
  self-link): **an invented helper name** (STLport has none; the row emits a 16-byte unreferenced pick-any COMDAT
  `?_M_create_head@?$_List_base@PAVCReactionMatch@@...@SAPAU?$_List_node@...@XZ`, pk NOADDR). Ruling 2 granted "a ctor with no null store", not this
  form; RULINGS_NEEDED 1 asks whether the helper is acceptable or should be spelled another way. Fixes T3 nf374 line `0x006782B0` (binder 0x0067BFB0).
- **0x004AB420** `??1?$list@UT_004ab420@@@std@@QAE@XZ` (row-local list over a placeholder element) -> `??1?$_List_base@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAE@XZ`,
  an explicit instantiation of stlport/fable_containers.h's default ~_List_base (the landed 0x0042ABCA form; /O2 as retail, no pragma). Element type
  from both direct callers: ~COpinionReactionManager 0x004AC800 (`lea ecx,[esi+0x58] ; call 0x004AB420`, Ego_r.pdb member Reactions
  `list<CReactionMatch *>` at +0x58) and 0x0067BFB0 (PDB Transfer<list<CReactionMatch*> >). The PDBs carry Dinkumware lists, so the STLport template
  spelling has no PDB line (as 0x0042ABCA); no descriptive line.
- **Checks:** strict RELOCATION_MATCH PASS x2 (HEAD strict: 0x0067BFB0 HEADER_POLICY, 0x004AB420 LEAF_MISMATCH on its truncated `??1?$list@` leaf);
  pk 0 NEQ x2 (0x0067BFB0's ~_List_base pick-any copy EQ at 0x004AB420); vtgate 0 vftables; relsym 0 problems (the two traits callees are PDB
  spellings, bound by the lander); hdrcheck2: default and every pre-existing macro =same, the only DIFF is the new macro itself
  (FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE=DIFF[350]: the macro selects the new body, as expected); ppcheck: rows / tests same v the repo
  headers (PPCHECK_rows.txt), every landed includer of fable_containers.h (22,511 rows, 1,875 headers in the closure) preprocessed same with and without the overlay: 0 differing (PPCHECK.txt);
  land_check pre: claim-only FAIL, rest PASS.
- **Tables:** TABLE_CHANGES deletes the two made-up `CPersistTraitsReactionMatchList` binder lines (one emitter each, 0x0067BFB0). The made-up
  `??1CReactionMatchList@@QAE@XZ -> 004ab420` line stays: 0x004AC800 still emits it (nm-confirmed); HAND_TABLE_CHANGES re-witnesses it
  0x0067BFB0 -> 0x004AC800 (NAME_FIXES 3). Derived lines (the lander's): the PDB traits TransferBinaryIn -> 006782b0 / TransferBinaryOut -> 00678250,
  ~_List_base<CReactionMatch*> -> 004ab420.
- **EXPECTED_MOVES** (3, measured with relabel + deletes + rewitness + derived lines): 0x0067BFB0 standin -> agree_std, 0x006782B0 split_fixable ->
  agree_pdb, 0x00678250 split_unknown -> split_fixable (its self is a made-up QBE / two-argument-list spelling: NAME_FIXES 1).

Grades: grade_new_* regraded as handed back (2 rows; the 0x0067BFB0 test's host-model structs renamed off the made-up CReactionMatchList / CPersistTraitsReactionMatchList to ReactionMatchListModel / ListTraitsModel, PASS); grade_head_* is the earlier three-row HEAD grade (0x0040EFB0 lines belong to runs/d18b). The two WARNs (0x0067BFB0 RELOC_NAME, 0x004AB420 STANDIN_LEAF) read the HEAD catalog label `std::list<T_004ab420>::~list`: relabel.tsv clears them at landing (not regraded against a relabelled sandbox).
Evidence: grade_*, PK.txt / pk_*, RELSYM, VTGATE, HDRCHECK, PPCHECK*, TRACKER_MOVES, land_check_*.
