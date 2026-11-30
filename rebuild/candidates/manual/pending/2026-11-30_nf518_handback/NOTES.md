# NF518 notes (2026-11-30)

Setup: NF517's hand-back tools/, tracker/, hp18tools/ copied into this folder (agentNF517 / NF517 -> agentNF518 / NF518 in every file).
Base tracker run work/trk_base0 (tools/base512.sh: fresh rsroot / trk sandboxes, ns512 regenerated): agree_pdb **31,976** (NF517's
landing said 31,973: HEAD moved, HP24 is landing). Rebuilt again before each tracker compare.

## Item 1: AbilityButtons / GuildSeal DeleteData + Reset rows (batch A1) -- DONE, ready to land (4 rows, 4 units)
- Rows: 0x004439C0 `@OnDie@4` -> DeleteData<CDrawAbilityButtons>, 0x00444980 Reset<CDrawAbilityButtons>, 0x004454E0 `@OnDie@4` ->
  DeleteData<CDrawGuildSeal>, 0x00445520 Reset<CDrawGuildSeal>. All four names in Ego_r + FableWin (grep of the name sets).
  Ego_r CPlayerGui::PDrawAbilityButtons (+520) / PDrawGuildSeal (+472) are CCountedPointer<NPlayerGui::CDraw...> (struct_layouts_egor.tsv).
- Form: DeleteData rows = NF517 J1 0x00443890 form with HP23's 0x00441EE0 / 0x00444ED0 preambles (the `_PASS23` + `_IMPLICIT_DTOR`
  opt-ins); GuildSeal adds RHP23-2's row-local `template<> deque<pair<CCharString,long>>::~deque();`. Reset rows = NF428 form (J1's
  0x00444750). Tests unchanged (bare print / self-contained flat copies).
