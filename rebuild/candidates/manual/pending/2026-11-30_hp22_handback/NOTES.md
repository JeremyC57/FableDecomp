# HP22 (2026-11-30) notes

## Setup
- Tools: HP21's hand-back tools/ copied, with every /w22/agentHP21 write path rewritten to agentHP22 (tools/c31w keeps its agentC31W read
  paths and is not used for writes). work/inc_head, inc_new and inc_gate are `cp -r` copies of rebuild/include (inc_head diff -rq equal, and
  still equal before the final gates). inc_new = HEAD + my new header. inc_gate = inc_new + HP21's waiting NPlayerGui_CDrawHealth.h
  (HEADERS_WAITING: the HP21_DECLS ctor opt-in). work/root_{head,new,gate} come from tools/mkroot.sh (`ln -sfn` only). FABLE_HDR_OVERLAY is
  unset on every compile.
- Repo scan after the roots (`find -newer BRIEF.md`): README.md, rebuild/COVERAGE.*, rebuild/manifest/landed_metrics.json and .git. These
  are the coordinator's landing writes, not mine; I wrote nothing in the repo.
- New tools: cc_hp22_i1.sh, job_hp22_i1.sh, job_hp22_i1b.sh, link_hp22_i1.sh, mkunitdir_hp22.py (mkunitdir with a pay/evidence dir and an
  optional test).

## Item 1: the CDraw2DText trio + 0x00646567 -- READY, unit UNITS/hp22_2dtext_dtor (4 rows) + HEADERS/ (new NPlayerGui_CDraw2DText.h)
- **Layout (stop rule checked first):** struct_layouts_egor.tsv has CDraw2DText (56 bytes): CDrawBase as 11 padding ints (44), then
  TextPrimitives (list<CEnginePrimitive2DText>) at +44. Nothing is missing, so the stop rule did not fire. Retail size 0x2C: the landed
  0x0043B570 models CDraw2DText as `_body[0x2c - 0x28]` and graded RELOCATION_MATCH on its `new`. Ego_r's 12-byte list is the STLport
  sentinel pointer (4 bytes), so TextPrimitives is at +0x28. That matches the landed ~CDraw2DText 0x00443140, which clears the list at +0x28.
- **New header** (HEADERS/rebuild/include/engine/NPlayerGui_CDraw2DText.h, add-only as a new file, in the Perceivers form): `class
  CDraw2DText : public CDrawBase`, ungated. It declares the ctor (0x0064DA8A), Draw (0x006541D1),
  AddText(const C2DVector&, const CWideString&, const CFontBank&, const CRGBColour&, float, EEngine2DLayer, bool) (0x0064B6DA) and
  `virtual void ClearPrimitivesIfNecessary()` (0x00646567). All four are in Ego_r and FableWin, and ClearPrimitivesIfNecessary is `UAE` in
  both. It is slot 0 of the class's vftable 0x0125A5D0 in rtti-vtables-full.tsv (slot 1 is the shared 0x00442760). The private member is
  `std::list<CEnginePrimitive2DText> TextPrimitives`, from the existing engine/CEnginePrimitive2DText.h (sizeof 0x2C asserted there). The
  header has `FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDraw2DText) == 0x2c)`. No landed source, test or header includes the new file (grep:
  0), so equiv_check has an empty closure (vacuous) and a planted token would flag nothing; only the unit rows reach the header, as new texts.
- **r449d census (advisor: before any gate):** hdrpolicy_rows.py over the 14 landed sources that name CDraw2DText, HEAD text against
  inc_head v inc_new (evidence/r449d_2dtext_full.txt). Six rows gain `SHARED_HEADER_AVAILABLE CDraw2DText`: 0x0064B6DA, 0x0064DA8A,
  0x006541D1, 0x0043B570, 0x00439070 and 0x00438010. All six already carry other lines, so none flips; they are DEBT lines. One row flips:
  **0x00646567** (ClearPrimitivesIfNecessary), whose only local class is `struct CDraw2DText`. A strict grade of its HEAD text confirms the
  flip: RELOCATION_MATCH PASS on root_head, HEADER_POLICY on root_new (work/g_r449d). No byte- and symbol-identical port exists (any spelling
  on the header changes the self), so HP21-1 cannot be met. The row is ported into the unit with a self respell (RULINGS_NEEDED RHP22-2).
