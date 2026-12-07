# runs/lr (DEF27, BRIEF_DEF27 scope 1): campaign run 3's g_ListRegistry cascade, one unit (UNITS.tsv: 7 rows)

Worktree wt_DEF27. Seven rows, one unit: the two NUISystem::CList ports and the five STLport callees they call, respelt from stand-ins.
No header is changed: every opt-in used already exists (engine/NUISystem_CList.h FABLE_RETAIL_CLIST + _PASS22_SLIDER_PROCESS_EVENT for the
protected static GPreviousSelected, _QUICKACCESS_MAGIC_TEST_PASS27 for the PDB class-key of CListState; CManager.h / CUIDef.h; stlport
FIND_INPUT / FIND_IF_INPUT / LIST_ERASE_NOINLINE / LIST_BASE_OUTOFLINE / LIST_CLEAR_OUTOFLINE; CCountedPointer RELEASEDATA).

| row | kind | old self | new self |
|---|---|---|---|
| 0x00536A30 CList::Die | port (row-local model -> shared headers) | `?Die@CList@NUISystem@@UAEXXZ` | same |
| 0x0053B7F0 ~CList | port | `??1CList@NUISystem@@UAE@XZ` | same |
| 0x0053C8D0 | respell | `??0CVector_0053c8d0@@QAE@USIterator@@0@Z` | `??$find@U?$_List_iterator@PAVCList@NUISystem@@..@std@@YI..ABQAVCList@NUISystem@@@Z` |
| 0x0053C7B9 | respell | `?std_list_node_unlink@@YGXPAPAULinkedListNodeOverlay@@PAU1@@Z` | `?erase@?$list@PAVCList@NUISystem@@V?$allocator@..@std@@@std@@QAE?AU?$_List_iterator@..@2@U32@@Z` (already bound, witness 0x0053C7D9) |
| 0x00535F38 | respell (DEF26 NAME_FIXES) | `??$__find@` CComponent* instantiation | `??$__find@` CList* instantiation |
| 0x005357E0 | respell | `?OnReadFinished@@YIXPAUCActiveFile@@@Z` (wrong module) | `??1?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@..@std@@QAE@XZ` |
| 0x0053CD46 | respell | `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` (wrong module) | `??1?$vector@V?$map@KVCUIState@NUISystem@@..@std@@QAE@XZ` (FableWin name set) |

- **Flags (coordinator step before land_scripted): FLAGS.tsv** -- six rows carry `// Flags: /Gr` and need build_candidates.ps1
  `CompilerFlags = '/O2 /Oy /W3 /Gr'` (as the landed 0x00531B40): the NUISystem TUs are /Gr (STLport free templates __fastcall). Graded
  with /Gr (new/payload.json `flags`). 0x0053CD46 DIFFERs without it (its __destroy_aux call becomes __cdecl); Die / ~CList / find /
  __find / erase give the same leaf bytes either way (only unbound pick-any `_Destroy` copies change mangling). 0x005357E0 has no flag (speed copy).
- No `#pragma optimize("y", off)`: VC7.1 /Os picks the ebp frame for Die / ~CList / find itself, and the FPO __find / erase / ~vector copies
  then match retail too (with the pragma they would not).
- ~CList: the action lists are destroyed `actions->CActionList::~CActionList(); ::operator delete(actions);` (typedef of the PDB member type),
  the recipe of GOTCHAS wf12 / NF423 (a plain `delete` calls a ??_G under /Os; retail expands it). STLport `~list() { }` is expanded and
  ~_List_base is called: declared only (STLP_LIST_BASE_OUTOFLINE) so the TU carries no /Os pick-any copy against retail's speed copy
  0x005357E0 (the alternative LIST_DTOR_DECL_ONLY would call `??1?$list`, which the /Os TU itself would not emit; NF239 layering).
- Tests: HEAD's seven standalone tests unchanged (each prints its registered PassPattern).
- Grades (evidence/grade_*): strict headers + strict leaf RELOCATION_MATCH PASS x6, MATCH PASS x1 (0x00535F38); HEAD strict was
  HEADER_POLICY x3 / LEAF_MISMATCH x4. LEAF_DEFINED: every object defines its `// Leaf:`. ppcheck same x7.