- T3: no T3_PORT_QUEUE line names any of the 4 rows or 0x00441EE0 / 0x00444ED0 / 0x004432B0 (grep, any column).
- Prechecks: HEAD tests clang PASS 4/4 (work/pre_A1_tests.log) before the locks; locks NF518 then HEAD + new rows clang PASS 8/8 (work/pre_A1.log).
- RHP5-9 census (no locks): text namers (tools/namers514.py: CDrawAbilityButtons, CDrawGuildSeal, the two header names, PDraw*,
  FABLE_RETAIL_CPLAYERGUI_MEMBERS and the 6 stand-in names) = 110 rows; minus the 4 batch rows = 106 compiled (work/tc_cenA1, vland 106/106
  MATCH or RELOCATION_MATCH). Old stand-ins (Cleanup_00441ee0 / _00444ed0, Destroy_004439c0 / _004454e0, CCountedPointer_004439c0 / _004454e0)
  appear in no other source or test (grep of rebuild/src, rebuild/tests, rebuild/include).
  Emitters of the new names: 0x0043B570 (all four), 0x00441EE0 / 0x00442F00 (DeleteData<AB>), 0x00444ED0 / 0x00445390 (DeleteData<GS>).
  pk_all `--leaf` (each `# leaf` = the row's Leaf; PKADDRS work/addrs_a1.tsv; evidence/A1_census_pk/): every copy of the four names EQ
  (DeleteData 23 v 23, Reset 103 v 103); 0 NEQ in the four drawer-pair objects; 0x0043B570's NEQ copies (38) are none of the unit's names
  (its 5 B ??1CDrawAbilityButtons / ??1CDrawGuildSeal copies are HEAD pick-any debt, not leaf-referenced: RHP22-3). So every new self lands pick-any.
- HEAD moved mid-run (coordinator: 3ce14f72ba, HP24 landed 0x004420D0 / 0x00443010 / 0x00443CF0 / 0x00444E90, an add-only opt-in in
  NPlayerGui_CDrawMeleeActionButtonEffects.h, table hand lines). None of A1's rows or tests changed; include reach checked below; rsroot /
  base tracker rebuilt after the chain and the HEAD sides recomputed. HP25 holds the CDrawQuestInfo pair and the 0x0043B570 unit: no lock
  or edit there (0x0043B570 is only compiled read-only as a census / link-set object, which takes no lock).
- Include reach after the HEAD move: none of the 8 A1 sources (HEAD and new) reaches NPlayerGui_CDrawMeleeActionButtonEffects.h or
  CDrawMiniMap.h (clang -M), and no file under rebuild/include, rebuild/src/compiled or rebuild/tests is newer than the A1 census payload
  (find -newer work/tc_cenA1/payload.json: empty), so every A1 compile (rows, census, link objects) ran on the post-HP24 tree. Base tracker rebuilt on the post-HP24 tree (work/trk_base0, agree_pdb 31,976; the pre-move run kept as
  work/trk_base0_pre); rsroot / oracles refreshed with it.
- A1 chain (tools/chain511.sh A1; UNITS.tsv: each row its own unit):
  - vland HEAD = new: 4 / 4 RELOCATION_MATCH. Strict (r449d): PASS both sides on all four; the HEAD STANDIN_LEAF and stand-in RELOC_NAME
    lines go; one RELOC_NAME on each Reset row (DeleteData -> 0x004439C0 / 0x004454E0 labelled `_global::DeleteObject_...`) goes with
    the CATALOG.tsv relabel (J1's case). No strict-debt row, so no pk owed for strict debt.
  - Leaf raw-equal 4 / 4 (tools/leafraw515.py). `.drectve` EQUAL 4 / 4 (tools/drectve517.sh, evidence/drectve.txt).
  - Layout (lay515): Reset rows CCountedPointer_004439c0 / _004454e0 -> CCountedPointer<NPlayerGui::CDrawAbilityButtons / CDrawGuildSeal>:
    sizeof 8 = 8, no vfptr, 2 v 2 fields, no common named field, 0 moved. The DeleteData rows had no class at HEAD (`struct T`).
  - objgate NOT_EQ by the form on all four, graded by R514-1: Reset rows gain pick-any ??0CCPPointerInfo + ReleaseData<X> (FableWin names,
    NOADDR) and drop the stand-in ??0SCountBlock; DeleteData<AB> gains 35 pick-any copies, DeleteData<GS> 24. Gained names (tools/gained518.py,
    work/A1_gained.tsv): every one is std or in a PDB set (??_7CEnginePrimitiveHandle@@6B@ in the Ego_d carved set).
  - pk_all `--leaf` on the 4 new objects (each `# leaf` = the row's Leaf; PKADDRS work/addrs_a1b.tsv with every gained landed self mapped;
    evidence/A1_pk_n): **0 NEQ**. Gained landed selves all EQ at their own rows: ??1CDrawAbilityButtons 297 at 0x00441EE0 and
    ??1CDrawGuildSeal 74 at 0x00444ED0 (the only leaf-referenced copies), ??_GCDrawAbilityButtons / ??_GCDrawGuildSeal 30, Clear 57,
    ??1CEnginePrimitiveHandle 93, ??_GCEnginePrimitiveHandle 114, ~vector<CEnginePrimitiveHandle> 50 at 0x00440C40; the rest NOADDR.
  - **~deque (RHP23-2): the row-local declaration IS needed in 0x004454E0.** A scratch compile without it (work/wd_dq, RELOCATION_MATCH)
    emits the shared STLport ~deque<pair<CCharString,long>> body as a pick-any copy that pk_all reads **NEQ 154 v 150 at 0x004432B0**
    (evidence/A1_pk_dq_without_decl). With the declaration the new object carries the name as UND only (llvm-nm), resolved by 0x004432B0
    in the definer link. Header body: HP23's DEBT line already covers it (no new line).
  - ??_7 / ??_G definers (rgate507): PASS on the Reset rows; FAIL on the two DeleteData rows exactly by the gained pick-any EQ copies
    (??_7CEnginePrimitiveHandle, ??_GCDrawAbilityButtons, ??_GCEnginePrimitiveHandle; ??_GCDrawGuildSeal), each copy's own row landed; the
    planted control flags on all four (R514-1). Callees: differential + absolute PASS 4 / 4.
  - Vftable slots: 0x004439C0's new object emits ??_7CEnginePrimitiveHandle@@6B@ (the table records it, line 21029 -> 0x0122F598, witness
    0x0041B800); its one .rdata DIR32 slot binds ??_ECEnginePrimitiveHandle@@UAEPAXI@Z, which no line records: HAND_TABLE_CHANGES add ->
    0x0041C500 (rtti-vtables-full.tsv 0x0122F598 slot 0), witness 0x004439C0. The other three objects emit no ??_7 (HEAD: none of the four).
  - name_gate NO_WORSE 4 / 4 (DeleteData 0 -> 0, Reset 5 -> 1 each: the catalog RELOC_NAME above); newname491 0 conflicts, 0 includers.
  - Table re-derivation (TABLE_DERIVED.tsv) = TABLE_CHANGES.tsv: replace ?Destroy_004439c0 / ?Destroy_004454e0 by the PDB DeleteData
    (witnesses 0x00444980 / 0x00445520); delete the two R495-2 hand lines ?Cleanup_00441ee0 (witness 0x004439C0) and ?Cleanup_00444ed0
    (witness 0x004454E0), both GONE; the ??1 pairs are sidecars (0x00442F00's / 0x00445390's lines). apply_table --dry (FABLE_ROOT = sandbox):
    replace 2 + delete 2, misses 0; HAND add 1, misses 0; multi-target 21 = 21. NF514 rule: no other object emits the old stand-in
    spellings (census), so no pk on leftovers.
  - Definer link (stated first: batches/A1/evidence/deflink_expect_stated.txt; 13 objects): HEAD 3 duplicates (@OnDie@4 strong twice +
    the two pre-existing CEnginePrimitiveHandle names) -> new 2 (Clear, ??1CEnginePrimitiveHandle: HEAD debt, strong landed rows v the
    drawer objects' pick-any EQ copies), so no new duplicated name; @OnDie@4 RESOLVED_TO_GONE; the 4 stand-in UNDs GONE_UNRESOLVED; no new
    unresolved name (the two drawer-ctor UNDs of 0x0043B570 on both sides). Plant (work/plantA1/plant_a1.cpp, strongdefs505 = 4, clang
    PASS first): +4 exactly on the four new names, as stated. (evidence/link_A1_def.txt, link_A1_plant.txt.)
  - Tracker (expectation first: tracker/EXPECT_A1.txt; A = post-HP24 base, B = overlay with CATALOG.tsv first): exactly the 6 stated moves
    into agree_pdb (0x00441EE0, 0x00444ED0, 0x00444980, 0x00445520 from split_fixable; 0x004439C0, 0x004454E0 from split_unknown); 0x0041C500
    only gains a witness (??_E = its ??_G twin); no @OnDie@4 side effect; 0 new splits; agree_pdb 31,976 -> 31,982 (tracker/compare/trkcmp_A1.txt).
  - Hash-keyed lists: no datum_witnesses / einit_anchors / einit_thunks / descriptive_names line names any of the four rows (grep by address). SELF_SYMBOLS.tsv: 4 replacement lines.
    Every new name in Ego_r + FableWin: no DESCRIPTIVE line. Catalog: CATALOG_FIELDS.tsv (Module) + CATALOG.tsv (name) for the two DeleteData rows.
  - Old stand-in spellings in code: only the four rows (grep of rebuild/src, rebuild/tests, rebuild/include). T3: no line (any column).

## Item 2: the two std list self respells (batches B1 = 0x00440770, B2 = 0x00655B4E)
- Binder census by retail call site (tools/callsites518.py: every E8 / E9 rel32 site in .text plus every absolute dword in the image;
  addresses only, evidence/callsites_518*.txt):
  - 0x00440770: calls from 0x00440EC3 (row 0x00440EC0, ~list_T_00440ec0), 0x004422F3 (row 0x004422F0, ~list_T_004422f0), 0x00443149
    (0x00443140), 0x00646573 (0x00646567), 0x0065424C (0x006541D1 CDraw2DText::Draw). No absolute reference.
  - 0x00655B4E: calls from 0x0064DAA8 (0x0064DA8A, the CDraw2DText ctor) and 0x006561BD (an unrowed 4-instruction function at 0x006561B6,
    a `list(const allocator&)`-shaped wrapper; no catalog row, so no landed binder). 0x00440EC0, 0x004422F0, 0x006561B6 themselves have no
    rel32 or absolute reference anywhere in the image.
  - Old self spellings: named by no other source, test, header, table line or datum / descriptive line (grep); only self_symbols.tsv.
- Element types: CEnginePrimitive2DText is 0x2C in Ego_r with its only non-trivial member CWideString Text at +0x24 (node 0x34), which is
  exactly 0x00440770's body (~CWideString at node +0x2C, free) and 0x00655B4E's malloc(0x34). 0x00443140 / 0x00646567 / 0x0064DA8A bind
  the std spelling through engine/NPlayerGui_CDraw2DText.h's `std::list<CEnginePrimitive2DText> TextPrimitives` (Ego_r
  CDraw2DText::TextPrimitives). **Guard holds** (HOLDS.tsv): 0x00440EC0 / 0x004422F0 (stand-in ?clear@list_T_<addr>@std@@, element type not
  provable: no referrer at all) -- not respelled, R495-2 hand lines added so the split shows; 0x006541D1 (provable type, but a row-local
  list-model port, not this unit) -- the reason 0x00440770 is a narrowing, not agree_std.
- New-spelling census (R508-2 by text + includer closure: headers that include engine/CEnginePrimitive2DText.h or name the class are only
  CEnginePrimitive2DText.h and NPlayerGui_CDraw2DText.h; tools/namers514.py over those tokens and the stand-in names = 23 rows; 21 compiled
  + 0x00438230 as a no-token control, work/tc_cenB, 22 / 22 RELOCATION_MATCH). Recall control: every reloc_bindings witness of either
  address (0x00443140, 0x00646567, 0x006541D1, 0x0064DA8A) is in the hit list. Emitters: **no object defines a copy of the std clear**
  (every binder uses the declaration-only STLP_LIST_CLEAR_OUTOFLINE: UND in 0x00443140, 0x00443BB0, 0x00444D70, 0x00646567, 0x0064DA8A);
  the std ctor is defined (pick-any) only by 0x0064DA8A, pk_all `--leaf` EQ 27 v 27 at 0x00655B4E, leaf-referenced (evidence/B_census_pk).
  The control row names none of them.
- Feasibility (first spelling each, no second needed): vland HEAD = new RELOCATION_MATCH for both rows on the STLport explicit-instantiation
  form (`template void std::_List_base<CEnginePrimitive2DText, ...>::clear();` /O2; `template ..._List_base(const allocator&);` under the old
  row's `#pragma optimize("s",on)`). pk_all `--leaf` on both new objects (`# leaf` = the new self): 0 NEQ, every gained copy pick-any NOADDR.
  `.drectve` EQUAL both. Gained names: std, ??1CEnginePrimitive2DText@@QAE@XZ (FableWin), and on B1 one compiler-generated
  ??_GCEnginePrimitive2DText@@QAEPAXI@Z (pick-any NOADDR, 33 B, not leaf-referenced; no PDB set: the like-for-like counterpart of HEAD's
  ??_GCListRecordWithWideStringAt24@@QAEPAXI@Z, which the HEAD object carried the same way) -- see RULINGS_NEEDED R518-1.
- Locks NF518 on 0x00440770 / 0x00655B4E after the HEAD tests prechecked (work/pre_B{1,2}_tests.log); HEAD + new rows clang PASS
  (work/pre_B1.log, pre_B2.log). Tests unchanged (self-contained flat models).
- Chains (tools/chain511.sh B1, B2; UNITS.tsv one row each):
  - vland HEAD = new RELOCATION_MATCH (both). Strict (r449d): PASS both sides (both). The one STANDIN_LEAF WARN on each new side is the
    catalog label (CGuiControlTreePane::SortTreeRecursively / std_list_allocate_sentinel_0x34), which CATALOG.tsv relabels.
  - Leaf raw-equal 1 / 1 each (leafraw515). `.drectve` EQUAL. Layout (lay515): B1 _List_base<CListRecordWithWideStringAt24> ->
    _List_base<CEnginePrimitive2DText, allocator<..> >: sizeof 4 = 4, no vfptr, 1 v 1 field, _M_node common, 0 moved. B2's HEAD self was
    a free function (no class; its local CircularNode_00655b4e is the node, not the self's class).
  - name_gate NO_WORSE (both); newname491 0 conflicts. Callees (rgate507): differential + absolute PASS (both). Table re-derivation: only
    sidecars (~CWideString, free; malloc), no line GONE: TABLE_CHANGES empty for both (no line ever recorded either old self spelling).
  - ??_7 / ??_G definers: B2 PASS; **B1 FAIL by one like-for-like rename**: HEAD defines ??_GCListRecordWithWideStringAt24@@QAEPAXI@Z, new
    ??_GCEnginePrimitive2DText@@QAEPAXI@Z (pick-any NOADDR, not leaf-referenced, in no PDB set). VC7.1 emits it from the STLport clear body
    for the element (HEAD's local model did the same). Its instructions, and those of the ??1 copy beside it, are identical HEAD v new with
    the class name masked (llvm-objdump mnemonics, evidence/B1_ggH_masked_insns.txt v B1_ggN_masked_insns.txt); precedent: the landed clear rows 0x006E4B90 /
    0x00A17390 / 0x007CBB80 emit ??_G<element> copies the same way (work/tc_prec, compile-only), none in a PDB set. No landed object or table line names the new ??_G. Planted control flags.
    RULINGS_NEEDED R518-1 (R505-3 / R510-6 by analogy).
  - Definer link B1 + B2 together (stated first: batches/B1/evidence/deflink_expect_stated.txt; 10 objects: the two unit objects + the
    census binders 0x00443140 / 0x00443BB0 / 0x00444D70 / 0x00646567 / 0x0064DA8A + the other binders 0x00440EC0 / 0x004422F0 /
    0x006541D1): HEAD 0 -> new 0 duplicates (0x0064DA8A's pick-any EQ ctor copy beside the new pick-any definition: no LNK4006, a pick-any
    COMDAT is not a duplicate); the std clear (5 UNDs) NOW_RESOLVED by 0x00440770; the two stand-in selves RESOLVED_TO_GONE; no new
    unresolved name. Plant (work/plantB/plant_b.cpp, a full class specialization with two strong out-of-class members, strongdefs505 = 2,
    clang PASS first; the first member-specialization try emitted nothing and was replaced before the run): +2 exactly, on the two new names.
  - pk_all `--leaf` on every object that emits a new name: the two new objects (0 NEQ) and 0x0064DA8A (std ctor EQ 27 v 27, leaf-referenced).
    The other binders emit no copy of either name (UND only), so they have no new object to pk.
  - Hand table lines (B1 HAND_TABLE_CHANGES.tsv, R495-2): ?clear@list_T_00440ec0@std@@QAEXXZ and ?clear@list_T_004422f0@std@@QAEXXZ ->
    0x00440770 (witnesses 0x00440EC0 / 0x004422F0; UND in their objects, RELOCATION_MATCH at the retail calls). apply_table --dry: add 2,
    misses 0, multi-target 21 = 21. reloc_identity.check (absolute, tools/ri518.py) on both binder objects: the stand-in clear -> 0x00440770,
    hard 0 (evidence/ri518_B1_hand.txt; R504-10).
- Tracker (expectation first: tracker/EXPECT_B.txt; A = work/trk_A1_A, the same post-HP24 tree; B = overlay with both CATALOG.tsv lines
  first): exactly as stated. 0x00655B4E split_unknown -> **agree_std** (1 spelling, self + 0x0064DA8A). 0x00440770 stays split_unknown,
  the stand-in self replaced by the std name: with the hand lines 4 spellings (std (self, 0x00443140, 0x00646567), CRetailTextList
  (0x006541D1), list_T_00440ec0, list_T_004422f0); control without them 2 spellings (tracker/compare/trkcmp_B_B.txt, trkcmp_Bn_B.txt).
  No other rec; 0 new splits; agree_std +1.
- Stop rule: not reached (both rows reproduced on the first spelling).
- Hash-keyed lists: no datum_witnesses / einit_anchors / einit_thunks / descriptive line names either row (grep by address). SELF_SYMBOLS.tsv one replacement line each. Catalog:
  CATALOG_FIELDS.tsv Module + CATALOG.tsv name relabel each. No descriptive line (compiler-derived std spellings, HP21-4 / NF301).
- **B1 is ready to land pending R518-1 (a narrowing); B2 is ready to land.**

## Item 3: F516-2, 0x0043E420 as an Option S thin row of 0x00438230 (batch C1) -- DONE, ready to land (2 rows, 1 Option S unit)
- **Membership decision: a member of 0x00438230's TU (player_gui.obj), not a separate retail function.** Evidence:
  - The thunk is compiler-generated (`??_9@$BA@AE`, the class-less __fastcall vcall{0} thunk): every TU that takes a pointer to a slot-0
    virtual emits it as a pick-any COMDAT and the linker keeps one copy, laid out in the slice of the object whose copy it kept. The PDB
    name sets carry no thunk records (grep: 0 hits for `??_9` in Ego_r / FableWin object lists), so membership is read from placement.
  - Retail placement: 0x0043E420 sits among player_gui.obj's COMDATs -- 0x0043E3D0 CSubtitleRenderer::CSetTextInfo::~CSetTextInfo,
    0x0043E4D0 CFontBank::GetVStringWidth, 0x0043E520 CWStringParser's `scalar deleting destructor' are all listed in Ego_r's
    release\player_gui.obj (egor_obj_functions.tsv), as is CPlayerGui::ClearGui (Ego_r 0x0044B060 = retail 0x00438230) and the drawer
    DeleteData / Reset COMDATs that follow at 0x00443xxx..0x00445xxx.
  - Its two retail referrers are player_gui.obj code: absolute pushes at 0x0043829A (inside ClearGui 0x00438230) and 0x00439A8A (inside
    DrawPreparePrimitivesForEngine 0x00439070); the libpk comparators 0x00C0A010.. / 0x00C24D10.. / 0x00C24E70.. call it (rel32) from far away
    (tools/callsites518.py).
  - The owner's compiled object defines ??_9@$BA@AE itself (llvm-nm on work/wd_C1n 0x00438230), and pk_all `--leaf` reads that copy EQ 4 v 4
    at 0x0043E420 (leaf-referenced from ClearGui).
- Rows (locks NF518, after the HEAD tests prechecked: work/pre_C1_tests.log; HEAD / new rows clang PASS, the thin row with PRE_INC = the
  overlay: work/pre_C1.log):
  - 0x00438230 owner: comment-only edit (a full `// Leaf: ?ClearGui@CPlayerGui@@QAEXXZ` -- HEAD had none, and s_unit_check needs one -- plus
    the owner note). UNITS.tsv its own unit; RESULTS old = new = self.
  - 0x0043E420 thin row: its comments (identity, TU evidence, `Option S`) + `#include "../src/compiled/00/43/CPlayerGui_ClearGui_00438230.cpp"`;
    the copied TU text is gone. UNITS.tsv unit 0x00438230, kind `S`; RESULTS old = new = ??_9@$BA@AE. Test unchanged (self-contained).
- Chain (tools/chainG517.sh C1 with OVL_INC = work/ovl_C1/include holding the new owner, on the new-side vland / strict / strict-leaf only):
  - vland HEAD = new: owner RELOCATION_MATCH, thin row MATCH. Strict-leaf (LANDVERIFY_STRICT_LEAF=1, overlay): the same. Leaf raw-equal 2 / 2.
  - Strict (r449d; R500-3: the unit's verdict is the owner's): owner HEADER_POLICY both sides (not worse, RHP6-1; its existing
    SHARED_HEADER_AVAILABLE lines, unchanged); the thin row goes HEADER_POLICY -> PASS (its HEAD copy of the TU text carried the same local
    models; not counted as a gain). name_gate NO_WORSE 2 / 2; newname491 0 conflicts.
  - objgate (R503-1 / R500-3 grading, informational): ALL_EQ on both rows; llvm-nm identical HEAD v new on both objects. `.drectve` EQUAL
    (tools/drectve517.sh, batches/C1/evidence/drectve.txt).
  - pk_all `--leaf` on both new objects: 0 NEQ (owner object: thunk copy EQ 4 at 0x0043E420; thin object: ClearGui EQ 133 at 0x00438230, strong).
  - Callees (rgate507): differential + absolute PASS; table re-derivation REPRODUCED 8 / 8 (the owner's lines); no line is witnessed by
    0x0043E420. ??_7 / ??_G definers PASS (none), planted control flags.
  - s_unit_check (repo tool on a sandbox root, symlinks by ln -sfn: tools/sunit518.sh, --objdir work/wd_C1n): `OK owner 00438230 ... members
    0043e420 implicit 0043e420 (DEF ok)`; 246 checked, 0 failed (the repo tree without the unit: 245, 0 failed). Planted control (thin Leaf
    -> the absent ??_9@$BIA@AE): FAIL "leaf not defined in the unit object", as it must.
  - Definer link (stated first: batches/C1/evidence/deflink_expect_stated.txt): HEAD (owner + 0x0043E420's copy TU + 0x00439070 + the three
    libpk comparators) **1 duplicate, ?ClearGui@CPlayerGui@@QAEXXZ (F516-2) -> new (one object per TU) 0**; ??_9@$BA@AE pick-any everywhere;
    no unresolved-name change. Plant (a copy of the new owner object, strongdefs505 = 1): +1 on ?ClearGui, as stated.
- Tracker (expectation first: tracker/EXPECT_C1.txt): 0 rec changes, as stated (tracker/compare/trkcmp_C1.txt). 0 new splits.
- Hash-keyed lists: no datum_witnesses / einit_anchors / einit_thunks / descriptive line names either row (the row_sha1 change moves
  nothing). No catalog change, no table change, no SELF_SYMBOLS line (selves unchanged; 0x0043E420 has no self_symbols line, its Leaf line rules).
- T3: no T3_PORT_QUEUE line names 0x00438230, 0x0043E420 or any of the owner's callee targets (columns 2 / 3, and `0x<addr>` anywhere).
- Closes research HOLDS line 88 (HOLDS_CLOSE.tsv).

## All four batches
- Combined tracker run (expectation first: tracker/EXPECT_ALL.txt; final table form incl. HAND_TABLE_CHANGES; CATALOG.tsv first): exactly
  the stated recs -- 6 moves into agree_pdb, 0x00655B4E -> agree_std, 0x00440770 split_unknown with 4 spellings, 0x0041C500 a witness only;
  0 new splits; agree_pdb 31,976 -> 31,982, agree_std 5,237 -> 5,238 (tracker/compare/trkcmp_ALL.txt).
- lint499: OK A1 (accept 4, table 5), B1 (accept 1, table 2), B2 (accept 1, table 0), C1 (accept 2, table 0), rerun after the last RESULTS
  edit. origcheck506: 0 stale (rerun last). The repo's reloc_bindings.tsv and build_candidates.ps1 equal the work/rsroot copies the gates
  used; no rebuild/include, src/compiled or tests file is newer than the A1 census payload. No includer of any of the 8 row files in
  rebuild/src or rebuild/tests (R508-1). No oracle.tsv in batches/, tools/, tracker/, evidence/.
- Hand-back status: A1 (4 rows) ready; B2 (1 row) ready, independent of R518-1 / R518-2; B1 (1 row) ready pending R518-1 (and R518-2 for
  the two hand lines) -- a narrowing; C1 (2 rows, Option S) ready. Held: none of the 8 rows (the guard holds are binders, HOLDS.tsv).
- New tools: callsites518.py (retail rel32 / absolute referrers, addresses only), gained518.py (gained names v PDB sets / landed selves),
  sunit518.sh (s_unit_check on an ln -sfn sandbox, with a planted control), ri518.py (reloc_identity.check absolute on landed objects).
  hp18tools/, tools/, tracker/ otherwise NF517's (paths respelled). tools/PATCHES unchanged.
- Locks: all eight released (LOCKS.txt). work/ shrunk with clean.py.
