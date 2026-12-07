# runs/he (DEF32's unit, completed by DEF33 under ruling R32-2): ctor 0x006D7170, implicit ~CTCHeroExperience 0x006DB7E0, ~_List_base<pair<EDamageAttribute,long> > 0x006DA9A0

DEF32's record (header, ports, vtgate2, derived slot lines, TABLE_CHANGES) is README_DEF32.md; header, TABLE_CHANGES and relabel are DEF32's, unchanged; DEF33 adds HAND_TABLE_CHANGES (the ??1CPickupList re-witness, below), DEBT.tsv and evidence/CARRIED_FROM_DEF32.txt. DEF33's source change:
the three vector members are initialised with the STLport fill constructor, `StatExperiencePoints(3, 0L)`, `TrainableStatLevels(10, 0L)`,
`ExperienceSpentOnStats(10, 0L)` (both row sources; the ctor row comment says why). Leaf bytes are unchanged (symeq of the ctor, the dtor and
??_G: identical to DEF32's form); only the pick-any COMDAT set the TU emits changes. Re-graded on wt_DEF33 (header base unchanged since DEF32:
the worktree header + HEADERS.diff = the overlay): strict headers + strict leaf RELOCATION_MATCH PASS x3 (evidence/grade_new_st.txt; one
RELOC_NAME warning, 0x006DA9A0's label, fixed by relabel.tsv), relsym 0 problems, ppcheck same x3, vtgate2 as DEF32 (28 slots, ??_G EQ, BAD
only slots 6 / 11 / 12 = R32-3; runs/hs fixes 11 / 12, runs/hs2 fixes 6). EXPECTED_MOVES re-measured: 0x006DA9A0 only (0x0053C965 stays split_unknown, see Table below). land_check pre PASS after the
claim check (evidence/land_check_pre.txt + land_check_rest.txt).

## R32-2: every gained STLport copy (evidence/PK.txt, DEBT.tsv)
| # | symbol | retail | ours v retail | account |
|---|---|---|---|---|
| 1 | `_List_base<pair<long,long> >::clear` | 0x0053C8A9 | 47 v 39 | /Os owner 0x0053C8A9 landed (Leaf = the symbol); no landed object carries our /O2 copy; retail-order link keeps the owner's |
| 2 | `_List_base<pair<long,long> >(alloc)` | 0x0053C94A | 32 v 27 | /Os owner 0x0053C94A landed; same |
| 3 | `~_List_base<pair<long,long> >` (leaf-referenced by the dtor) | 0x0053C965 | 62 v 23 | /Os owner 0x0053C965 landed (def30_nf); same; the linked dtor calls the owner's 23 bytes |
| 4 | `_Vector_base<long>(n, alloc)` | not pinned | 56 = 56 | EQ to a retail body of this shape (22 retail addresses, none in tc_hero_experience; e.g. pk `--addrs` EQ at 0x0050FA40); 20 landed objects carry the identical copy (NF532-4). pk_all's NEQ 56 v 52 is against 0x005D82F3 through a mis-binding (0x005D85DE's binder; NAME_FIXES) |
| 5 | `vector<long>(size_type)` | (0x00D38F30) | 98 v 58 | gone: no longer emitted (below) |

- **Census** (evidence/SYMEQ_CENSUS.txt; gen/census.py): 4,251 landed rows compiled with their catalog CompilerFlags: every row whose source
  names `list<pair<long,long> >` or `vector<long>`, every row directly including one of the 73 engine headers that name either type, and the
  retail callers of the owners (0x0053852B, 0x0053C9F1, 0x0053CAA0, 0x0053CB20, 0x0056FC5D, 0x005D85DE, 0x00D38D20, ...). Carriers: clear 2,
  ctor 3, dtor 2 (all /Os, none identical to ours), `_Vector_base<long>(n,a)` 21 (20 identical to ours), `vector<long>(n)` 0. Limit: rows
  reaching those types only through a transitive include are not compiled.
- **Link** (evidence/LINK.txt; real VC7.1 3077 link.exe, objects in the order given): {0x0053C8A9, 0x0053C94A, 0x0053C965, he} keeps the owners'
  39 / 27 / 23-byte copies; the reversed order keeps ours (47 / 32 / 62). 0 LNK2005. The linked he object is the cl1 compile of the same source,
  symeq-identical to the graded object (ctor, dtor, the three list copies, same symbol set).
- **Copy 5 and the fill form** (evidence/BSEARCH.txt: masked byte search of each COMDAT body over Fable.exe). DEF32's `vector(size_type)`
  initialisers emit `vector<long>(n)` (98 bytes, inlined _Vector_base); its bound retail address 0x00D38F30 (binder 0x00D38D20) is a 58-byte
  body in a later object (CQ_FireHeartScript's), which a first-wins pick-any link would not keep over an earlier tc_hero_experience copy, and the
  98-byte body exists in retail only at 0x00A96100 (vector<unsigned long>(n)). The fill form `(n, 0L)` emits instead
  `vector<long>(n, const long&, alloc)`, byte-identical (pk EQ 91 = 91) to its bound retail copy 0x00512630 (binder 0x00F3BDD0), which precedes
  this object. Retail has no ICF (identical 4-byte-element bodies at several addresses, BSEARCH), so 0x00512630 is one instantiation.
  Its element is long: the typed caller CTCInventoryAbilities::CTCInventoryAbilities 0x005F3BCF calls 0x00512630 at 0x005F3C33 with
  `push 0x14 ; lea ecx,[esi+0x148]` on its first vector member, Ego_r.pdb ExperienceSpentOnAbilities `vector<long>` (the next call, +0x160,
  is the pair<long,CDefPointer> vector); so 0x00512630's landed self `vector<unsigned long>` is the wrong one (NAME_FIXES). The leaf bytes do
  not distinguish the two forms; RULINGS_NEEDED R33-1 asks to accept the fill form on this COMDAT evidence.
- **Table:** DEF32's census missed that landed 0x0056FC5D still references the made-up ??1CPickupList@@QAE@XZ (call 0x0056FDB8 ->
  0x0053C965; HEAD llvm-nm). TABLE_CHANGES keeps the delete under witness 0x006DB7E0, HAND_TABLE_CHANGES re-adds the line under witness
  0x0056FC5D, so 0x0053C965 stays split_unknown (EXPECTED_MOVES now 0x006DA9A0 only) until 0x0056FC5D is ported.
