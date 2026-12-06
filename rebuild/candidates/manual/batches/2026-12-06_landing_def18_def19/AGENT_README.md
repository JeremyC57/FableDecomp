# runs/def19 (agent DEF18, 2026-12-06): PRIORITY def19, 0x00678250 + 0x004AC800 (2 port rows)

land_scripted run dir, worktree wt_DEF18 (HEAD 1e7af89edf). One header change: engine/COpinionReactionManager.h (granted), add-only opt-in
FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR (`COpinionReactionManager_DTOR.diff`, 7 lines added, 0 removed; main tree = worktree copy). Land the two
rows in one commit with the header diff and TABLE_CHANGES (2 deletes). No relabel (the catalog labels are already right).

- **0x00678250** `?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@@std@@@@QBEXAAVCDataOutputStream@@ABV?$list@PAVCReactionMatch@@@std@@@Z`
  (made-up: QBE, a two-argument list) -> the Ego_r 0x006AA3B0 + FableWin 0x01FF2940 spelling
  `?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@@QAEXAAVCDataOutputStream@@ABV?$list@...@std@@@Z`:
  a member specialisation of engine/CPersistTraits.h's primary template under FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF (the landed
  0x005C0A98 form), stlport/fable_containers.h's list (FABLE_RETAIL_STLP_LIST for size()), engine/CReactionMatch.h. First compile 42 v 42.
- **0x004AC800** `??1COpinionReactionManager@@QAE@XZ` (self unchanged): row-local CDefPointer / CDefPointeeBase / list stand-ins -> the shared
  engine/COpinionReactionManager.h with an empty user-declared destructor (Ego_r + FableWin type records: `~COpinionReactionManager(0)[public]`, not
  compiler-generated; FableWin/Ego_r types dumps in agentBEH/pdbq). Default STLport inlining reproduces retail with no list opt-in: the
  opinion-source list's ~list / ~_List_base inline around the out-of-line `_List_base<CIntelligentPointer<const CThing> >::clear` 0x0043F230,
  the reaction list's whole `~_List_base<CReactionMatch*>` out of line at 0x004AB420. First compile byte-shape equal.
- **Checks:** strict RELOCATION_MATCH PASS x2 (HEAD strict: HEADER_POLICY x2); pk 0 NEQ x2; relsym 0 problems; vtgate / vtgate2 0 vftables
  (GATE2 OK); hdrcheck2 default and every pre-existing macro =same, only the new macro DIFF; ppcheck rows / tests same v the repo headers;
  34 landed includers of the header preprocessed same with and without the overlay (PPCHECK.txt); land_check pre: claim-only FAIL, rest PASS.
- **Tables:** TABLE_CHANGES deletes the made-up `??1CReactionMatchList@@QAE@XZ -> 004ab420` and `?clear@COpinionSourceList@@QAEXXZ -> 0043f230`
  (their one emitter is 0x004AC800; 0x0067CE50 compiled: it emits only `??4CReactionMatchList@@QAEAAU0@ABU0@@Z`, a separate line). Derived (the
  lander's, both kept by slotscreen): the PDB TransferBinaryOut -> 00678250 (witness 0x0067BFB0) and ~_List_base<CReactionMatch*> -> 004ab420
  (witness 0x004AC800), the two lines landing_def17_d18 could not apply.
- **EXPECTED_MOVES** (2, measured with the deletes + the 2 derived lines, and again with only the ~_List_base line this run's rows derive: same 2): 0x004AB420 split_unknown -> agree_std, 0x00678250 agree_std -> agree_pdb.
  0x004AB420 now has one spelling (the brief's goal).
Tests: 0x004AC800's host-model structs renamed off the made-up CReactionMatchList / COpinionSourceList (ReactionListModel /
OpinionSourceListModel); both tests print their registered PassPattern (`<addr>_TEST PASS`).
