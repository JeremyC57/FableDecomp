# NF519 notes (2026-11-30)

Setup: NF518's tools/, tracker/, hp18tools/ copied from agentNF518 (NF518's hand-back is not yet under pending/; read from its scratch
folder, read only); every /w22/agentNF518 path -> agentNF519, lock owner NF518 -> NF519 (finalize481.py, lockpre491.sh, gates481.sh,
witness501.py).

## Item 2: the MiniMap ctor 0x0064E83F onto engine/CDrawMiniMap.h `_TYPED_PASS26` -- BLOCKED as briefed (no compile, no lock)
- **The class cannot take the row without a header change.** engine/CDrawMiniMap.h lines 126-160 (`#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26`)
  declare only `Update(const CEnginePrimitivePrepareInfo&)` and `Draw(const CEnginePrimitivePrepareInfo&, bool)` plus the typed members:
  no constructor and no virtual override. grep of engine/CDrawMiniMap.h and engine/CMiniMapDisplay.h: no `CDrawMiniMap(`, no
  `ClearPrimitivesIfNecessary` / `ClearPrimitives()` declaration in any branch (the `_CLASS` / HP13_DECLS branch is exclusive with
  `_TYPED_PASS26`). C++ cannot define a constructor the class does not declare, and the brief forbids header changes (and rebuild/include
  is not mine to edit).
- **The vftable would also be wrong.** Even with a constructor, the typed class overrides nothing, so its `??_7CDrawMiniMap@NPlayerGui@@6B@`
  would carry CDrawBase's two symbols (VSLOTS order: `?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ`,
  `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ`) at retail 0x0125A634's slots 0x00643DE5 / 0x00644660: the slot gate fails and two wrong
  (symbol, target) bindings would appear.
- **The brief's expected move for 0x00643DE5 is off.** 0x00643DE5's own row (00/64/CDrawMiniMap_ClearPrimitivesIfNecessary_00643de5.cpp) has
  no `// Leaf:` line; its self (tracker OPEN.tsv) is the stand-in `?ClearPrimitivesIfNecessary@CDrawMiniMap_Methods@@QAEXXZ`, and T3 line
  3263 (nf378, 0x00643DE5) reserves its respell ("needs a port: ... virtual"). So the ctor alone could only narrow 0x00643DE5 (the v00
  binding -> the PDB name; still 2 spellings: split_unknown -> split_fixable), never agree_pdb. Only 0x0064E83F itself could reach agree_pdb.
- Routes (RULINGS_NEEDED R519-1):
  - (a) header lane: a new add-only opt-in inside the `_TYPED_PASS26` class (RHP15-6 / RHP8-4) declaring the PDB ctor
    `CDrawMiniMap(CPlayerGui&, std::vector<CDrawBase*>&)` and the two overrides in retail slot order (`virtual void ClearPrimitivesIfNecessary();`
    `virtual void ClearPrimitives();`, Ego_r / FableWin `UAEXXZ`); the row then takes K1's form (CDrawBase `_CTOR` + `_VSLOTS` + `_HANDLES`,
    CMINIMAPDISPLAY, `_TYPED_PASS26`). HP24's unlanded engine/NPlayerGui_CDrawMiniMap.h (pending/2026-11-30_hp24_handback/HEADERS/) already
    carries those three declarations; they would move into the existing header as the opt-in (RHP24-2).
  - (b) keep the row's local model and respell it to the PDB ctor / slot names: a vftable change plus a class-parameter retype, a decision
    for the coordinator, not taken here.
- The `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5 0064e83f` hand line stays (no route landed).
- **Coordinator (2026-11-30, after the above): item 2 is dropped from NF519 and moves to the header lane** (HP25's coming CDrawMiniMap.h
  HP25_DECLS opt-in adds only the ctor declaration; the two slot overrides still need a header change). The notes above stay as evidence;
  no item 2 unit is handed back, no lock was taken, nothing was compiled for it. R519-1 is answered by that decision.

## Item 1 (batch A1): DONE, ready to land (4 rows, 4 units; agree_pdb +3). First pass post-NF518, final pass post-HP25 (ad0b64e8c9)
- First pass (post-NF518, before HP25): vland HEAD = new 4/4 RELOCATION_MATCH; strict 0x00443AA0 / 0x00444B40 HEADER_POLICY -> PASS,
  0x00445350 / 0x00445400 PASS both; leaf RAW_EQUAL 4/4; .drectve EQUAL 4/4; pk_all --leaf 0 NEQ on all four new objects; census of
  93 text namers 93/93 match, every copy of the four names EQ; definer link HEAD 1 dup (@OnDie@4) -> 0, plant +4 as stated. HP25 then
  changed engine/CDrawMiniMap.h (0x00445350 includes it) and 0x0043B570 (the census emitter): everything is recomputed below.