- pk (evidence/PK.txt): gained NEQ only the two pick-any `std::_List_iterator_base` members (?_M_incr 0x0041C7A0, ??9 0x0041C7C0, not
  leaf-referenced) in 0x00536A30 / 0x0053B7F0 / 0x0053C8D0: symeq-identical to the copies the landed 0x0042B707 carries
  (evidence/SYMEQ_iter.txt; NF532-4 identity waiver). 0x00535F38's two NEQ are HEAD's.
- relsym: the one UNDEF (~_List_base<CCountedPointer<CAction>>, declared only) is the TABLE_CHANGES add. vtgate2: the three ??_7CList are MI
  (BAD "check by hand"): evidence/MIVT.txt, slot counts = retail, primary 64 SELF + 87 BOUND + 17 NEW (each NEW slot is a landed row
  whose `// Leaf:` is exactly the slot symbol) + 20 CONFLICT; CObserver 5 SELF + 2 BOUND + 1 CONFLICT; CActionParam 1 CONFLICT. Every
  CONFLICT is a landed row with a made-up / wrong self (QAE for UAE, ?Get@T@@, CMulti_0053cfa6 adjustors, ...): NAME_FIXES.tsv (22 lines;
  header spellings in Ego_r + FableWin). The ??_G 0x0053CFA6 and both ??_E adjustors 0x0053CE87 / 0x0053CE8F this TU emits are
  byte-equal to retail (cmpfn).
- TABLE_CHANGES: 11 deletes (the made-up g_ListRegistry list form, find, erase, ?Construct@CVector_0053c8d0, ??1CActionList, ??1CStatesVector,
  ?base_OnReadFinished, ?AutoTinyFinishRead_0053cc6a, the three made-up ??_7CList), 4 adds (the three real ??_7CList, ~_List_base). Census:
  each deleted spelling has no other landed emitter (grep of every landed source). The other 0x013B8A98 spellings (0x0053852B,
  0x00587A41, 0x0053D200, 0x0053DDD0; runs r4 / r5 take three more) stay.
- relabel.tsv: 0x0053C8D0 / 0x0053C7B9 / 0x005357E0 / 0x0053CD46 catalog names off the stand-ins.
- DESCRIPTIVE_NAMES.tsv: find, __find, erase, ~_List_base (STLport: no PDB copy; basis as the 47 landed STLport lines). ~vector is in FableWin.
- EXPECTED_MOVES (gen/trkruns.sh: tables with relabel / SELF_SYMBOLS / TABLE_CHANGES applied and the run sources swapped in): 8 moves.
- land_check pre: PASS after the claim check (evidence/land_check_pre.txt stops at the claim line; land_check_rest.txt PASS).

## Coordinator steps and rulings (RULINGS_NEEDED.tsv R27-1 / R27-2)
1. **Before land_scripted: CompilerFlags `/O2 /Oy /W3 /Gr` on the six FLAGS.tsv rows** (land_scripted regrades with catalog flags; with none,
   0x0053CD46 is DIFFER 30v35 and the unit holds: evidence/grade_new_st_catalogflags.txt).
2. The 22 CONFLICT vftable slots are listed debt (NAME_FIXES.tsv). EXPECTED_MOVES.tsv assumes no derived slot lines; if the coordinator
   applies the by-hand derived pairs (HAND_TABLE_CHANGES_DERIVED.tsv in this run, 25 lines: 22 CONFLICT slots + 3 self-equal leaf pairs), use
   EXPECTED_MOVES_WITH_DERIVED.tsv instead.
- Tests: HEAD's standalone tests are kept (DEF26 rd precedent); the five respelt rows' tests still carry their old stand-in names in
  comments (CVector range constructor, OnReadFinished, std_list_node_unlink) and model the same bodies.
- Evidence also: STANDIN_after_relabel.txt (0x0053C7B9's STANDIN_LEAF warning goes away with relabel.tsv), CMP_GE_strict.txt (??_G /
  both ??_E from the strict ~CList object equal retail), LEAF_DEFINED.txt, SYMEQ_iter.txt, MIVT.txt.