- **0x00444D70 is in the unit** (RULINGS_NEEDED RHP22-1): reloc_bindings line 6389 `@CTCMapwho_Cleanup@4 00443140 00444d70` is the rival
  that keeps 0x00443140 split_unknown. The brief said "binds the same stand-in"; it actually binds a different stand-in at the same address.
  It moves onto 0x00443640's explicit-instantiation form (R514-1). Its HEAD self is ?CTCMapwho_OnDie@@YIXPAVCTCMapwho@@@Z (C++-mangled; only
  the Cleanup callee was extern "C"). Reset 0x00445120 (not mine) keeps its ?Destroy_00444d70 binding.
- Locks: 0x00443140, 0x00443BB0, 0x00444D70, 0x00646567. Each HEAD row + test was prechecked PASS before its lock (work/pre_head_i1.log).
  The new rows were prechecked PASS (work/pre_new_i1.log, pre_new_i1b.log, pre_new_i1c.log for the new test).
- **Rows (rows/i1/):**
  - 0x00443140, 0x00443BB0 and 0x00444D70 share one TU body, 0x00441C20's form: DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE,
    CDRAWBASE_HANDLES, _IMPLICIT_DTOR and STLP_LIST_CLEAR_OUTOFLINE, then NPlayerGui_CDrawBase.h, CEnginePrimitiveHandle.h, the new header,
    CCountedPointer.h, and `template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDraw2DText>::DeleteData(void*);`. They differ only in
    the Leaf line and comments.
  - Selves: **??1CDraw2DText@NPlayerGui@@QAE@XZ** (FableWin 0x01A8DB20, one PDB), **??_GCDraw2DText@NPlayerGui@@QAEPAXI@Z** (FableWin
    0x01A8C760, one PDB), **?DeleteData@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@SIXPAX@Z** (Ego_r + FableWin).
  - 0x00646567: the same retail CDrawBase branch plus VSLOTS, and `void NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary() { if
    (!Drawing) TextPrimitives.clear(); CDrawBase::ClearPrimitivesIfNecessary(); }` under the row's kept `#pragma optimize("s",on)`. Self
    **?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ** (Ego_r + FableWin). Its test bound the old free-function symbol, so it
    gets the R490-3 edit: rows/i1/00646567_test.cpp includes the same headers and defines the two callees locally (the list clear's explicit
    specialization and the base member). The other three tests are unchanged flat self-contained copies (RHP11-3).