## Item 3 (batch B1): F518-1, 0x006541D1 CDraw2DText::Draw onto engine/NPlayerGui_CDraw2DText.h -- DONE, ready to land (1 row; 0x00440770 narrowed 4 -> 3) (coordinator: NF518 B1 landed, 339f7b9c94)
- NOTE: the pk bullet just below (3 NEQ, R519-2) is SUPERSEDED by the correction that follows it (pragma placement; 0 NEQ; R519-2 withdrawn).
- Lock NF519 after the HEAD test precheck (work/pre_B1_tests.log PASS); HEAD + new row clang PASS (work/pre_B1.log). First precheck of the
  new row failed (`std::list` has no size() without the STLport retail branch): FABLE_RETAIL_STLP_LIST added (the header's own retail
  size(), the inlined STLport 4.6 distance loop). That is the first spelling (a precheck fix, not a second compiled spelling).
- Form: K1 / 0x00646567's define set (DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE, CDRAWBASE HANDLES / IMPLICIT_DTOR / VSLOTS,
  STLP_LIST_CLEAR_OUTOFLINE) + STLP_VECTOR_RESIZE_ONE_DECL (HEAD's) + STLP_LIST; the row-local CDraw2DText / CRetailTextList / CWideString /
  CEnginePrimitiveHandle / CEnginePrimitive2DText models dropped for the headers; the renderer (slot 23) and prepare-info models stay
  row-local (HEAD debt, unchanged). HEAD's pragmas kept.
- **First spelling reproduces:** vland HEAD = new RELOCATION_MATCH (post-HP25 tree). Object delta (llvm-nm): UND set differs ONLY by
  ?clear@CRetailTextList@NPlayerGui@@QAEXXZ -> ?clear@?$_List_base@VCEnginePrimitive2DText@@...@std@@QAEXXZ (the copy ctor, ~CWideString,
  resize spellings unchanged); lost the pick-any ?empty / ?size@CRetailTextList; gained 15 std pick-any copies (list begin/end/empty/size,
  the list iterators, _List_iterator_base ctor / _M_incr / operator!=); no ??_7 / ??_R / ??_G in either object.
- pk_all --leaf (both `# leaf` lines = the self): HEAD 0 NEQ (5 NOADDR); new **3 NEQ, none leaf-referenced, none reachable** (reach n):
  _List_iterator_base ctor (14 v 11 at 0x0041C780), _M_incr (7 v 7 at 0x0041C7A0), operator!= (21 v 22 at 0x0041C7C0), all pick-any,
  addresses from reloc_bindings; the other 14 NOADDR. The retail copies are the optimised COMDATs (their landed rows' comments: "the optimised
  copy every list iterator constructor calls"); this TU is /Os (`optimize("s",on)`, HEAD's), so VC7.1 keeps its own size-mode copies
  out of line beside the inlined leaf. [Superseded: see the correction below.]
- Departures (recorded): the A1 plant control was compiled in the foreground (one cc.py compile, `timeout 900`, about 10 s); the pre-HP25
  census objects (work/tc_cenA1 / tc_defA1 / tc_def2A1) were deleted with clean.py after HEAD moved and are rebuilt post-HP25 as
  work/tc_cen2A1 (26 rows: the emitters, the link-set extras, and every namer that includes a header HP25 changed). Waiting on background
  jobs uses `tail --pid` in a background Bash call (no sleep, no polling loop).

### Item 1 (A1), post-HP25 results (HEAD ad0b64e8c9; rsroot / base tracker rebuilt: agree_pdb 31,982)
- Rows (4 units, each its own, kind `-`): 0x00443AA0 DeleteData<Melee> (self unchanged; HEAD Leaf was the prefix
  `?DeleteData@?$CCountedPointer@`, self taken from the rec dump, the full Leaf written), 0x00444B40 Reset<Melee> (self unchanged),
  0x00445350 `@OnDie@4` -> ?DeleteData@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@SIXPAX@Z, 0x00445400
  ?Reset@CCountedPointer_00445350@@QAEXPAX@Z -> ?Reset@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@QAEXPAVCDrawMiniMap@NPlayerGui@@@Z. All four
  names in Ego_r + FableWin (grep of both name sets): no descriptive line.
- Forms: DeleteData rows = the landed pair rows' text (0x004420D0's HP24 preamble; 0x00443CF0's `_TYPED_PASS26` preamble, RHP24-2) with only
  the comments and the Leaf line different; **objeq: new 0x00443AA0 v the post-HP25 0x004420D0 object and new 0x00445350 v 0x00443CF0:
  symbols equal, relocations equal, every non-debug section equal (only .debug$S, the source name, differs)** (evidence/objeq_pair.txt).
  Reset rows = NF428's form (DELETEDATA_DECL_ONLY). Tests unchanged (self-contained flat copies / a bare print).
- vland HEAD = new 4/4 RELOCATION_MATCH. Strict (r449d, HEAD side fresh): 0x00443AA0 / 0x00444B40 HEADER_POLICY -> PASS (their
  CDrawMeleeActionButtonEffects / CCountedPointer local models go); 0x00445350 / 0x00445400 PASS both (the 0x00445400 RELOC_NAME WARN is the
  catalog label of 0x00445350, relabelled by CATALOG.tsv). name_gate NO_WORSE 4/4 (1->0, 2->0, 0->0, 5->1: the same catalog label).
  newname491 0 conflicts, 0 includers.
- Leaf RAW_EQUAL 4/4; .drectve EQUAL 4/4. Layout (lay515): 0x00443AA0 / 0x00444B40 CCountedPointer<Melee> sizeof 8 = 8, 2 v 2 named fields,
  0 moved; 0x00445400 CCountedPointer_00445350 -> CCountedPointer<NPlayerGui::CDrawMiniMap> sizeof 8 = 8, no vfptr, 0 moved; 0x00445350 had
  no class at HEAD (`struct T`).
- objgate NOT_EQ by the form, graded by R514-1: gained names (evidence/gained.tsv) all std or PDB (FableWin / Ego_r); 0x00443AA0 loses the 16
  other CCountedPointer<Melee> members its whole-class instantiation emitted (evidence/lost.txt): the only table line naming one is Reset<Melee>
  -> 0x00444B40 (witness 0x0043B570, its own row), and no census object (415 objects: work/tc_cen2A1, rs_A1, rs_B1) has any of them UND.
- pk_all `--leaf` on the 4 new objects (each `# leaf` = the row's Leaf; PKADDRS work/addrs_a1b.tsv): **0 NEQ**; all copies pick-any;
  EQ: ??1Melee 115 at 0x004420D0 and ??1MiniMap 115 at 0x00443CF0 (the leaf-referenced ones), ??_GMelee / ??_GMiniMap 30, ~vector<
  CEnginePrimitiveHandle> 50 at 0x00440C40, ??_G pair<C3DVector,CCharString> 33 at 0x009D83E0; the rest NOADDR std internals.
- Definers (rgate507): PASS on 3; FAIL on 0x00445350 exactly by the gained pick-any EQ ??_GCDrawMiniMap (own row 0x00444E90 landed) and
  ??_G pair (0x009D83E0 landed); planted control flags on all four (R514-1). No object emits a `??_7` / `??_R` (llvm-nm, HEAD and new), so
  no vftable slot reading is owed. Callees: differential + absolute PASS 4/4.
- Table re-derivation (evidence/TABLE_DERIVED.tsv) = TABLE_CHANGES.tsv: replace ?Destroy_00445350 -> DeleteData<MiniMap> (witness
  0x00445400) and delete the HP24 R495_2_REWITNESS line ?Cleanup_00443cf0@T@@QAEXXZ 00443cf0 00445350 (GONE); DeleteData<Melee> -> 0x00443AA0
  REPRODUCED (0x00444B40); the ??1 pairs are sidecars. apply_table --dry (FABLE_ROOT sandbox): replace 1 + delete 1, misses 0; multi-target
  21 = 21. NF514 rule: no object emits the old stand-in spellings (ref_scan: NONE for all three).
- RHP5-9 census: text namers of the two classes, PDraw* members, the opt-ins and the stand-ins = 97 rows (93 + the 4 unit rows); compiled
  pre-HP25 93/93 match, then post-HP25 every namer whose own text directly includes a header HP25 changed (CDrawMiniMap.h / NPlayerGui_CDrawHealth.h / NPlayerGui_CDrawSpiritTargetingCursor.h) plus 0x0043B570 and the link-set extras (tc_cen2A1, 26
  rows, 52/52 MATCH or RELOCATION_MATCH incl. tests' lines). Emitters of the four names (llvm-nm): 0x0043B570 (all four), 0x004420D0 /
  0x00443010 (DeleteData<Melee>), 0x00443CF0 / 0x00444E90 (DeleteData<MiniMap>). pk_all `--leaf` post-HP25 (evidence/census_pk): **every copy
  of the four names EQ** (DeleteData 23, Reset 103; the new 0x0043B570 also reads ??1 / ??_G of both drawers EQ); 0x0043B570's 6 NEQ copies are
  other drawers' DeleteData (StatBar family, Damage, HighlightingTargetingCursor), none leaf-referenced, none a unit name. So each new self lands
  pick-any.
- Definer link post-HP25 (restated first: batches/A1/evidence/deflink_expect_stated.txt; 14 objects, census objects rebuilt post-HP25):
  HEAD 1 duplicate (@OnDie@4, 0x00445350 v 0x004A9B50) -> new 0; ?Reset@CCountedPointer_00445350 RESOLVED_TO_GONE; the stand-in UNDs
  ?Cleanup_00443cf0@T / ?Destroy_00445350 GONE_UNRESOLVED; no new unresolved name. Plant (work/plantA1/plant_a1.obj, strongdefs505 = 4): +4
  exactly, on the four unit names (evidence/link_A1_def.txt, link_A1_plant.txt; the pre-HP25 run: *_preHP25.txt, the same result).
- apply_table --dry rerun on the post-HP25 sandbox (equal to the repo table): replace 1 + delete 1, misses 0, multi-target 21 = 21.
- Old stand-in spellings in code (grep of rebuild/src, rebuild/tests, rebuild/include): only the unit rows.
- T3: nf334 line 2848 (0x004420D0) **closed** (T3_PULL.tsv): its last row-local binder 0x00443AA0 now binds ??1 through the HP24 header. No
  other T3 line names a unit row or target (any column). Research HOLDS line 93 closes (HOLDS_CLOSE.tsv).
- Hash-keyed lists: no datum_witnesses / einit_anchors / einit_thunks / descriptive_names line names any of the four rows. SELF_SYMBOLS.tsv 4
  lines (3 replacements, 0x00444B40 new). Catalog: 0x00445350 Module _global -> CCountedPointer<NPlayerGui::CDrawMiniMap>, name ->
  CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData (CATALOG_FIELDS.tsv / CATALOG.tsv).
- **Correction (the 3 NEQ copies were a pragma-placement artefact; R519-2 withdrawn):** the first text put both `#pragma optimize` lines
  above every include; HEAD had stlport/fable_containers.h above them. With the pragmas moved after the last include (the header inline
  bodies then compile in the default mode, as their owner rows do), a scratch (B1p, cleaned) read: vland RELOCATION_MATCH, leaf RAW_EQUAL,
  pk_all --leaf **0 NEQ**: _List_iterator_base ctor EQ 11 at 0x0041C780, _M_incr EQ 7 at 0x0041C7A0, operator!= EQ 22 at 0x0041C7C0 (pick-any,
  not leaf-referenced), the other 14 NOADDR. That text is now batches/B1/rows/006541d1.cpp (comments only differ from the scratch); the
  first spelling's pk is kept as evidence/pk_spelling1_pragmas_above_includes.tsv. The B1 chain and link are rerun on the final text.
- Spelling-1 results that do not depend on the pragma line (kept): strict HEADER_POLICY both sides, 5 -> 2 warnings (CDraw2DText,
  CEnginePrimitive2DText, CEnginePrimitiveHandle go; the row-local CEnginePrimitiveRenderer / CEnginePrimitivePrepareInfo stay: not worse,
  RHP6-1, DEBT.tsv); name_gate 11 -> 5 NO_WORSE; newname491 0 conflicts; table re-derivation: ?clear@CRetailTextList GONE, the std clear a
  sidecar (already witnessed by 0x00443140 / 0x00646567), so TABLE_CHANGES is a `delete` (apply_table --dry: delete 1, misses 0, multi-target
  21 = 21); callee differential + absolute PASS; definers PASS, control flags; ref_scan: old spelling NONE outside the row.
- Layout (R484-1): HEAD local CDraw2DText Drawing +0x18, PrimitiveHandles +0x1C, TextPrimitives +0x28; new (clang record layout): CDrawBase
  fields at bytes 4..0x1C (Drawing +0x18, PrimitiveHandles +0x1C), TextPrimitives +0x28; sizeof 0x2C both; 0 named fields moved
  (evidence/layout/R484_1_fields.txt). The new class gains the vfptr from the header's CDrawBase (HEAD modelled it as a `void* _vtable`
  field at +0); no ??_7 / ??_R / ??_G is emitted by either object (llvm-nm), so the R487-1 definer set is empty on both sides.
- **Final B1 text, gates (post-HP25):** vland HEAD = new RELOCATION_MATCH; strict HEADER_POLICY both sides (5 -> 2 warnings, not worse);
  name_gate 11 -> 5 NO_WORSE; leaf RAW_EQUAL; .drectve EQUAL; pk_all --leaf (`# leaf` = the self) **0 NEQ** (3 EQ at the owner rows
  0x0041C780 / 0x0041C7A0 / 0x0041C7C0, 14 NOADDR std, all pick-any); gained names 14, all std (evidence/gained.tsv); UND delta exactly the
  clear respell; callee differential + absolute PASS; definers PASS / control flags; table re-derivation = TABLE_CHANGES (delete
  ?clear@CRetailTextList@NPlayerGui@@QAEXXZ 00440770 006541d1). Definer link (stated first: batches/B1/evidence/deflink_expect_stated.txt;
  10 objects incl. the three owner rows, 0x00440770 and its two std binders): HEAD 0 -> new 0 duplicates, the stand-in UND
  GONE_UNRESOLVED, no new unresolved; plant (a copy of the new object, strongdefs505 = 1) +1 on ?Draw@CDraw2DText as stated.
- T3: no T3_PORT_QUEUE line names 0x006541D1 or 0x00440770 (any column). Research HOLDS line 89 (0x00440770) stays, narrowed again
  (HOLDS_CLOSE.tsv reword). DEBT_BY_CLASS line 429 narrows for 0x006541D1 (DEBT.tsv). Hash-keyed lists: none names 0x006541D1. No catalog
  change (already NPlayerGui::CDraw2DText::Draw). SELF_SYMBOLS one replacement line (self unchanged). Stop rule not reached (the first
  compiled text reproduced the leaf; the pragma move fixed the copies, not the leaf).

## Tracker (expectations first: tracker/EXPECT_A1.txt, EXPECT_B1.txt, EXPECT_ALL.txt; A = post-HP25 tree, B = overlay, CATALOG.tsv first)
- A1 (tracker/compare/trkcmp_A1.txt): exactly 0x00443CF0 split_fixable -> agree_pdb, 0x00445350 split_unknown -> agree_pdb, 0x00445400
  split_fixable -> agree_pdb; 3 rec changes, 0 new splits; agree_pdb 31,982 -> 31,985. The Melee rows do not move (as stated).
- B1 (trkcmp_B1.txt): 0x00440770 split_unknown 4 -> 3 spellings (?clear@CRetailTextList gone; left: the std self with 0x00443140 /
  0x00646567, and the two held list_T_ hand lines); the only other rec change is 0x00445350's catalog field (the A1 relabel, which the B1
  overlay also carried: CATALOG.tsv is the hand-back's one file). 0 new splits.
- ALL: 4 rec changes (0x00440770 narrowed; the three A1 moves); 0 new splits; agree_pdb 31,982 -> 31,985, agree_std 5,238 = 5,238.
- lint499: OK A1 (accept 4, table 2), OK B1 (accept 1, table 1). origcheck506: 0 stale. Sandbox reloc_bindings.tsv / build_candidates.ps1
  equal the repo's at the last compare. No oracle.tsv in batches/, tools/, tracker/, evidence/.

## Hand-back status
- A1 (4 rows, 4 units): ready. B1 (1 row): ready. Item 2: dropped by the coordinator (evidence above, no unit). Locks released (LOCKS.txt).
- New tools: tools/cen519.sh (compile-only census by vland recheck), tools/job519_{1..4}.sh (the serial jobs). Everything else is NF518's.
- Final staleness checks: no file under rebuild/include, src/compiled, tests (nor reloc_bindings.tsv / build_candidates.ps1) is newer than
  the post-HP25 B1 payload; origcheck506 0 stale (A1, B1); T3_PORT_QUEUE re-grepped for all five rows and their targets: only nf334 line 2848.
