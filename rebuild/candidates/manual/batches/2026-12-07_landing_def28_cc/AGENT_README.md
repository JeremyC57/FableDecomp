# runs/cc (DEF28, BRIEF_DEF28 scope 1): the CList constructors, ??_G and its two ??_E adjustors, one unit (UNITS.tsv: 5 rows)

| row | kind | old self | new self |
|---|---|---|---|
| 0x0053B63E CList(long) | port (row-local donor model + made-up vtable arrays -> engine/NUISystem_CList.h, FABLE_RETAIL_CLIST_GETDATAFROMDEF) | ??0CList@NUISystem@@QAE@J@Z | same |
| 0x0053B717 CList(const CList&) | port (same model; add-only opt-ins below) | ??0CList@NUISystem@@QAE@ABV01@@Z | same |
| 0x0053CFA6 | respell: the scalar deleting destructor | ?CList_ScalarDeletingDestructor@@YIPAXPAXHI@Z | ??_GCList@NUISystem@@UAEPAXI@Z (Ego_r + FableWin) |
| 0x0053CE87 | respell: adjustor{4} thunk | ?Override_0053cfa6@CMulti_0053cfa6@@W3AEXXZ | ??_ECList@NUISystem@@W3AEPAXI@Z (Ego_d) |
| 0x0053CE8F | respell: adjustor{24} thunk | ?Override_0053cfa6@CMulti_0053cfa6@@WBI@AEXXZ | ??_ECList@NUISystem@@WBI@AEPAXI@Z (compiler-generated; Ego_d has WCA@ at its debug offset) |

- Why one unit: 0x0053B717 also emits the made-up `?CList*VTable@NUISystem@@3QBQBXB` arrays, so the three deletes need both constructors.
  The ??_G / ??_E rows are the CList(long) TU with their own leaf (the landed CFrontEndList pattern 0x0054DA60: the TU repeats the
  constructor; ~CList is declared only). The constructor bytes are instruction-equal to retail on the first form (member initialisers in
  PDB declaration order; members retail leaves unset are not initialised). The define set equals ~CList 0x0053B7F0's (def27_lr) so the
  emitted vftables carry the same slot spellings.
- **Headers (add-only, NUISystem set = mine):** NUISystem_CList.h `FABLE_RETAIL_CLIST_COPY_CTOR` (public CList(const CList&), Ego_r 0x005B4806
  + FableWin 0x02192FB2) and NUISystem_CChangingStateComponent.h `FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR` (public
  CChangingStateComponent(const CChangingStateComponent&), Ego_r 0x005A7860 + FableWin 0x02283940, landed body 0x0052CCA0); its
  `FABLE_STATIC_ASSERT(sizeof==0x15c)` moved, pinned as `FABLE_STATIC_ASSERT_AT(49, ...)`. Both user-declared (the bodies are not member-wise
  copies), so R1 declares them. HEADERS/ + HEADERS.diff; hdrcheck2 default=same and every pre-existing macro =same (evidence/HDRCHECK2.txt);
  includer preprocess compare 422 + 167 rows (src + tests, transitive) 0 differing (evidence/INCLUDERS_PP.txt). Not in BRIEF_BEH34's set.
- **FLAGS.tsv (/Gr x5, R27-1):** the TU emits the pick-any ~vector<map<unsigned long,CUIState> > copy; under catalog flags it is NEQ 30 v 35
  against 0x0053CD46 (evidence/PK_catalogflags.txt), with /Gr pk is 0 NEQ in all five (HEAD's thunk objects had 1). Leaf grades are the same
  either way. Set build_candidates.ps1 CompilerFlags before land_scripted, after pre (GOTCHAS 2026-12-07).
- Grades: strict headers + strict leaf RELOCATION_MATCH PASS x5. Warnings: 0x0053CFA6 STANDIN_LEAF (catalog spells `scalar_deleting_destructor`;
  relabel.tsv respells the catalog to `scalar deleting destructor` as the landed 0x0054DA70; not re-graded after relabel) and 0x0053CE87 / 0x0053CE8F RELOC_NAME (the thunks jump to the ??_E alias of ??_G, labelled `scalar deleting
  destructor`: NF424, inherent; the landed CFrontEndList thunks have the same relation).
- cmpfn (the /Gr objects, evidence/CMPFN.txt): ??_G, both ??_E and both constructors instruction-equal to retail. relsym 0 problems. MIVT (by hand on the /Gr 0x0053B63E object, evidence/MIVT.txt): the
  three emitted vftables equal ~CList's (same 22 CONFLICT as def27_lr); with runs cs + cc applied the remaining CONFLICT slots are 154 / 155 / 160 only (held, HELD.tsv).
- TABLE_CHANGES: 4 deletes (the three made-up vtable arrays; ?Override_0053cfa6@CMulti_0053cfa6@@UAEXXZ) + 1 add (??_ECList@NUISystem@@UAEPAXI@Z
  -> 0x0053CFA6, witness 0x0053CE87, as ??_ECFrontEndList -> 0x0054DA70). If the slot reader also derives that ??_E line from ~CList's slot 0
  (witness 0x0053B7F0), drop the duplicate (GOTCHAS: `MISS dup add`).
- relabel.tsv: 0x0053B63E (catalog `CList::CList`), 0x0053CFA6, 0x0053CE87, 0x0053CE8F (catalog `_unattributed::Override_0053cfa6`).
- EXPECTED_MOVES measured after cs (cumulative cs -> cc): 6 moves; identical with the derived slot lines applied (cs 16 + cc 2 thunk slots;
  evidence/MOVES_with_derived.txt). evidence/PK_catalogflags.txt is a hand transcript of the first (no /Gr) pkcmp output.