- **Deciding test (before any grade; evidence/i1/objcmp_*, pk/):**
  - objcmp HEAD v new: the leaf is raw-equal in all four (??1 75 v 75, ??_G 30 v 30, DeleteData 23 v 23, slot 0 25 v 25).
    - 0x00443140's only UND change is the list clear, from the one-argument stand-in spelling to the two-argument
      ?clear@?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXXZ.
    - 0x00646567 moves helper_440770 to that clear and base_644627 to ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ.
    - No ??_7 / ??_R / ??_E is defined in any of the 8 objects (evidence/i1/vt7.txt); HP21's vt_plant lists its own, so the reader is not blind.
  - pk_all `--leaf=<row Leaf>` `--addrs=work/addrs_dr.tsv` (each `# leaf` line names the self): **0 NEQ in all 4 new objects** (0x00646567's
    new object emits no copy at all besides its self: evidence/i1/pk/pk_new_00646567.tsv, run after the advisor check). Each
    object's copies of the other trio members read EQ at their addresses (??1 EQ 75 at 0x00443140 with leafref y; ??_G EQ 30 at 0x00443BB0;
    DeleteData EQ 23 at 0x00444D70), and ~vector<CEnginePrimitiveHandle> reads EQ 50 at 0x00440C40. The rest are NOADDR std list / vector
    internals, none leaf-referenced.
  - **RHP20-1 gate:** scratch rows/i1/0043b570_2dt.cpp is HP21's rows/i3/0043b570_hp.cpp with CDraw2DText's one-line model dropped for the
    new header (root_gate). Against that control (HP21's file recompiled on the same tree), exactly the three 2DText lines flip:
    **DeleteData NEQ 63 -> EQ 23 at 0x00444D70, ??1 NEQ 51 -> EQ 75 at 0x00443140 (reach y), ??_G NEQ 71 -> EQ 30 at 0x00443BB0.** Four new
    NOADDR std list internals appear and nothing else changes (evidence/i1/pk/scr_v_ctl.txt).
- Gained names (evidence/i1/gained_names.tsv): 20 DEFs: 2 in both PDB sets, 6 FableWin only, 12 STLport internals, none in neither. No
  landed `// Leaf:` line or self_symbols line names any of them; 0x00440C40's self is the stand-in ?Destroy@Vec@@QAEXXZ, and it is in the
  link set.
- **Grades HEAD v new** (work/g_i1n, g_i1s, g_i1sl, g_i1b*):
  - STRICT=0: RELOCATION_MATCH PASS for all 4 on both sides.
  - strict: PASS for all 4 on both sides; 0x00646567 is strict PASS on new with its test edit (without the edit it was LINK_FAIL: the old
    test called the old symbol).
  - strict leaf (new): PASS for all 4. Not worse.
- **Callee** (evidence/i1/callee/; reloc_identity.check, data references included). Differential, every pair at the same target:
  - 0x00443140: the clear one-arg -> two-arg at 0x00440770.
  - 0x00443BB0: ?Dtor_00443140@T@@QAEXXZ -> ??1CDraw2DText at 0x00443140.
  - 0x00444D70: @CTCMapwho_Cleanup@4 -> ??1CDraw2DText at 0x00443140.
  - 0x00646567: ?helper_440770 -> the two-arg clear at 0x00440770, and ?base_644627 -> ?ClearPrimitivesIfNecessary@CDrawBase at 0x00644627.
  - Absolute: the CDrawBase pair is SELF (0x00644627). ??1CDraw2DText is NO_SELF only because self_symbols has no 0x00443140 line (its Leaf
    is the self). 0x00440770 is DIFF_AT_LANDED: its self is the one-argument stand-in clear (NAME_FIXES line; HP21-4). free / delete are
    library. Hard 0.
- **Census:**
  - Old spellings, text and table: ??1CRecordWithVectorAndList (only 0x00443140, no table line); ?Dtor_00443140@T (only 0x00443BB0);
    @CTCMapwho_Cleanup@4 (only 0x00444D70: 0x00AECBF0 declares a C++-mangled CTCMapwho_Cleanup, another symbol; table line 6389 only);
    helper_440770 / base_644627 (only 0x00646567, one table line each).
  - New spellings (R508-2): rebuild/include has no inline body that destroys a complete CDraw2DText (CPlayerGui.h only forward-declares it).
    0x0043B570's HEAD local model emits ??_G EQ 30, DeleteData EQ 23 and a pick-any ??1CDraw2DText copy NEQ 5 v 75 (reach n), per HP21's HEAD
    pk evidence/i2/pk/pk_head_0043b570.tsv. The unit newly lands ??1CDraw2DText, so RHP19-1's first clause applies. That copy is EQ in the
    scratch (the HP20 cycle clause), so it is a DEBT line, not a hold (RULINGS_NEEDED RHP22-3).
- **Definer link** (expected stated in tools/link_hp22_i1.sh before the run; evidence/i1/link/):
  - Set: the 13 other landed text namers, 0x00440C40, 0x00440770, 0x00644627, 0x00644D0E and 0x00445120 (HEAD objects in catalog mode),
    plus the 4 unit rows HEAD v new.
  - **HEAD has 1 duplicate (PeekGuiDef 0x00439070 v 0x0043B570), new the same 1, added 0.** The control (+ t2d_plant.obj, one strong
    ??1CDraw2DText) adds exactly +1, that symbol (v 0x0043B570's pick-any copy), as stated.
  - Unresolved: @CTCMapwho_Cleanup@4 and the stand-in callees are gone. **One reference HEAD resolved is now unresolved:** HEAD 0x00443140's
    one-argument clear resolved to 0x00440770's stand-in self, and the new two-argument spelling has no landed definer. This is the same
    class as HP21's 0x0043F230, except that HEAD resolved it here. Route: respell 0x00440770's self (NAME_FIXES / DEBT lines).
- **Table** (UNITS/hp22_2dtext_dtor/TABLE_CHANGES.tsv): replace line 6389 -> ??1CDraw2DText (witness 0x00444D70); replace line 7494's
  one-arg clear -> two-arg (witness 0x00443140); replace ?helper_440770 -> two-arg clear (witness 0x00646567); replace ?base_644627 ->
  ?ClearPrimitivesIfNecessary@CDrawBase (witness 0x00646567; the pair keeps 0x00644D0E's line, HP21-2); add ??1CDraw2DText 00443140 00443bb0.
  Every line a unit row witnesses re-derives from its new object (the callee pairs). apply_table --dry: `{'replace': 4, 'add': 1} misses 0`,
  multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
- Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks have 0 lines for the 4 addresses (case-blind). T3_PORT_QUEUE: no line
  names 0x00443140 / 0x00443BB0 / 0x00444D70 / 0x00646567 / 0x00440770 / 0x00644627 in any column.
- Catalog (UNITS/hp22_2dtext_dtor/CATALOG.tsv):
  - 0x00443140 -> NPlayerGui::CDraw2DText::~CDraw2DText;
  - 0x00443BB0 -> ``NPlayerGui::CDraw2DText::`scalar deleting destructor'``;
  - 0x00444D70 -> CCountedPointer<NPlayerGui::CDraw2DText>::DeleteData (modules as named);
  - 0x00646567's catalog name was already NPlayerGui::CDraw2DText::ClearPrimitivesIfNecessary.
- **Tracker dry run** (expected first: work/trk/i1_expect.txt; evidence/i1/trk/; REPO_STABLE): **exactly the stated moves:**
  - 0x00443140 split_unknown -> agree_pdb (SPLIT_CLOSED);
  - 0x00443BB0 standin -> agree_pdb;
  - 0x00444D70 split_unknown -> split_fixable (rival ?Destroy_00444d70 from Reset 0x00445120);
  - 0x00646567 agree_unverified -> agree_pdb;
  - 0x00644627 split_fixable -> agree_pdb (SPLIT_CLOSED);
  - 0x00440770 split_unknown 3 -> 3.
  - **0 NEW_SPLIT; agree_pdb 31,953 -> 31,957.** HEAD had already moved from the brief's 31,942.
- **Rechecked after NF515 landed** (coordinator message; tools/recheck_hp22_i1.sh):
  - Inputs: rebuild/include is still diff -rq equal to inc_head. The CDraw2DText namer list is the same 14 rows. The unit rows' HEAD
    sources and tests are byte-equal to orig/. The link-set sources predate the brief. The catalog lines are the same.
  - HEAD payloads re-pulled with recheck.py are equal to the graded ones (4 of 4, as parsed JSON), and the HEAD strict grades are again
    RELOCATION_MATCH PASS for all 4 (work/g_i1r).
  - Scratch gate and control recompiled, and HEAD 0x0043B570 compiled fresh (work/obj_i1r):
    - the scratch-v-control delta is identical, still exactly the three 2DText lines (evidence/i1/pk_after_nf515/scr_v_ctl.txt);
    - the only pk differences from the first run are source-column letters on NF515's newly landed DeleteData copies (0x00443520,
      0x004437C0, 0x00443B00), with the same verdicts;
    - fresh HEAD 0x0043B570 pk: ??1CDraw2DText NEQ 5 v 75 reach n, ??_G EQ 30, DeleteData EQ 23, Reset<CDraw2DText> EQ 103, as recorded
      above.
  - Tracker pair rerun (i1r): REPO_STABLE with the same input hash as the first run (NF515 had landed before that run), and the same 6
    moves. apply_table --dry again `{'replace': 4, 'add': 1} misses 0`.

## Item 2: the CDrawQuickAccessIcons pair -- READY, unit UNITS/hp22_qai_dtor (2 rows), no header change
- The header is unchanged: engine/NPlayerGui_CDrawQuickAccessIcons.h already has the real members and its 0x94 assert. The RHP20-1 gate
  needs no QAI ctor declaration, because 0x0043B570 news the PC subclass through its own model. So no opt-in is added, and none waits.
- 0x00443890 (DeleteData<QAI>, NF516's lane) stays out: it binds 0x00441CB0 as ?Cleanup_00441cb0@T@@QAEXXZ, which has no table line.
  0x00441CB0's only rival is the 0x00442DA0 line.
- Locks: 0x00441CB0 and 0x00442DA0. HEAD rows + tests were prechecked PASS before the locks (work/pre_head_i2.log), and the new rows were
  prechecked PASS (work/pre_new_i2b.log). Both tests are unchanged flat self-contained copies (0x00442DA0's test defines its own copy of the
  function; RHP11-3).
- **Rows (rows/i2/, 0x00441800's form):**
  - Defines: DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE, CINTELLIGENTPOINTER, CDRAWBASE_HANDLES, _IMPLICIT_DTOR, plus 0x0043B570's
    CIVCOUNTEDPOINTER, CENGINEPRIMITIVEHANDLE and CENGINEPRIMITIVEHANDLE_DTOR for the embedded ChargeUpPrimitiveHandle's inline destructor.
    Without those three the leaf was 263 v 296.
  - Text: `enum EXboxControllerButton;` (0x00437A10's form: CGamePlayerInterface.h declares it only under FABLE_RETAIL_EXPRESSION_FRAME),
    NPlayerGui_CDrawBase.h, CEnginePrimitiveHandle.h, the QAI header, CCountedPointer.h, and the DeleteData<CDrawQuickAccessIcons>
    instantiation alone.
  - Selves: **??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ** (Ego_r + FableWin) and **??_GCDrawQuickAccessIcons@NPlayerGui@@QAEPAXI@Z**
    (FableWin 0x01A8C460, one PDB).
- **Deciding test:**
  - objcmp HEAD v new: leaf raw-equal (296 v 296, 30 v 30). 0x00441CB0 has no UND change. 0x00442DA0 changes the callee stand-in to ??1QAI.
  - pk_all `--leaf`, with `--addrs` plus ??1CEnginePrimitiveHandle -> 0x0041C4A0 (work/addrs_i2.tsv): **0 NEQ in both new objects.** The
    copies read EQ at their addresses: ??_G 30 at 0x00442DA0, ??1 296 at 0x00441CB0 (leafref y), DeleteData 23 at 0x00443890, ~vector 50 at
    0x00440C40, ??1 / ??_G / Clear CEnginePrimitiveHandle 93 / 114 / 57 at 0x0041C4A0 / 0x0041C500 / 0x0041BE70. The rest are NOADDR std
    internals, none leaf-referenced.
  - **RHP20-1 gate:** rows/i2/0043b570_qai.cpp is the item 1 scratch with QAI's one-line model dropped for the header and the PC model's body
    re-based (0xa0 - 0x94). Against the item 1 scratch, exactly the three QAI lines flip: **??1 NEQ 51 -> EQ 296 (reach y), ??_G NEQ 71 -> EQ
    30, DeleteData NEQ 63 -> EQ 23**, plus 8 NOADDR vector<C2DCoordI> internals (evidence/i2/pk/scr_qai_v_2dt.txt).
- **Grades HEAD v new** (work/g_i2n, g_i2s, g_i2sl):
  - STRICT=0: PASS both sides.
  - strict: **HEADER_POLICY (HEAD) -> RELOCATION_MATCH PASS (new) for both** (their local models were the debt).
  - strict leaf (new): PASS both.
- Gained names (evidence/i2/gained_names.tsv): every gained DEF is in a PDB set or is an STLport internal; none is in neither. Three are
  landed Leafs / selves (0x0041C4A0, 0x0041BE70, 0x0041C500). Their copies read EQ, HEAD 0x00441CB0 already emits the same three, and their
  rows joined the link (below).
- **Callee** (evidence/i2/callee/): 0x00441CB0 pairs_same (3 pairs). 0x00442DA0 has one pair respelled at the same target
  (?CLandscapeBackgroundPatch_dtor_00441cb0@@YIXPAVCLandscapeBackgroundPatch@@@Z -> ??1CDrawQuickAccessIcons, 0x00441CB0). Absolute: it is
  DIFF_AT_LANDED only against the unit's own old self. Hard 0.
- **Census:** old spellings: ??1CPrimitiveHandleSet_00441cb0 is named only by 0x00441CB0; ?CLandscapeBackgroundPatch_dtor_00441cb0 only by
  0x00442DA0 and its own test (a local definition), with one table line. New spellings: symscan over the 38 census objects
  (evidence/i2/symscan_cen_l2.tsv) finds only 0x0043B570 emitting QAI family names. Per its HEAD pk (evidence/i1/pk_after_nf515/
  pk_head_0043b570.tsv / HP21's): ??_G EQ 30, DeleteData EQ 23, ??1 NEQ 5 v 296 reach n. Same case as item 1: the cycle clause gives a DEBT
  line (RHP22-3).
- **Definer link** (expected stated in tools/job_hp22_i2.sh and link_hp22_i2b.sh before each run; evidence/i2/link/):
  - Set: 35 other text namers, 0x00440C40, 0x00443890, 0x00444750.
  - **HEAD 3 duplicates (ClearGui, DrawEffectAtPos 0x00652FA4 v 0x0064546F, PeekGuiDef), new the same 3, added 0.** The control (+
    qai_plant.obj) adds exactly +1, ??1CDrawQuickAccessIcons.
  - With 0x0041C4A0, 0x0041BE70 and 0x0041C500 added: **HEAD 5 (the two extra are HEAD debt: ??1CEnginePrimitiveHandle 0x0041C4A0 v 0x0043B570,
    Clear 0x0041BE70 v 0x00439070), new the same 5, added 0.**
- **Table:** TABLE_CHANGES replace ?CLandscapeBackgroundPatch_dtor_00441cb0 -> ??1CDrawQuickAccessIcons (witness 0x00442DA0, no other witness).
  apply_table --dry `{'replace': 1} misses 0`, 21 -> 21. Hash-keyed lists: 0 lines. T3_PORT_QUEUE: no line names either address.
- Catalog:
  - 0x00441CB0 -> NPlayerGui::CDrawQuickAccessIcons::~CDrawQuickAccessIcons;
  - 0x00442DA0 -> ``NPlayerGui::CDrawQuickAccessIcons::`scalar deleting destructor'`` (was _global::ScalarDeletingDtor_of_CEnginePrimitiveHandle_derived_00442da0).

## Item 3: F514-5, the two CTCPhysicsStandard force helpers -- IDENTITY SETTLED, generation NOT DONE (context), route below
- **Three sources agree** (evidence/i3/IDENTITY.tsv; the donor FableWin.exe was read with objdump, not copied):
  - **Address order:** FableWin 0x02AE2870 PerformForceUpdates, 0x02AE28A0 ApplyGravitationalForces, 0x02AE2990 ApplyEnvironmentalForces.
    Retail 0x008E5F00 (168 B) comes before 0x008E5FB0 (52 B).
  - **Call order:** FableWin PerformForceUpdates calls Environmental (ILT 0x01808E87 -> 0x02AE2990), then Gravitational (ILT 0x017DA046 ->
    0x02AE28A0). Retail PerformForceUpdates 0x008E5670 inlines the slot-49 / GetAirResistance half first, then the slot-48 gravity half.
  - **Content:** FableWin Gravitational calls GetWorldMap, GetGroundFaceNormalAt and ApplyAcceleration, as retail 0x008E5F00 does.
    FableWin Environmental calls GetAirResistance and C3DVector::operator*=(float), as retail 0x008E5FB0 does.
  - **Mapping:** 0x008E5F00 = ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ; 0x008E5FB0 = ?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ.
    Both are FableWin only (one PDB, no descriptive line).
- Census of the old spellings:
  - 0x008E5FB0's self ?AddToRenderList@CThing@@QAEXXZ comes from its rec / self_symbols. It has no Leaf line and no table line targets it;
    0x004C7AC0 keeps the name.
  - 0x008E5F00's self is ?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ (public QAE: a mis-spelling of 0x008E5670's IAE name, which agrees).
    No table line targets it.
  - Neither address is in OPEN.tsv or T3_PORT_QUEUE.
  - Expected moves when it lands: 0x008E5FB0 stays agree_pdb (the wrong two-set name becomes the right one-set name); 0x008E5F00 goes from
    agree_unverified to agree_pdb.
- **Route (next header brief):**
  - Add an add-only opt-in FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS in engine/CTCPhysicsStandard.h, next to PerformForceUpdates
    (`protected: void ApplyGravitationalForces(); // 0x008E5F00` and `void ApplyEnvironmentalForces(); // 0x008E5FB0`). It lands with its
    first definer (RHP20-2).
  - Port both rows from their local CTCPhysicsBase models onto CTCPhysicsBase.h / CTCPhysicsStandard.h. They need the slot 48 / 49 / 56
    virtuals (GetFeelsGravity, GetFeelsAirResistance, IsOnGround), Velocity +0x28, GetAirResistance (HP21's opt-in), GetWorldMap,
    ApplyAcceleration and CWorldMap::GetGroundFaceNormalAt.
  - Gates: r449d (both rows are already HEADER_POLICY with local CTCPhysicsBase / CTCPhysicsStandard / CWorldMap models), the equiv closure
    of CTCPhysicsStandard.h with a planted token, and the definer link with 0x008E5670 and 0x004C7AC0.
- F514-6 (functions.tsv misses 0x008E5FF0 / 0x008E6010): read only. My measurements: FableWin's environmental body is 69 B v retail's 52 B
  (cut at the int3 run, NF514's fold514), which supports the int3-cut length. Nothing in the boundary list was changed.

## Totals
- **hp22_2dtext_dtor** (0x00443140, 0x00443BB0, 0x00444D70, 0x00646567) + HEADERS/ NPlayerGui_CDraw2DText.h (new; lands with it):
  0x00443140, 0x00443BB0, 0x00646567 and 0x00644627 -> agree_pdb; 0x00444D70 split_unknown -> split_fixable.
- **hp22_qai_dtor** (0x00441CB0, 0x00442DA0), no header change: both -> agree_pdb.
- The two units are independent: they share no file, and hp22_qai_dtor needs no header.
- 0x0043B570 stays held. Its drawers still on one-line models: GuildSeal, Melee, MiniMap, AbilityButtons, QuestInfo. 2DText and QAI now
  read EQ in the scratch (rows/i2/0043b570_qai.cpp needs HP21's waiting Health ctor opt-in, the new 2DText header and the QAI header).
- Departures from the brief:
  - 0x00444D70 and 0x00646567 joined item 1 (RHP22-1 / RHP22-2).
  - Item 3 is identity and route only.
  - Every write went to absolute paths under my folder. No git, no rm; FABLE_HDR_OVERLAY was unset throughout.
- **Tracker dry runs** (expected first: work/trk/i2_expect.txt; REPO_STABLE, same input hash as item 1's run):
  - item 2 alone: exactly 0x00441CB0 split_unknown -> agree_pdb (SPLIT_CLOSED) and 0x00442DA0 standin -> agree_pdb; 31,953 -> 31,955.
  - both units: exactly the 8 stated moves, **0 NEW_SPLIT, agree_pdb 31,953 -> 31,959** (evidence/all/).

## Follow-up checks after the advisor's review
- **Item 2 `??_7` definers** (evidence/i2/vt7.txt): HEAD 0x00441CB0, new 0x00441CB0 and **new 0x00442DA0** each define `??_7CEnginePrimitiveHandle@@6B@`.
  HEAD 0x00442DA0 defined none, so the definer set gains 0x00442DA0. vtslots / vtread on all three copies: one slot, slot 0 =
  ??_ECEnginePrimitiveHandle@@UAEPAXI@Z, read DTOR against retail 0x0122F598 slot 0 = 0x0041C500. That is the same table HEAD's 0x00441CB0
  already emits, the link added no duplicate, and no ??_R or drawer ??_7 appears anywhere. HP21's vt_plant lists its ??_7 / ??_R0..4, so
  the reader is not blind. No override list is involved (CEnginePrimitiveHandle's own single-slot table), so I ran no FableVt7Probe;
  RULINGS_NEEDED RHP22-4 asks whether this reading suffices.
- pin_asserts: the only header change is a new file with one plain FABLE_STATIC_ASSERT. No existing assert moves, so there is nothing to pin
  (item 2 changes no header).
- Research HOLDS / DEBT_BY_CLASS: no line names 0x00443140 / 0x00443BB0 / 0x00444D70 / 0x00646567 / 0x00441CB0 / 0x00442DA0 / 0x00644627.
  Research HOLDS line 65 (0x008E5FB0 / 0x004C7AC0, F513-2) and line 81 (F514-6) stay open. Item 3 adds the third identity source, but no
  port landed.
- The "HEAD resolved the one-argument clear" DEBT line is confirmed on the decorated names: work/link1/unit_0.log has no unresolved line
  for ?clear@?$_List_base@UCListRecordWithWideStringAt24@@@std@@QAEXXZ, and unit_1.log lists the two-argument spelling unresolved from all
  four new objects.
- Tracker input hash recomputed at hand-back: bb83c56c5acf55bb5b1ea188b19199be, equal to every REPO_STABLE line. The repo files newer than
  my brief (functions.tsv, reloc_bindings.tsv, build_candidates.ps1, auto-re-candidates.tsv, descriptive_names.tsv, README.md,
  landed_metrics.json) are the coordinator's NF515 landing, not mine. functions.tsv is F514-6's file; I did not touch it.
