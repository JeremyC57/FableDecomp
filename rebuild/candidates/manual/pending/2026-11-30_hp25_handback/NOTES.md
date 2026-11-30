# HP25 (2026-11-30) notes

## Setup
- Tools: HP24's hand-back tools/ copied, every /w22/agentHP24 path rewritten to agentHP25 (126 files). New: cc_hp25_i1.sh, job_hp25_i1.sh,
  cc_hp25_i2.sh, pk3diff.py.
- work/inc_head and work/inc_new1 are `cp -r` copies of rebuild/include (inc_head diff -rq equal at 05:21). Roots from tools/mkroot.sh
  (`ln -sfn` only). FABLE_HDR_OVERLAY is unset on every compile: the new side compiles through its own root.
- Repo scan after the roots (`find -newer BRIEF.md`): .git and docs/HANDOFF.md (the coordinator's). Nothing of mine.
- inc_new2 = HEAD + HP21's waiting NPlayerGui_CDrawHealth.h (HEADERS_WAITING, HP21_DECLS) + HP20's waiting
  NPlayerGui_CDrawSpiritTargetingCursor.h (HP20_DECLS) + a new add-only opt-in in engine/CDrawMiniMap.h (HP25_DECLS: the ctor declaration).

## Item 1: the CDrawQuestInfo pair (0x00443D70 / 0x00444EB0) -- deciding test and RHP20-1 gate PASS (no header change)
- **Existing definition (RHP24-2):** grep rebuild/include: only engine/NPlayerGui_CDrawQuestInfo.h defines NPlayerGui::CDrawQuestInfo;
  engine/CPlayerGui.h forward-declares it (lines 5 and 45). No other header, no other opt-in. The rows land on it **unchanged**: the
  header needs no edit (ungated real members, sizeof 0x5c, no destructor declared; the scratch ctor's `new` uses the existing
  FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23 declaration).
- **Rows (rows/i1/, 0x004420D0 / 0x00444E90's form):** the AB define set + FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE (retail calls
  _List_base<CCountedPointer<CQuestInfoElement> >::clear 0x00441140 out of line) + a declaration-only explicit specialization
  `template<> std::_List_base<long, std::allocator<long> >::~_List_base();` (RHP23-2's form; retail calls 0x0042AB73, the landed
  row's own local form did the same), and `template ... CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData(void*);` (0x00445370) alone.
  - Selves: 0x00443D70 `??1CDrawQuestInfo@NPlayerGui@@QAE@XZ` (Ego_r 0x00451240 + FableWin 0x01A8D340; unchanged; RESULTS both columns);
    its Leaf line is now the full symbol (HEAD's `// Leaf: ??1CDrawQuestInfo` prefix fails strict leaf: LEAF_MISMATCH, work/old/g_i1sl_v1).
    0x00444EB0 `??_GCDrawQuestInfo@NPlayerGui@@QAEPAXI@Z` (FableWin 0x01A8C3E0, one PDB) for the stand-in `?VecDel@T@@QAEPAXI@Z`. No
    descriptive_names line names either address (none to remove).
  - Tests unchanged: both are flat self-contained copies (no engine include; RHP11-3). Prechecks PASS (work/pre_i1.log). Locks: 0x00443D70, 0x00444EB0.
- **Stop rule did not fire: the header members reproduce ~CDrawQuestInfo raw-equal** (evidence/i1/objcmp_*.txt): 147 v 147 raw and masked;
  30 v 30.
  - 0x00443D70: strong stand-in `?DestroyDrawQuestInfo@@YIXPAVCDrawQuestInfo@NPlayerGui@@@Z` gone; UND clear respelled
    `?clear@?$_List_base@V?$CCountedPointer@UCQuestInfoElement@@@@...` -> `...@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@...` (same target
    0x00441140); gains DeleteData<CDrawQuestInfo>, the STLport list / vector internals; the local `_Vector_base<T>` / `list<T>` spellings go.
  - 0x00444EB0: strong `?VecDel@T` -> pick-any ??_G; UND `?Dtor_00443d70@T@@QAEXXZ` -> ??1CDrawQuestInfo (a pick-any copy in the object);
    UND gains ??1CWideString, ~_List_base<long>, clear, _free (the inlined destructor's callees).
- **pk_all `--leaf`** (evidence/i1/pk/, `# leaf` lines name each row's self; --addrs = work/addrs.tsv = HP24's addrs_i2.tsv): **0 NEQ in both new
  objects.** EQ: ??1 147 at 0x00443D70 (leafref y in 0x00444EB0's object), ??_G 30 at 0x00444EB0, DeleteData 23 at 0x00445370,
  ~vector<CEnginePrimitiveHandle> 50 at 0x00440C40. The rest NOADDR std internals and ??1CDrawBase (51), none leaf-referenced.
  HEAD 0x00443D70 already carried a pick-any ??_GCDrawQuestInfo EQ 30.
- **`??_7`:** none of the four objects defines a `??_7` / `??_R` (evidence/i1/vt7.txt empty); control vt_plant.obj lists its `??_7` and
  `??_R0..4` (evidence/i1/vt7_control.txt).
- **Grades HEAD v new** (work/g_i1n, g_i1s, g_i1sl; evidence/i1/grades/): STRICT=0 RELOCATION_MATCH PASS both rows both sides; strict
  **0x00443D70 HEADER_POLICY (HEAD: CEnginePrimitiveHandle / CDrawBase / CDrawQuestInfo) -> RELOCATION_MATCH PASS**, 0x00444EB0 PASS -> PASS
  (`struct T`); strict leaf (new) PASS both.
- **Callee** (evidence/i1/callee/): 0x00443D70 pairs_differ only by the clear respell at 0x00441140 (self there is the stand-in
  `?clear@CRetailList_CountedPointer@@QAEXXZ`, DIFF_AT_LANDED both sides); ~_List_base<long> 0x0042AB73, ~CWideString 0x0099B510, _free
  unchanged. 0x00444EB0: `?Dtor_00443d70@T` -> ??1CDrawQuestInfo at 0x00443D70 (SELF). Hard 0 both.
- **RHP20-1 gate (rows/i2/0043b570_ctl.cpp v rows/i2/0043b570_full.cpp, root_new2; see item 2):** ctl -> full **exactly the three QuestInfo
  copies flip: ??1 NEQ 51 -> EQ 147 (reach y), ??_G NEQ 71 -> EQ 30, DeleteData NEQ 63 -> EQ 23**; 6 NOADDR list internals appear; nothing
  else changes (evidence/i2/pk/diff_ctl_full.tsv: changed 9, EQ->non-EQ 0). No TU-wide define is involved (RHP24-1 not needed).
- **Census of the new names** (R508-2 / RHP14-5; work/cen1 = HEAD census objects on root_head of all 143 landed rows whose text names
  CDrawQuestInfo + the 13 CDrawNPCName namers + 0x0042AB73 / 0x00441140 / 0x00440C40 / 0x00445370 / 0x00445470; 159 objects, 0 compile
  failures). No inline body in rebuild/include names the class's members (grep: CPlayerGui.h forward-declares it; CGameScriptInterface.h /
  CPlayerGuiDef.h only in comments), and no other header includes NPlayerGui_CDrawQuestInfo.h, so the text namers are every TU in which the
  class can be complete. symscan (evidence/i1/symscan_cen1.tsv): **only 0x0043B570 (and HEAD 0x00443D70) emit the QuestInfo family names**:
  0x0043B570 HEAD ??_G EQ 30, DeleteData EQ 23, ??1 NEQ 5 v 147 (pick-any, reach n, not leaf-referenced): RHP22-3 DEBT (the unit does not
  newly land ??1; it is EQ 147 in the item 2 scratch).
- **Old-spelling census:** `?VecDel@T@@QAEPAXI@Z` scoped by type (R504-5): only 0x00444EB0's T has Dtor_00443d70; no table line names
  ?VecDel@T, ?Dtor_00443d70@T or ?DestroyDrawQuestInfo; only the two unit rows' texts name the last two.
- **Gained names** (evidence/i1/gained_names.tsv): 35 (20 distinct), all PDB or std (23 std, 9 FableWin, 3 both). No landed row's Leaf or
  self is a gained name except 0x00443D70's own ??1.
- **Definer link** (tools/link_hp25_i1.sh, expected stated in the script before the run; evidence/i1/link/): set = the 142 other text namers +
  0x0042AB73 (the ~_List_base<long> definer, RHP23-2), 0x00441140, 0x00440C40, 0x00445370, 0x00445470. **HEAD 8 duplicates (all HEAD debt:
  AddQuestInfoTimer, ClearGui, GetElementByIndex, GetTextWidthFromText, PeekGuiDef, PlaySoundW, UpdateMiniGame, UpdateQuestInfoTick), new 8,
  added 0.** Control (+ qi_plant.obj, one strong ??1CDrawQuestInfo): **exactly +1, that symbol (v 0x0043B570's pick-any copy)**, as stated.
  RHP23-2 conditions: 0x0042AB73 is in the set, and the new objects carry ~_List_base<long> as UND only (objcmp: UND, no DEF); no new non-CRT
  unresolved reference (the UND gained are ~_List_base<long>, ~CWideString, clear, _free, all with landed definers or CRT).
- **Table** (UNITS/hp25_questinfo_dtor/TABLE_CHANGES.tsv): replace line 23978 `?clear@?$_List_base@V?$CCountedPointer@UCQuestInfoElement@@@@...`
  -> the header-nesting spelling (0x00441140, witness 0x00443D70; compiler-derived std spelling at the same target, HP21-4); add
  `??1CDrawQuestInfo@NPlayerGui@@QAE@XZ 00443d70 00444eb0`. Both re-derive from the new objects (callee pairs). apply_table --dry
  `{'replace': 1, 'add': 1} misses 0`, multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
- **RHP23-1 (binder 0x00445370, NF519's row, read only):** its HEAD census object binds `?Cleanup_00443d70@T@@QAEXXZ` -> 0x00443D70
  (evidence/i1/callee/00445370_head.tsv) with no table line. The coordinator's re-witness adds it, and 0x00443D70 then shows split until
  0x00445370 lands (DEBT).
- **Hash-keyed lists:** datum_witnesses / einit_anchors / einit_thunks: 0 lines for either address (case-blind). **T3:** no line names
  0x00443D70 / 0x00444EB0 in any column (case-blind). **Descriptive:** no line. **Catalog:** 0x00444EB0 _global::ScalarDeletingDtor_00444eb0 ->
  ``NPlayerGui::CDrawQuestInfo::`scalar deleting destructor'`` (module NPlayerGui::CDrawQuestInfo); 0x00443D70 already reads
  NPlayerGui::CDrawQuestInfo::~CDrawQuestInfo.
- **Tracker dry run** (expected first: evidence/i1/trk/i1_expect.txt; catalog line first; REPO_STABLE): **exactly the stated moves, 0
  NEW_SPLIT, agree_pdb 31,976 -> 31,977**: 0x00444EB0 standin -> agree_pdb; 0x00443D70 agree_pdb (unchanged, gains the 0x00444EB0 witness);
  0x00441140 split_unknown 2 -> 2 (the respelled clear v its stand-in self).
- **Header gates:** no header changes (equiv_check / pin_asserts / token: vacuous). r449d: the header is unchanged, so no landed row flips;
  0x00443D70 stops defining CDrawQuestInfo locally (strict HEADER_POLICY -> PASS): DEBT_BY_CLASS line 392 narrows by one row.
- **Note:** the item 1 gate scratches compile on root_new2 (inc_new2), which carries three opt-ins not yet landed (HP21 Health, HP20 STC,
  HP25 MiniMap ctor). The unit rows themselves compile on root_new1 = HEAD.
- Unit dir: UNITS/hp25_questinfo_dtor (rows.txt, rows/, head/payload.json, orig/, RESULTS, UNITS with `kind`, SELF_SYMBOLS, TABLE_CHANGES,
  CATALOG). **Item 1: READY.**

## Item 2: the 0x0043B570 unit (RHP19-3; HOLDS line 68) -- gate PASS; unit UNITS/hp25_cplayergui_ctor + HEADERS/ (three headers)
- **Scratch** (rows/i2/0043b570_full.cpp; ctl = the same with QuestInfo's one-line model; root_new2): HP24's 0043b570_melee_nocr.cpp (the landed
  source + HP19..HP24's header swaps, Melee on its header, COUNTREF dropped) plus:
  - FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS (retail slot order);
  - MiniMap on engine/CDrawMiniMap.h's existing TYPED_PASS26 class (RHP24-2) + a new add-only opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_HP25_DECLS
    in that class: the ctor declaration `CDrawMiniMap(CPlayerGui&, std::vector<CDrawBase*>&)` (Ego_r 0x00696EE0 / FableWin 0x020DDAD7, both
    `??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@...@Z`; retail 0x0064E83F, NF519's row: declaration
    only). The `new` is written `NPlayerGui::CDrawMiniMap` (the header also defines the flat global struct CDrawMiniMap);
  - SpiritTargetingCursor on its header with HP20's waiting HP20_DECLS ctor opt-in (STC is the 11th drawer RHP19-3 counts; its one-line
    model read NEQ in HP24's scratch);
  - QuestInfo on its header (CTOR_PASS23) + the declaration-only `template<> std::_List_base<long, std::allocator<long> >::~_List_base();`
    (RHP23-2; ~CDrawQuestInfo calls 0x0042AB73);
  - Health keeps HP21's waiting HP21_DECLS ctor opt-in (as HP21..HP24's scratches).
  - FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF **dropped** (RHP24-1's "dropped or scoped"): HEAD v new the leaf is raw-equal without it.
- **Final row** rows/i2/0043b570.cpp = the scratch with the scratch comments cleaned and a Shape paragraph; objeq v scr_full: equal but for
  the anonymous-namespace hash of `GUI_FONT_NAME` (`?A0x...`), which VC7.1 derives from the source path (HEAD here 4533b417, scratch
  a5b69a11, final file 7ce8591e, the table's landing-time 866a837c): not a code change. pk_all of the final object = the scratch's (changed 0).
- **Gate:**
  - **Leaf raw-equal** HEAD v new, 3661 v 3661 raw and masked (evidence/i2/objcmp_0043b570.txt); graded symbol unchanged.
  - **0 leaf-referenced NEQ** (pk_all `--leaf=??0CPlayerGui@@...`, `# leaf` line names the self; col 8 = leafref, as research R449D_NEQ.tsv reads
    "leaf-referenced"). The new object's 6 NEQ copies are all leafref n, reach y (via the Reset copies): the four stat-bar DeleteData
    (CStatBar / CCrimeStatBar 8 v 52, CMultiStatBar / CAutoPickupBar 8 v 60; HEAD identical), and DeleteData<CDrawDamage> /
    <CDrawHighlightingTargetingCursor> (HEAD NEQ 23 v 76 -> new NEQ 63 v 76: the retail-branch CDrawBase now inlines the base teardown, but
    their one-line local models lack retail's members). DEBT lines; RULINGS_NEEDED RHP25-2.
  - **pk_all diff v HEAD's object over every copy** (evidence/i2/pk/diff_head_new.tsv; tools/pk3diff.py): HEAD 394 copies (75 EQ / 38 NEQ) ->
    new 461 (109 EQ / 6 NEQ); **0 EQ -> non-EQ**; 32 NEQ -> EQ (the 12 drawer `??1` pick-any copies 5 B -> real size; 20 one-line-model
    DeleteData 23 -> 63 and NPCName 33 -> 76); 2 NEQ -> NEQ (Damage, HTC); 2 new EQ; 109 NOADDR changes (std internals).
  - **Definer link** (tools/link_hp25_i2.sh, expected stated in the script first; evidence/i2/link/): 195 HEAD census objects (item 1's set, the
    13 CDrawNPCName namers, the drawer-family rows of work/addrs.tsv, 0x00442610, 0x004432B0, 0x004406D0 / 0x009D83E0 whose Leafs the new object
    gains) + the three unit objects each side. **HEAD 20 duplicates = new 20 (same set: 9 x ??1CEnginePrimitiveHandle (DEBT line 432),
    3 x @OnDie@4, ClearGui, PeekGuiDef, ...), added 0.** Control (+ qi_plant.obj): exactly +1, ??1CDrawQuestInfo, as stated.
  - **r449d strict HEAD v new:** both HEADER_POLICY; warning set 30 -> 18, a strict subset (12 SHARED_HEADER_AVAILABLE lines go: 2DText,
    AbilityButtons, GuildSeal, Health, Melee, MiniMap, Perceivers, QuestInfo, QAI, STC, Stamina, StatUpdates; 0 added). Not worse.
    Drawer-header r449d count (tools/r449d_hp24.py, inc_head v inc_new2, words CDrawMiniMap / CDrawHealth / CDrawSpiritTargetingCursor):
    73 text namers, 39 flagged both sides, **0 change** (evidence/i2/r449d_drawers.tsv).
  - **Vftable slots** (tools/vt_census.py on both objects; evidence/i2/vt_slots_{head,new}.tsv): the new object defines the same four `??_7`
    (CTBaseSingletonNoDefaultAlloc<CPlayerGui>, CDrawNPCName, CEnginePrimitiveHandle, CPlayerGui). `??_7CDrawNPCName@NPlayerGui@@6B@` (table line
    01231770, witness 0x0043B570): **HEAD slot 0 ClearPrimitives / slot 1 ClearPrimitivesIfNecessary, each BOUND_ELSEWHERE (self n) ->
    new slot 0 ClearPrimitivesIfNecessary 0x00644627, slot 1 ClearPrimitives 0x00442760, both BOUND, self y**; 2 slots = retail's 2.
    The two pairs are already recorded under other witnesses (0x00646567 / 0x00644D0E and 0x0064D2A9), so no hand line (R517 note).
    The other three tables are unchanged (one slot each, a ??_E). Scope check (HP11): both slots inherited, CDrawBase-scoped (no override).
    The control is HEAD's object (the same TU without VSLOTS): both slots turn DIFF. Census: of the 13 CDrawNPCName text namers + 39 cen2 rows,
    only 0x0043B570 defines `??_7CDrawNPCName` (vt7 over cen1 / cen2), so no other landed object carries a default-order copy.
- **Grades HEAD v new** (work/g_i2n, g_i2s, g_i2sl; evidence/i2/grades/): STRICT=0 RELOCATION_MATCH PASS both sides; strict HEADER_POLICY both
  (warnings above); strict leaf (new) RELOCATION_MATCH PASS. The landed test is unchanged; clang precheck TOOLCHAIN_ONLY (iostream), so cl /Zs
  passed on root_head and root_new2 first (ruling D1; work/pre_i2*.log).
- **Headers (HEADERS/ + HEADERS.diff):** engine/CDrawMiniMap.h (new opt-in HP25_DECLS, inside the TYPED_PASS26 class; no landed row defines it,
  RHP15-6), engine/NPlayerGui_CDrawHealth.h (HP21's waiting HP21_DECLS, unchanged from pending/2026-11-30_hp21_handback/HEADERS_WAITING) and
  engine/NPlayerGui_CDrawSpiritTargetingCursor.h (HP20's waiting HP20_DECLS, unchanged from pending/2026-11-30_hp20_handback/HEADERS). 0x0043B570
  is the first definer of all three (RHP20-2). pin_asserts HEAD v new: pinned 0 (Health / STC already carry their `_AT` pins; CDrawMiniMap.h's
  plain asserts sit above the insertion).
  - **equiv_check** over the three headers' includer closure (hclosure on HEAD: 24 rows; 14 / 6 / 5 per header): **real 0 differing of 24**;
    token tree (`typedef int FableHp25PlantedToken<N>;` after each guard): **24 of 24 sources flag** (+ 0x00439070's test); the 24 tests that do
    not flag do not include the headers (noflag_why NOT_INCLUDED, evidence/i2/noflag_why_*.txt). 0x0043B570 is not in the HEAD closure (its HEAD
    text includes none of the three).
- **Callee** (evidence/i2/callee/): 97 pairs HEAD, 97 new, identical but for the GUI_FONT_NAME hash; hard 0. Absolute (new): SELF 35, NO_SELF 24,
  DIFF_AT_LANDED 38 (all as HEAD).
- **Table:** all 80 lines witnessed by 0x0043B570 re-derive from the new object (the callee pairs; GUI_FONT_NAME's line keeps its landing-time
  hash, which the lander's own compile reproduces). TABLE_CHANGES.tsv header-only; apply_table --dry `{} misses 0`, multi-target 21 -> 21.
- **Hash-keyed lists:** datum_witnesses / einit_anchors / einit_thunks: 0 lines for 0x0043B570 (case-blind).
- **T3:** T3_PORT_QUEUE line 3556 (nf432 family) names 0x0043B570 (its per-address list pending/2026-11-25_nf432_handback/T3.txt: a `debt` line
  for the CDrawNPCName slot swap, which this unit answers, and a `debt_header` line for the one-line drawer models, which stays). A family line:
  **pulled and restored, not closed** (R505-1).
- **Catalog:** no change. **Descriptive:** no line.
- **Tracker dry run, items 1 + 2 together** (expected first: evidence/all/trk/all_expect.txt; REPO_STABLE): **exactly the stated moves, 0
  NEW_SPLIT, agree_pdb 31,976 -> 31,977** (item 1's three lines; 0x0043B570 no move).
- **Unit dir** UNITS/hp25_cplayergui_ctor (rows.txt, rows/, head/payload.json, orig/, RESULTS (self in both columns), UNITS, SELF_SYMBOLS,
  TABLE_CHANGES / CATALOG header-only). It needs HEADERS/ (the three headers) landed with it. Lock: 0x0043B570. **Item 2: READY** (rulings
  RHP25-1 / RHP25-2 / RHP25-3).

## Item 3: `??_7` slot-derive pilot, count only (no compiles, no locks, nothing lands) -- DONE
- **Tool:** tools/slot_derive.py (reader = vt_census.py's: pk_all.coff, DIR32 relocations, (offset - value) / 4; no bytes). Input: HP24's 1,400
  objects in agentHP24/work/vtc/obj (census batches 00-05 + sample s1; HEAD sources of ~04:50-04:57, not recompiled). A `??_7` counts only when its
  vftable resolves through its own reloc_bindings `??_7` line (the line witnessed by the row, else the symbol's single target): 1,983 vftables;
  109 defined tables do not (RTTI-only or no line) and are skipped. Per slot the retail function is rtti-vtables-full.tsv (vtable_va, slot);
  pairs keyed (symbol, target) as apply_table keys them.
- **Slots:** 14,109 read in 1,983 tables: 1,423 RECORDED (pair already in reloc_bindings), 274 NO_RETAIL_SLOT, **12,412 candidate slots = 4,136
  distinct (symbol, target) pairs** (evidence/i3/SLOT_CANDIDATES.tsv; witness = first emitting row; slot_table_add.tsv).
- **Classification against the target's landed self = the tracker rec dump's self_leaf (R507-4).** A first pass keyed on self_symbols.tsv alone
  called 1,776 pairs "not landed" (self_symbols lacks many landed rows, e.g. 0x00444EB0); it is kept as evidence/i3/v1_self_symbols/ (superseded).
  - SELF_SAME 747 (symbol = the target's self: unrecorded but consistent); NOT_LANDED 96.
  - **(a) A_PLACEHOLDER 1,602** (header debt, not name fixes): placeholder member names (`?v00@`, `?sNN@...Runtime`, `_<hex>` stand-ins) 1,044;
    `__purecall` in a slot retail fills (the local model declares it pure) 468; templated / unparsed symbol with another member 62; a class
    outside the vftable class's RTTI hierarchy (ghidra_out/rtti_bases.tsv) 28.
  - **(b) B_NAME_FIX 1,691** (SLOT_NAME_FIXES.tsv, top level): other_member 757 (mostly the slot's compiler / PDB name v a made-up self, e.g.
    `??_ECOpinionDeedMaskDef@@UAEPAXI@Z` v `?COpinionDeedMaskDef_scalar_deleting_destructor@@YI...`), base_scope 450 (a base class's member at the
    override's address: the local model lacks the override), dtor_alias 254 (`??_E` v `??_G` of one class: VC7.1's weak alias, GOTCHAS; the
    tracker already reads these as one name, so **not fixes: 1,437 without them**), other_scope 94, same_scope 91 (same class and member,
    signature differs), templated_same_member 26, namespace_scope 19. By PDB sets: symbol in a PDB set and the self not 752 (+37 alias), both
    439 (+179), self only 140, neither 106 (+38).
- **Sandbox tracker before / after** (tools/trk_sandbox25.py = trk_sandbox.py + spec key `table_add_file`, appending the 4,136 lines to the
  sandbox's copy of reloc_bindings; tools/trkpair3.sh; REPO_STABLE, same base as the null run i3 (no lines, `{}`); evidence/i3/trk/):
  - **agree_pdb 31,976 -> 30,746 (-1,230: 1,255 leave, 25 arrive)**; NEW_SPLIT 2,338, CHANGED 1,014; total targets 64,210 -> 64,266 (56 table
    targets the tracker did not list before); done 37,213 -> 35,933.
  - Moves by status (evidence/i3/trk/moves_by_status.txt): agree_pdb -> split_fixable 844, -> split_pdb_multi 411; agree_unverified -> split_fixable
    356 / split_unknown 188; rtti_identified -> split_fixable 280; standin -> split_* 93; agree_std -> split_* 50; agree_descriptive -> split_* 13;
    rtti_conflict -> split_pdb_multi 24; 737 agree_pdb stay (witness added).
  - By group (evidence/i3/attribution.txt): agree_pdb lost at targets with only (a) pairs 605, only (b) 427, mixed 223. SELF_SAME-only targets:
    569 CHANGED, 0 NEW_SPLIT; alias-only targets: 190 CHANGED, 1 NEW_SPLIT.
- **Reading:** a mechanical slot derive of SELF_SAME pairs (747) is free; (a) and (b) together surface ~2,300 splits the tracker cannot see
  today and move ~1,230 agree_pdb rows out, so the HANDOFF before / after figure is 31,976 -> 30,746 on these 1,400 objects (a third of the
  prefilter plus a sample; it does not scale to the whole tree). RULINGS_NEEDED RHP25-5.
- **Known-answer control (deriver):** pairs the table holds from hand lines read RECORDED and are absent from SLOT_CANDIDATES.tsv: 0x008C74F0
  slots 61 / 64 (its other unrecorded slots are listed), 0x0064DA8A (no candidate), `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5` (0x0064E83F's
  hand line; no candidate names it). HP24's 0x0043B570 object predates VSLOTS: its two swapped `??_7CDrawNPCName` pairs are in the candidates
  (B other_member) and are answered by item 2 (the new object binds both pairs the table already records).
- **Headline for (b):** 752 pairs give a PDB name where the target's self is not one (the solid respells, SLOT_NAME_FIXES.tsv `symbol_in_pdb y`
  / `self_in_pdb n`); 254 are the `??_E` / `??_G` alias (not fixes); 450 base_scope are missing overrides in the row's model (header debt in fact).

## Final rechecks
- **Definer-link sets re-joined against the tracker rec dump** (self_leaf, landed y) for the gained names of both items: hits 0x00443D70
  (item 1), 0x004406D0 and 0x009D83E0 (item 2), all already in the link sets.
- **No other file includes the unit rows' sources** (grep rebuild/src, rebuild/tests for the three basenames): no thin / Option S row, no
  foreign test. 0x00438570 (PeekGuiDef) is its own file.
- **Unresolved externals HEAD v new** (link logs; evidence/i2/link/link*_und_*.txt): link1 374 -> 373, link2 384 -> 383; the only differences are
  `?Dtor_00443d70@T@@QAEXXZ` gone, the clear respell (0x00441140's definer defines its stand-in self, unresolved on both sides) and the
  GUI_FONT_NAME path hash. ~_List_base<long> is resolved by 0x0042AB73 on both sides (RHP23-2): **0 new non-CRT unresolved names**.
- rebuild/include diff -rq equal to work/inc_head; orig/ of both units (6 files) equal HEAD; reloc_bindings line 23978 and T3_PORT_QUEUE line 3556
  re-grepped (unchanged); no long hex runs in the hand-back files. Repo scan: only .git and docs/HANDOFF.md (the coordinator's). No git, no rm.
- Locks 0x00443D70, 0x00444EB0, 0x0043B570 released (LOCKS.txt). NF518's and NF519's rows: not edited, not locked; 0x004439C0 / 0x0043E420 /
  0x00438230 / 0x00445370 / 0x00445470 / 0x00445350 appear only as read-only HEAD census objects.

## HEAD moved: NF518 landed at ~05:57 (catalog / reloc_bindings / self_symbols; sources 0x004439C0, 0x00444980, 0x004454E0, 0x00445520,
## 0x00440770, 0x00655B4E, 0x0043E420, 0x00438230)
- None is a unit row. rebuild/include still diff -rq equal to inc_head; orig/ of both units still equal HEAD; reloc_bindings line 23978 is still the
  clear line; apply_table --dry on hp25_questinfo_dtor still `{'replace': 1, 'add': 1} misses 0`, 21 -> 21; 0x0043B570 still witnesses the
  same 80 lines.
- **Items 1 + 2 tracker pair rerun on the post-NF518 base** (evidence/all/trk/all2.*; REPO_STABLE): **the same three moves, 0 NEW_SPLIT,
  agree_pdb 31,982 -> 31,983.**
- The definer links (items 1 and 2) used pre-NF518 HEAD census objects of 0x004439C0 / 0x004454E0 / 0x0043E420 / 0x00438230. NF518's DeleteData
  rows now use the explicit-instantiation form (pick-any, as HEAD 0x0043B570's copies already were), so no new duplicate is expected; HEAD's
  ClearGui duplicate may be gone. The coordinator's relink on the landed tree settles it.
- Item 3's tracker pair ran on the pre-NF518 base (31,976); its numbers are relative to that base.

## Coordinator message (HEAD 339f7b9c94, NF518 landed): addressed
- **HEAD sides:** rebuild/include unchanged and the three unit rows' sources / tests unchanged, so the HEAD objects of 0x00443D70 / 0x00444EB0 /
  0x0043B570 and every grade's HEAD side stand. The HEAD census objects of NF518's eight rows were recompiled on root_head (work/cen3, 0 failures).
- **Definer links rerun** (tools/relink_hp25.sh, expectations stated in it; evidence/i{1,2}/link_postNF518/), the NF518 objects replacing the
  pre-NF518 ones and 0x00440770 / 0x00655B4E added to link 2 (the new 0x0043B570 object references `_List_base<CEnginePrimitive2DText>::clear`):
  - item 1: HEAD 8 = new 8, added 0; control +1 ??1CDrawQuestInfo exactly.
  - item 2: HEAD 19 = new 19, added 0 (the NF518 @OnDie@4 duplicates are gone: 3 -> 1); control +1 ??1CDrawQuestInfo exactly.
  - `?ClearGui@CPlayerGui@@QAEXXZ` still reads as a duplicate here (0x0043E420 v 0x00438230) because the census links the Option S thin row's own
    object beside its owner's; it is the same on both sides.
- **Tracker (items 1 + 2)** on the new base: see "HEAD moved" above (all2: 31,982 -> 31,983, the same three moves, 0 NEW_SPLIT).
- **Item 3 re-derived on the current reloc_bindings** (the earlier pass is kept in evidence/i3/v2_preNF518/) with the post-NF518 rec dump:
  - slots: 1,445 RECORDED (+22: the new `??_ECEnginePrimitiveHandle@@UAEPAXI@Z -> 0x0041C500` line now reads recorded, a second known answer),
    274 NO_RETAIL_SLOT, 12,390 candidate slots = **4,135 distinct pairs**: SELF_SAME 747, NOT_LANDED 96, **(a) A_PLACEHOLDER 1,602**
    (placeholder 1,044, __purecall 468, templated / unparsed 62, outside the RTTI hierarchy 28), **(b) B_NAME_FIX 1,690** (other_member 757,
    base_scope 450, dtor_alias 253, other_scope 94, same_scope 91, templated_same_member 26, namespace_scope 19); SLOT_NAME_FIXES.tsv replaced.
  - **sandbox tracker before / after** (base = all2_head, BASE_SAME_AS all2, REPO_STABLE; evidence/i3/trk/): **agree_pdb 31,982 -> 30,752
    (-1,230: 1,255 leave, 25 arrive)**; NEW_SPLIT 2,338, CHANGED 1,014; moves by status in evidence/i3/trk/moves_by_status.txt (agree_pdb ->
    split_fixable 844 / split_pdb_multi 411, agree_unverified -> split_* 544, rtti_identified -> split_fixable 280, ...); by group
    (evidence/i3/attribution.txt): agree_pdb lost at (a)-only targets 605, (b)-only 427, mixed 198.
- **NF519's rows** (0x00443AA0, 0x00444B40, 0x00445350, 0x00445400, 0x0064E83F, 0x006541D1): not edited, not locked. 0x00443AA0 / 0x00445350 appear
  only as read-only HEAD census objects in the item 2 link; 0x0064E83F is only declared (the HP25_DECLS ctor opt-in).
