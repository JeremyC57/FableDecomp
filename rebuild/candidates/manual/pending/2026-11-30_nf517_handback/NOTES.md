# NF517 notes (2026-11-30)

Setup: NF516's hand-back tools/ and tracker/ copied into this folder (agent paths and lock owner respelled agentNF516 / NF516 ->
agentNF517 / NF517); hp18tools/ copied from agentNF516 (pk_all.py and friends). Base tracker run work/trk_base0 (tools/base512.sh: fresh
rsroot / trk sandboxes, ns512 regenerated): agree_pdb 31,961 (= NF516 landing).

## Item 1: 0x008C74F0's GetTrollBattle copy by route (b) (R516-1) -- batch G1
- Locks NF517 on 0x008C74F0 / 0x008C7D30 (tests prechecked first: work/pre_G1_tests.log; HEAD and new rows clang PASS: work/pre_G1.log).
- Spelling r1 (batches/G1/spellings/r1_008c74f0.cpp, on NF515's E3_hold letters): `#define FABLE_RETAIL_DEF_CLASS_BASE` +
  engine/CDefPointer.h after the TU's renamed includes, `class CDefClassBase;`, 0x008C78F0's local CDefinitionManager declaration (protected
  IAE GetPDefFromGlobalIndex, `friend struct CDefLookup`), the copy builds `CDefPointer<const CDefClassBase> def = mgr->GetPDefFromGlobalIndex(..)`
  (the converting copy of the CDefPointer<CDefClassBase> temporary) and assigns *out through a new DefPointer::AssignObject helper.
  pk_all `--leaf` (FinishAction): GetTrollBattle copy EQ 182 v 182 at 0x008C78F0 (strong, leaf-referenced). But the helper gained a
  non-PDB pick-any name (?AssignObject@?$DefPointer@...), so:
- Spelling r2 (rows/008c74f0.cpp = spellings/r2): the same with Assign's body written inline on the local's pointee (no new member).
  vland HEAD = new RELOCATION_MATCH. pk_all `--leaf` (evidence/pk_new, `# leaf` = FinishAction): 0 NEQ; GetTrollBattle EQ 182 v 182 at
  0x008C78F0 (strong, leaf-referenced, col 8 = y); ??_GCCreatureAction_RockTrollShakeAndExplode EQ 30 at 0x008C7D30. HEAD (evidence/pk_head):
  1 leaf-referenced NEQ (the same copy, 157 v 182). **The copy is EQ.**
  - Defined-symbol diff HEAD v new (llvm-nm): gains 7 pick-any NOADDR copies, every one a FableWin name (the CDefPointer<CDefClassBase> /
    <const CDefClassBase> converting ctor, two ??1, two Release, InternalGetObject, ?AddRef@CIVCountedPointeeBase@@QBEXXZ); drops the
    stand-in ?Assign@?$DefPointer@VCTrollBattleDef@@@@QAEXABU1@@Z (no PDB set, no table line).
  - UND diff: the three E3 letters (UAE/UBE -> MAE/MBE) and the manager call stand-in
    ?GetPDefFromGlobalIndex@DefinitionManagerAPI@@QAE?AU?$DefPointer@VCTrollBattleDef@@@@J@Z -> the PDB
    ?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z (Ego_r + FableWin; table line 34753 -> 0x009ADA10
    already exists, witness 0x008C7A70). The stand-in has no table line.
- First chain run (pre-HP23; work/old/preHP23/): vland HEAD = new (2 RELOCATION_MATCH); strict owner HEADER_POLICY both sides, thin row
  PASS both; leaf raw-equal 2 / 2; name_gate NO_WORSE (35 -> 35: LOCAL_CLASS DefinitionManagerAPI goes, SHARED_HEADER_AVAILABLE
  CDefinitionManager comes); rgate differential + absolute PASS, definers PASS with the control flagging. The strict log gains one line,
  `WARN SHARED_HEADER_AVAILABLE CDefinitionManager (engine/CDefinitionManager.h)`: the local CDefinitionManager declaration (0x008C78F0's
  landed form) is new strict debt by class (RHP17-2). engine/CDefinitionManager.h befriends only CDefClassBase, so the stand-in CDefLookup
  cannot call the protected IAE overload through it without a header edit. RULINGS_NEEDED R517-1.
- HEAD moved (HP23 landed): none of G1 / J1's sources reach CTCPhysicsStandard.h, NPlayerGui_CDrawAbilityButtons.h or
  NPlayerGui_CDrawGuildSeal.h (clang -M). Base tracker rebuilt: agree_pdb 31,964. G1 chain rerun on the fresh sandbox (below).
- Gained names v the base rec dump's self_leaf: none of the 7 is a landed self, so no definer row is owed for them.
- T3: no line names 0x008C74F0 / 0x008C7D30. Targets: nf303 line 943 names 0x008C78F0 (column 2; reason: the stand-in table lines bind through
  a made-up scope). G1 keeps the ?GetTrollBattle@CDefLookup line (REPRODUCED), so it does not answer it: pull and restore (T3_PULL.tsv).
  0x009ADA10, 0x006923A0, 0x00856240, 0x00859EF0: no line.
- G1 run (post-HP23, tools/chainG517.sh with OVL_INC = work/ovl_G1/include on the new-side vland / strict / strict-leaf only): every
  verdict, warning and table line identical to the pre-HP23 run.
  - Rows: 0x008C74F0 (owner, its own unit) + 0x008C7D30 (thin row, unit 0x008C74F0, kind S, text unchanged). RESULTS old = new = self.
  - vland HEAD = new: 2 RELOCATION_MATCH. Strict-leaf (LANDVERIFY_STRICT_LEAF=1, overlay) 2 RELOCATION_MATCH. Leaf raw-equal 2 / 2.
  - Strict (r449d, fresh): owner HEADER_POLICY both sides (not worse, RHP6-1), thin row PASS both. The one new line is the
    CDefinitionManager SHARED_HEADER_AVAILABLE above. Precedent (tools/strict1.sh, compile-only, no lock): 0x008C78F0 at HEAD carries the
    identical line (and CTrollBattleDef's), HEADER_POLICY. DEBT.tsv line; RULINGS_NEEDED R517-1.
  - name_gate NO_WORSE (owner 35 -> 35, thin 0 -> 0).
  - Overlay not vacuous: pk_all --leaf=??_GCCreatureAction_RockTrollShakeAndExplode on the thin row's objects: GetTrollBattle 182 EQ (new)
    v 157 NEQ (HEAD); the thin row's ??_G leaf unchanged.
  - objgate (informational, R503-1): NOT_EQ exactly by the copy's section (157 -> 182), the 7 gained pick-any NOADDR FableWin copies, the
    dropped stand-in Assign copy, and the renamed UNDs. `.drectve` equal (gate505 reports no .drectve line).
  - Callees (rgate507): differential + absolute PASS on both rows; ??_7 / ??_G definers PASS with the planted control flagging. (The
    leaf's pairs are unchanged: the manager call is in the copy, not the leaf.)
  - s_unit_check (coordinator tool, on a sandbox root work/suroot holding the new owner, --objdir work/wd_G1n): `OK owner 008c74f0 ...
    members 008c7d30 implicit 008c7d30 (DEF ok)`; HEAD the same.
  - Definer link (stated first: evidence/deflink_expect_stated.txt; one object per TU = the owner): 0 -> 0 duplicates; the four respelled
    UNDs GONE_UNRESOLVED / NEW_UNRESOLVED pairwise (externals); plant (copy of the new owner, strongdefs505 = 2) +2 LNK4006 exactly on
    FinishAction and GetTrollBattle, as stated. (The chain's own 2-object link had 2 -> 2 duplicates: the owner + thin same-TU artifact.)
  - Table (TABLE_CHANGES.tsv, re-derived TABLE_DERIVED: 3 GONE, 2 REPRODUCED (??_7 vftable, GetTrollBattle), 10 sidecars): delete the UAE
    OnAnimationLoaded (MAE pair has line, witness 0x00923CD0) and UAE InitialiseActionMovement (MAE pair has NF516's hand line, witness
    0x00908A20); **replace** (not delete) UBE GetActionStartRunningTimeSeconds -> MBE, witness 0x008C74F0: no line records the MBE pair
    anywhere, and the new object's vftable slot 64 binds it (retail 0x0128154C slot 64 = 0x006923A0). Departure from the brief's "delete",
    same tracker result. apply_table --dry: delete 2, replace 1, misses 0, multi-target 21 = 21. Lines 35073 (??_7) / 35074 (GetTrollBattle) stay.
  - NF514 rule: the respell removes no stand-in's table line (DefinitionManagerAPI had none), so no pk on leftovers is owed.
- Tracker dry run (expectation first: tracker/EXPECT_G1.txt; A = work/trk_base0, B = overlay work/ovl_trk_G1; full rec dumps compared,
  tracker/compare/trkcmp_G1.txt): exactly 0x006923A0 and 0x00856240 split_fixable -> agree_pdb, and 0x00859EF0 stays split_fixable with
  one spelling fewer (the UAE binding gone; the two other stand-in binders 0x008BEDC0 / 0x008C9DD0 remain). No other rec changed; 0 new
  splits; agree_pdb 31,964 -> 31,966. As stated.
- Hash-keyed lists: no SELF_SYMBOLS line (selves unchanged); no catalog change; no descriptive line (every gained / respelled name is in a
  PDB set: the 7 gained in FableWin only (one PDB), the IAE manager name and the letters in Ego_r + FableWin).
- **G1 is ready to land pending R517-1** (2 rows, 1 Option S unit). Closes research HOLDS lines 84 and 87 (HOLDS_CLOSE.tsv).

## Item 2: the CDraw2DText ctor 0x0064DA8A onto engine/NPlayerGui_CDraw2DText.h -- batch K1
- Lock NF517 on 0x0064DA8A (HEAD test prechecked first: work/pre_K1_tests.log; HEAD / new rows clang PASS: work/pre_K1.log).
- Row: the landed sibling 0x0064DA6E's form (CDRAWBASE_CTOR + VSLOTS) with 0x00443140's preamble (DEF_CLASS_BASE,
  CENGINEPERSISTENTPRIMITIVEBASE, CDRAWBASE_HANDLES, STLP_LIST_CLEAR_OUTOFLINE), HEAD's two `#pragma optimize` lines, and a `// Leaf:` line
  (HEAD had none). Test unchanged (self-contained flat model).
- Feasibility compile (work/old/K1a): vland RELOCATION_MATCH on both sides, first spelling. pk_all `--leaf` (new self): 0 NEQ. The leaf's
  list call now binds STLport's ??0?$_List_base@VCEnginePrimitive2DText@@...@QAE@ABV?$allocator@...@Z, a pick-any copy EQ 27 v 27 at
  0x00655B4E (leaf-referenced); the other gained copies are std NOADDR (allocator / _STLP_alloc_proxy / list / _List_base members).
  HEAD: one pick-any NOADDR ??0CRetailAllocator stand-in copy (dropped).
- Vftable: new ??_7CDraw2DText@NPlayerGui@@6B@ (Ego_d carved name set) has 2 slots: ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ
  (0x00646567's landed self) and ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ (line 37440 -> 0x00442760) = retail 0x0125A5D0 slots 0 / 1,
  slot count 2 = retail. HEAD's ??_7CDraw2DText@@6B@ had 1 slot (?v00@CDraw2DText). RHP10-7 (hp18tools/vtproof.py, VT_HDR =
  NPlayerGui_CDraw2DText): probe FableVt7Probe : NPlayerGui::CDraw2DText EQ 2 / 2 (evidence/VT7_probe.tsv); control (a sandbox root
  work/vtctl whose copy of the header drops the ClearPrimitivesIfNecessary override; rebuild/include untouched) turns slot 0 DIFF
  (CDrawBase's) (evidence/VT7_control.tsv). Slot 0 is the one that flips HEAD v new.
- K1 chain (tools/chain511.sh K1; then runpair / strict rerun with the CATALOG_FIELDS Module relabel applied, identical verdicts):
  - vland HEAD = new RELOCATION_MATCH. Strict (r449d, fresh, post-HP23): HEAD HEADER_POLICY (SHARED_HEADER_AVAILABLE CDrawBase +
    CDraw2DText) -> new **RELOCATION_MATCH PASS** (one WARN RELOC_NAME: the list callee -> 0x00655B4E, whose catalog label is the stand-in
    std_list_allocate_sentinel_0x34). So 0x0064DA8A leaves DEBT_BY_CLASS line 429 (DEBT.tsv narrows it).
  - objgate NOT_EQ by the form (gained std pick-any copies, the vftable 1 -> 2 slots, renamed externals); leaf raw-equal 1 / 1.
  - Layout (lay515, CDraw2DText -> NPlayerGui::CDraw2DText): sizeof 44 = 44, vfptr both, 1 v 1 field (m_entries / TextPrimitives at +0x28,
    no common name), 0 moved. (layout505 NO_DUMP on the HEAD model: a clang dump-form issue; lay515 is the record.)
  - name_gate 9 -> 5, NO_WORSE (SHARED_HEADER / X-self lines go; the remaining are the stand-in target 0x00655B4E's (split_unknown) and the
    ??_7 table line before TABLE_CHANGES applies). newname491: 0 conflicts, 0 includers.
  - Census (ref_scan505, 16 rows): the PDB ctor name is named only by 0x0043B570 (UND); ??_7CDraw2DText@NPlayerGui@@6B@ by no landed object;
    the old spellings only by 0x0064DA8A. Old stand-ins in code: CRetailList_node0x34 also in 0x00655C86 (its own TU-local
    ??0value_type@CRetailList_node0x34, a different symbol with its own line); `?v00@CDraw2DText` only here.
  - Definer link (stated first; 0x0064DA8A + 0x0043B570): 0 -> 0 duplicates; the PDB ctor NOW_RESOLVED in 0x0064DA8A; the stand-in ctor and
    ??_7CDraw2DText@@6B@ RESOLVED_TO_GONE; plant (copy of the new object, strongdefs505 = 1) +1 on the ctor, as stated.
  - Callees (rgate517 = rgate507 reading a sandbox table with K1's TABLE_CHANGES applied, work/tabK1): table re-derivation REPRODUCED 2
    (the ??_7 replace, the _List_base replace), the CDrawBase ctor a sidecar (line 12865). Differential / absolute FAIL on exactly two pairs,
    both explained: (1) ??0?$_List_base<CEnginePrimitive2DText>(const allocator&) -> 0x00655B4E, a compiler-derived std spelling at the same
    reloc target (HP21-4) whose target self is the stand-in ?std_list_allocate_sentinel_0x34 (HEAD's CRetailList_node0x34 pair was the
    same kind of DEBT), pk EQ 27; (2) ??_7CDraw2DText@NPlayerGui@@6B@ -> 0x0125A5D0, a datum whose base rec has no PDB spelling yet (it
    reads agree_std on the HEAD stand-in name). ??_7 definers FAIL by the intended vftable move (??_7CDraw2DText@@6B@ ->
    ??_7CDraw2DText@NPlayerGui@@6B@), planted control flags; the vftable proof is RHP10-7 above.
  - Table (TABLE_CHANGES.tsv): replace ??_7CDraw2DText@@6B@ -> ??_7CDraw2DText@NPlayerGui@@6B@ (0x0125A5D0); replace
    ??0CRetailList_node0x34 -> the std _List_base ctor (0x00655B4E); replace the R495-2 hand line ?v00@CDraw2DText -> the PDB slot
    ?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ (0x00646567). The derivation reads v00 as GONE (vftable data slots are not
    derived), and no other line records the PDB slot pair, so a replace where the brief said delete (same tracker result). apply_table --dry:
    replace 3, misses 0, 21 = 21.
  - Catalog: CATALOG_FIELDS.tsv Module CDraw2DText -> NPlayerGui::CDraw2DText; CATALOG.tsv CDraw2DText::CDraw2DText ->
    NPlayerGui::CDraw2DText::CDraw2DText. SELF_SYMBOLS.tsv: one replacement line.
  - T3: nf295 line 366 names 0x0064CC65 (a K1 callee target): pull and restore (T3_PULL.tsv). No line names the other K1 targets.
- Tracker dry run (expectation first: tracker/EXPECT_K1.txt; A = work/trk_base0, B = overlay work/ovl_trk_K1 with CATALOG.tsv first; full
  rec dumps, tracker/compare/trkcmp_K1.txt): exactly 0x0064DA8A and 0x00646567 split_fixable -> agree_pdb, 0x0125A5D0 agree_std ->
  agree_pdb, and 0x00655B4E split_unknown with its rival spelling now the std _List_base ctor (2 spellings before and after). No other
  rec; 0 new splits; agree_pdb 31,964 -> 31,967. As stated.
- **K1 is ready to land** (1 row, 1 unit). Closes research HOLDS line 85 (0x00646567 / 0x0064DA8A, R495-2); narrows DEBT_BY_CLASS line 429.
- Advisor follow-ups for G1 / K1 (after the runs above):
  - Table form changed to the brief's: TABLE_CHANGES `delete` of G1's UBE line and K1's v00 line (re-derived GONE), and the PDB slot pair as
    an `add` in each batch's HAND_TABLE_CHANGES.tsv (R495-2, NF516 I1's form): G1 MBE -> 0x006923A0 witness 0x008C74F0; K1
    ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui -> 0x00646567 witness 0x0064DA8A. apply_table --dry: G1 delete 3 + hand add 1, K1
    replace 2 + delete 1 + hand add 1, misses 0, multi-target 21 = 21. The resulting table triples equal the replace form the tracker runs
    above used, so those results stand (the combined run below re-confirms).
  - `.drectve` (tools/drectve517.sh, HEAD v new): EQUAL on 0x008C74F0, 0x008C7D30, 0x0064DA8A (evidence/drectve.txt).
  - K1 gained names (15) v the base rec dump's self_leaf: no landed self among them.
  - K1 class census over item 3's 90-row namer census objects (llvm-nm; evidence/K1_vt_census_90.txt): no object defines either ??_7CDraw2DText
    spelling; the PDB ctor is bound only by 0x0043B570; ClearPrimitivesIfNecessary@CDraw2DText is defined only by 0x00646567.

## Item 3: the 2DText / QuickAccessIcons DeleteData and Reset rows -- batch J1 (3 rows, 3 units)
- Rows (locks NF517, claimed after the HEAD tests prechecked: work/pre_J1_tests.log; HEAD / new rows clang PASS: work/pre_J1.log):
  - 0x00445120 Reset<CDraw2DText> and 0x00444750 Reset<CDrawQuickAccessIcons>: the landed NF428 Reset form (DELETEDATA_DECL_ONLY; siblings
    0x004441A0 / 0x004440C0 / 0x00444670).
  - 0x00443890 DeleteData<CDrawQuickAccessIcons>: the landed 0x00443520 / 0x00443820 DeleteData form on HP22's NPlayerGui_CDrawQuickAccessIcons.h
    with 0x00441CB0's preamble.
  - Tests unchanged (bare print / self-contained flat copies).
- RHP5-9 census (no locks; work/tc_cenJ1, tools/tcensus504.sh): the 90 text namers (tools/namers514.py: CDraw2DText, CDrawQuickAccessIcons,
  NPlayerGui_CDraw2DText / _CDrawQuickAccessIcons, PDraw2DText / PDrawQuickAccessIcons, FABLE_RETAIL_CPLAYERGUI_MEMBERS and the stand-in names,
  minus the four batch rows), vland 90 / 90 MATCH or RELOCATION_MATCH. Emitters of the new self names (HITS.tsv): DeleteData<QAI>: 0x0043B570,
  0x00441CB0, 0x00442DA0; Reset<2DText>: 0x0043B570; Reset<QAI>: 0x0043B570. The old stand-ins (Destroy_00444d70, Destroy_00443890,
  CCountedPointer_00443890 / _00444d70, Cleanup_00441cb0) appear in no other source (grep of rebuild/src and rebuild/tests: the three rows only).
- G1 layout (lay515, HEAD v new, evidence/layout/): CCreatureActionBase 168 = 168 (36 named fields, 0 moved), CCombatActionBase 276 = 276
  (27, 0 moved), CDefLookup 40 = 40 (4, 0 moved). SAME.
- pk_all `--leaf` on the emitters (tools/pk515.sh with PKADDRS=work/addrs_j1.tsv, so the three new names map to their addresses rather than
  reading NOADDR; each `# leaf` = the row's own Leaf, checked against its source; evidence/census/pk_cenJ1/):
  - 0x0043B570: DeleteData<QAI> EQ 23 at 0x00443890, Reset<QAI> EQ 103 at 0x00444750, Reset<2DText> EQ 103 at 0x00445120 (all pick-any), plus
    DeleteData<2DText> EQ 23 at 0x00444D70 and both ??_G EQ 30. Its 37 NEQ copies are none of the unit's names: the other drawers' DeleteData
    copies and the 5 B ??1CDraw* copies (HEAD debt; ??1CDrawQuickAccessIcons / ??1CDraw2DText are RHP22-3 debt, not leaf-referenced).
  - 0x00441CB0 and 0x00442DA0: DeleteData<QAI> EQ 23 at 0x00443890; 0 NEQ in either object.
  So every new self lands pick-any (RHP1-3 / RHP5-9).
- J1 chain (tools/chain511.sh J1, post-HP23):
  - vland HEAD = new: 3 / 3 RELOCATION_MATCH. Strict (r449d, fresh): PASS both sides on all three; the HEAD STANDIN_LEAF warnings on the two
    Reset rows and the stand-in RELOC_NAME lines go. One new RELOC_NAME on 0x00444750 (DeleteData<QAI> -> 0x00443890 labelled
    `_global::DeleteObject_00443890`) goes with the CATALOG.tsv relabel.
  - objgate NOT_EQ by the form on all three, graded by R514-1: the Reset rows gain pick-any ??0CCPPointerInfo + ReleaseData<X> (FableWin
    names, NOADDR, not leaf-referenced) and drop the stand-in ??0SCountBlock; 0x00443890 gains 49 - (Reset rows' 2) pick-any copies. pk_all
    `--leaf` on the new objects (PKADDRS with every gained landed self mapped; evidence/pk_leaf, pk_leaf_b): 0 NEQ in all three.
    0x00443890's gained landed selves all EQ at their own rows: ??1CDrawQuickAccessIcons EQ 296 at 0x00441CB0 (the only leaf-referenced
    copy), ??_GCDrawQuickAccessIcons EQ 30 at 0x00442DA0, ?Clear@CEnginePrimitiveHandle EQ 57 at 0x0041BE70, ??1CEnginePrimitiveHandle EQ 93
    at 0x0041C4A0, ??_GCEnginePrimitiveHandle EQ 114 at 0x0041C500; ~vector<CEnginePrimitiveHandle> EQ 50 at 0x00440C40 (stand-in self there);
    the rest std / FableWin NOADDR. Gained non-std names are all in a PDB set except ??_7CEnginePrimitiveHandle@@6B@, the one-slot COMDAT
    vftable (??_E) that the landed 0x00442DA0 already emits identically with its table line to 0x0122F598 (RHP22-4: no probe owed).
  - ??_7 / ??_G definers: PASS on the two Reset rows; FAIL on 0x00443890 exactly by those pick-any copies (??_7CEnginePrimitiveHandle,
    ??_GCDrawQuickAccessIcons, ??_GCEnginePrimitiveHandle; HEAD defines none); the planted control flags on all three (R514-1).
  - name_gate NO_WORSE 3 / 3 (0x00443890 0 -> 0, 0x00444750 5 -> 1: the catalog RELOC_NAME above, 0x00445120 5 -> 0); newname491 0 conflicts,
    0 includers. Callees (rgate507): differential + absolute PASS on all three.
  - Table re-derivation: GONE ?Destroy_00443890 (witness 0x00444750) and ?Destroy_00444d70 (witness 0x00445120), add the two PDB DeleteData
    pairs = TABLE_CHANGES.tsv's two replaces; the ??1CDrawQuickAccessIcons pair of 0x00443890 is a sidecar (line 15682, witness 0x00442DA0);
    the old ?Cleanup_00441cb0@T@@QAEXXZ binding had no table line, so nothing is deleted for it. No other object emits the old stand-in
    spellings (census), so no pk on leftovers is owed (NF514 rule).
- J1 `.drectve` HEAD v new (tools/drectve517.sh): see evidence/drectve.txt (all EQUAL). Layout (lay515): 0x00444750 CCountedPointer_00443890 ->
  CCountedPointer<NPlayerGui::CDrawQuickAccessIcons> and 0x00445120 CCountedPointer_00444d70 -> CCountedPointer<NPlayerGui::CDraw2DText>: sizeof
  8 = 8, no vfptr, 2 v 2 fields, no common named field, 0 moved; 0x00443890 had no class at HEAD (`struct T`).
- J1 definer link (stated first: evidence/deflink_expect_stated.txt; 10 objects: 3 unit + 0x0041BE70 / 0x0041C4A0 / 0x0041C500 (compiled for
  this, work/tc_defJ1, 3 / 3 MATCH or RELOCATION_MATCH) + 0x00441CB0 / 0x00442DA0 / 0x0043B570 / 0x00444D70): HEAD 7 LNK4006 -> new 2, and
  every one of them, on both sides, is ?Clear@CEnginePrimitiveHandle@@QAEXXZ or ??1CEnginePrimitiveHandle@@UAE@XZ: the strong landed rows
  0x0041BE70 / 0x0041C4A0 against the pick-any EQ copies the drawer objects (0x00441CB0, 0x00442DA0, 0x0043B570 and now 0x00443890) already
  carry; the linker reports each strong definition against the first object in link order, which is now 0x00443890. So the duplicated-name set
  is the same HEAD v new ({Clear, ??1CEnginePrimitiveHandle}, HEAD debt), and no new name is duplicated. My stated "HEAD 0" missed these two
  pre-existing names (the census stated only the unit names). @OnDie@4 RESOLVED_TO_GONE; the three stand-in UNDs GONE_UNRESOLVED; no new
  unresolved name. Plant (plant_j1.obj, strongdefs505 = 3, clang PASS first): +3 LNK4006 exactly on DeleteData<QAI>, Reset<QAI>,
  Reset<2DText>, as stated.
- J1 tracker dry run (expectation first: tracker/EXPECT_J1.txt; A = work/trk_base0, B = overlay with CATALOG.tsv first): exactly 0x00443890
  split_unknown -> agree_pdb and 0x00444750 / 0x00445120 / 0x00444D70 split_fixable -> agree_pdb; no other rec; 0 new splits; agree_pdb
  31,964 -> 31,968 (tracker/compare/trkcmp_J1.txt).
- Hash-keyed lists: no datum_witnesses / einit line names any of the six rows; no descriptive_names line names them. SELF_SYMBOLS.tsv:
  replacement lines (K1 1, J1 3). Every new name is in Ego_r + FableWin (the one exception, K1's ??_7CDraw2DText@NPlayerGui@@6B@, is in the
  Ego_d carved set: one PDB, no descriptive line). No DESCRIPTIVE line.
- **J1 is ready to land** (3 rows, 3 units). Closes DEBT_BY_CLASS line 431 (DEBT.tsv).

## All three batches
- Combined tracker run (expectation first: tracker/EXPECT_ALL.txt; final table form incl. HAND_TABLE_CHANGES; CATALOG.tsv first): exactly the
  11 stated recs, 9 moves to agree_pdb, 0x00859EF0 / 0x00655B4E spellings only, 0 new splits; agree_pdb 31,964 -> 31,973
  (tracker/compare/trkcmp_ALL.txt).
- lint499: OK G1 (accept 2, table 4), K1 (accept 1, table 4), J1 (accept 3, table 2). origcheck506 + test cmp: 0 stale (re-run last, after
  HP23; HP24 had not changed any of the six rows or tests at that point).
- New tools (tools/): chainG517.sh (the Option S chain: chainS511 + objgate / layout / newname / rgate507), strict1.sh (compile-only strict run
  of landed rows), rgate517.py (rgate507 with RG_TABLE / RG_ROOT: a sandbox table with the batch's TABLE_CHANGES applied), drectve517.sh
  (.drectve HEAD v new). hp18tools/vtproof.py path fixed to this folder. tools/PATCHES unchanged from NF516.
- Hand-back status:
  - G1 (0x008C74F0 owner + 0x008C7D30 thin, 1 Option S unit): ready **pending R517-1** (the new strict CDefinitionManager line, booked as DEBT).
  - K1 (0x0064DA8A): ready.
  - J1 (0x00443890, 0x00444750, 0x00445120): ready.
  - Held: none.
- Locks: all six released at hand-back (LOCKS.txt).
- work/ shrunk with clean.py (single tracker B runs, their overlays, old G1 objects, the s_unit / vtctl sandboxes; trk_ALL_B, trk_base0, census and batch objects kept).
- Corrections (read these over the earlier paragraphs): the "replace (not delete)" table lines in items 1 and 2 are SUPERSEDED by the
  delete + HAND_TABLE_CHANGES add form (see "Advisor follow-ups"); route.txt of G1 / K1 now say so. K1's RGATE.tsv / TABLE_DERIVED.tsv were made
  against the replace-form sandbox table (work/tabK1); a vftable-slot hand line reads GONE there by design (rgate derives no vftable data
  slots), which is why the slot pair goes in HAND_TABLE_CHANGES. J1's stated "HEAD 0 duplicates" was wrong: 7 -> 2, all on the two
  pre-existing CEnginePrimitiveHandle names (above).
- G1 census (REFS.tsv): the stand-in ?GetPDefFromGlobalIndex@DefinitionManagerAPI is named only by 0x008C74F0; the PDB IAE name is in 425
  sources (TOO_MANY: engine/CDefinitionManager.h declares it and defines an inline body under its opt-ins), so its census is the table: line
  34753 -> 0x009ADA10 (witness 0x008C7A70); G1 only binds it (UND), defines no copy.
- Final staleness (after the gates): the repo's reloc_bindings.tsv and build_candidates.ps1 equal the work/rsroot copies the gates used; no
  rebuild/include file is newer than the post-HP23 base run; no oracle.tsv in batches/, tools/, tracker/ or evidence/.
