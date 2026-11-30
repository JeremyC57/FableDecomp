# NF520 notes (2026-11-30)

Setup: NF519's tools/, tracker/, hp18tools/ copied from pending/2026-11-30_nf519_handback (read only); every /w22/agentNF519 path ->
agentNF520, lock owner NF519 -> NF520 (finalize481.py, lockpre491.sh, gates481.sh). Base tracker (tools/base512.sh, ns512.py = mkns502 copy
of today's naming_status.py): agree_pdb 31,985 (= NF519's post-landing figure; the tree carries NF519's landing).
Locks: 0x00445370, 0x00445470 (NF520). The ctor 0x0064F659 was not locked and not compiled (stop below).

## Item 1c: the ctor 0x0064F659 onto engine/NPlayerGui_CDrawQuestInfo.h -- STOPPED: needs a header change (no lock, no compile)
- **Self / PDB name:** rec dump self `??0CDrawQuestInfo@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z` (split_fixable, 2 spellings; 0x0043B570 binds the
  PDB spelling). PDB name `??0CDrawQuestInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z`
  is in Ego_r (egor_pdb_names.tsv) and FableWin (fablewin_pdb_names.tsv), character for character; the header's
  `FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23` declaration `CDrawQuestInfo(CPlayerGui&,std::vector<CDrawBase*>&)` mangles to it.
- **The vftable would be wrong with the header as it stands.** rtti-vtables-full.tsv: `??_7CDrawQuestInfo@NPlayerGui@@6B@` = 0x0125A688, 2 slots:
  slot 0 = 0x00644D0E (its own override; rec dump agree_pdb `?ClearPrimitivesIfNecessary@CDrawQuestInfo@NPlayerGui@@UAEXXZ`, Ego_r + FableWin),
  slot 1 = 0x00442760 (CDrawBase::ClearPrimitives, inherited). engine/NPlayerGui_CDrawBase.h `_VSLOTS` (lines 74-81) declares
  `virtual void ClearPrimitivesIfNecessary(); virtual void ClearPrimitives();` in that order, but engine/NPlayerGui_CDrawQuestInfo.h's
  CDrawQuestInfo declares no override in any branch (grep: no `ClearPrimitivesIfNecessary` in the header). A ctor defined on the header
  makes the TU emit `??_7CDrawQuestInfo@NPlayerGui@@6B@` with `?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ` at slot 0, whose
  landed target is 0x00644627, not retail's 0x00644D0E: the slot gate fails and a wrong (symbol, target) binding appears. Same shape as
  NF519's item 2 (MiniMap).
- **What the header lane must add (RULINGS_NEEDED R520-1):** a new add-only opt-in (RHP15-6: `FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23` is
  defined by landed rows 0x0043B570 and 0x00650E98 and its test, so it cannot take the slot) inside CDrawQuestInfo, e.g.
  `FABLE_RETAIL_CDRAWQUESTINFO_VIRTUALS` (RHP8-4: the class's whole named slot list in retail order up to the last named slot):
  `virtual void ClearPrimitivesIfNecessary();` (slot 0 only; slot 1 stays CDrawBase's). The row then takes K1's form (CDrawBase `_CTOR` +
  `_VSLOTS` + `_HANDLES`, `_CTOR_PASS23`, the new opt-in) with an RHP10-7 / RHP25-4 slot proof.
- **What the port will meet besides the slot (recorded for the header lane / the porter):**
  - `GuiMode` is `unsigned char GuiMode[4]` in the header; the HEAD row zeroes it as a `long` (`GuiMode(0)`); retail stores one dword 0. The
    port needs a spelling that emits the same dword store (an Ego_r EPlayerGuiMode enum member would be the PDB type).
  - The members are private in the header (the ctor is a member, so access is fine).
  - Elements: the header has the STLport `std::list<CCountedPointer<CQuestInfoElement> >`; HEAD models it as the stand-in
    `NPlayerGui::CRetailElementList` whose ctor `??0CRetailElementList@NPlayerGui@@QAE@ABUSAllocator@@@Z` binds 0x00655B33 (OPEN.tsv:
    split_unknown, self `?std_list_allocate_sentinel_0x10@@YIPAPAXPAPAXPAX1@Z`). The port changes that binding to the std list-base ctor
    spelling (HP21-4 / K1's `_List_base` ctor form, FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE) and needs 0x00655B33's own respell or a table line.
  - HEAD's object emits its own stand-in `??_7CDrawQuestInfo@NPlayerGui@@6B@` (local `virtual void v00()` in both the local CDrawBase and
    CDrawQuestInfo): not read here (no compile); a follow-up for whoever ports it (FOLLOWUPS F520-1).
- T3 / HOLDS / claims: no T3_PORT_QUEUE line names 0x0064F659 in columns 2 or 3; no HOLDS line; our own claim line only.

## Item 1 (batch A1): 0x00445370 DeleteData<CDrawQuestInfo> and 0x00445470 Reset<CDrawQuestInfo> -- DONE, ready to land (2 rows, 2 units; agree_pdb +3)
- Locks NF520 on both rows; clang precheck PASS (HEAD and new sources, HEAD tests; work/pre_A1.log, pre_A1_tests.log). Tests unchanged (a bare
  print for 0x00445370; a self-contained flat copy for 0x00445470).
- **Forms:** 0x00445370 = the landed 0x00443D70 text (HP25 preamble: FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE and the RHP23-2 `~_List_base<long>`
  declaration) with only the comments and the Leaf line different, as NF519 did for 0x00445350 on 0x00443CF0. 0x00445470 = the landed
  0x00445400 NF428 Reset form (DELETEDATA_DECL_ONLY) with the class swapped. Both names in Ego_r + FableWin (grep of both name sets): no
  descriptive line.
- **objeq (batches/A1/evidence/objeq_pair.txt, tools/objeq520.py):** new 0x00445370 object v the fresh HEAD 0x00443D70 object (rs_A1 census):
  symbols, relocations and every non-debug section EQUAL; control (new v HEAD 0x00445370) DIFF. (0x00443D70 v 0x00444EB0 also EQUAL.)
- vland HEAD = new RELOCATION_MATCH 2/2. Strict (r449d, HEAD side fresh): PASS both sides both rows (WARN RELOC_NAME on 0x00445470 = the catalog
  label of 0x00445370, relabelled by CATALOG.tsv; the HEAD STANDIN_LEAF warn on 0x00445470 goes). name_gate NO_WORSE 2/2. newname491: 0
  conflicts, 0 includers. Leaf RAW_EQUAL 2/2 (leafraw515); .drectve EQUAL 2/2.
- Layout: 0x00445470 CCountedPointer_00445370 -> CCountedPointer<NPlayerGui::CDrawQuestInfo> sizeof 8 = 8, no vfptr, 0 named fields moved
  (lay515); 0x00445370 had no class at HEAD (`struct T`, no fields).
- objgate NOT_EQ by the form (R514-1): 0x00445370 gains the pick-any DeleteData<QI>, ??1 / ??_G CDrawQuestInfo (own rows 0x00443D70 /
  0x00444EB0 landed), ??1CDrawBase and STLport list / vector internals, exactly the HEAD 0x00443D70 object's set; 0x00445470 gains
  ??0CCPPointerInfo / ReleaseData<QI> (NF428 form, as 0x00445400).
- **pk_all `--leaf`** (each `# leaf` = the row's Leaf; PKADDRS work/addrs_a1.tsv; batches/A1/evidence/pk_new, pk_head): **0 NEQ** on both new
  objects; EQ ??1CDrawQuestInfo at 0x00443D70 (leaf-referenced), ??_GCDrawQuestInfo at 0x00444EB0, ~vector<CEnginePrimitiveHandle> at
  0x00440C40; the rest NOADDR std internals. HEAD objects 0 NEQ.
- No object (HEAD or new) emits a `??_7` / `??_R` (llvm-nm: 0 on all four), so no vftable slot reading is owed (none was done with objdump).
  rgate507: callee differential + absolute PASS 2/2; definers PASS on 0x00445470, FAIL on 0x00445370 exactly by the gained pick-any EQ
  ??_GCDrawQuestInfo (own row landed: R514-1); planted control flags on both.
- Table re-derivation (evidence/TABLE_DERIVED.tsv) = TABLE_CHANGES.tsv: replace ?Destroy_00445370 -> DeleteData<QI> (target 0x00445370, witness
  0x00445470) and delete the HP25 R495-2 line `?Cleanup_00443d70@T@@QAEXXZ 00443d70 00445370` (GONE). apply_table --dry on a sandbox copy of
  today's table (rerun after HP26's landing changed it): replace 1 + delete 1, misses 0, multi-target 21 = 21. NF514 rule: no object emits the
  old stand-in spellings (grep of rebuild/src, tests, include: only the two unit rows).
- **Definer link** (stated first: batches/A1/evidence/deflink_expect_stated.txt; 12 objects: the unit, 0x00443D70 / 0x00444EB0 / 0x0043B570 and
  the seven other landed @OnDie@4 definers): HEAD 7 duplicates (all @OnDie@4) -> new 6 (0x00445370 leaves), no unit name duplicated; RESOLVED_TO_GONE
  ?Reset@CCountedPointer_00445370; GONE_UNRESOLVED ?Cleanup_00443d70@T / ?Destroy_00445370; no new unresolved name. Plant
  (work/plantA1/plant_a1.obj, strongdefs505 = 2): 6 -> 8, +2 exactly as stated (evidence/link_A1_def.txt, link_A1_plant.txt).
- T3 / HOLDS / claims: no T3_PORT_QUEUE line names 0x00445370, 0x00445470 or 0x00443D70 in columns 2 or 3; no research HOLDS line; no
  other open claim. Hash-keyed lists: no datum_witnesses / einit_anchors / einit_thunks / descriptive_names line names either row.
- Catalog (CATALOG_FIELDS.tsv / CATALOG.tsv): 0x00445370 Module _global -> CCountedPointer<NPlayerGui::CDrawQuestInfo>, name
  _global::DeleteObject_00445370 -> CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData. SELF_SYMBOLS.tsv 2 replacement lines.
- **Tracker** (expectations first: tracker/EXPECT_A1.txt; A = working tree, B = A1 overlay, CATALOG.tsv first; tracker/compare/trkcmp_A1.txt):
  exactly 0x00443D70 split_fixable -> agree_pdb, 0x00445370 split_unknown -> agree_pdb, 0x00445470 split_fixable -> agree_pdb; 0 new splits;
  agree_pdb 31,988 -> 31,991 (the tree moved +3 under me between the base run and this compare: HP26's MiniMap landing).
- **RHP5-9 census (post-HP26):** emitters of the unit names: 0x00443D70, 0x00444EB0 (objects = the new 0x00445370 object, objeq) and 0x0043B570
  (recompiled fresh after HP26's CDrawMiniMap.h change, work/tc_b570). pk_all `--leaf` on 0x0043B570 (evidence/census_pk): every
  CDrawQuestInfo-name copy EQ (DeleteData<QI> at 0x00445370, Reset<QI> at 0x00445470 leaf-referenced, ??1 / ??_G CDrawQuestInfo); its 6 NEQ
  copies are other drawers' (not leaf-referenced, not unit names). So both selves land pick-any (RHP1-3).

## Item 2 (batch B1): first PDB-name vftable-slot respells (RHP25-5 same_scope) -- 6 rows DONE, ready to land; 63 queued (SLOT_QUEUE.tsv)
- **Triage first** (tools/slotq520.py -> work/slotq_triage.tsv -> SLOT_QUEUE.tsv; all 69 same_scope / symbol_in_pdb y / self_in_pdb n pairs).
  Per pair: the fresh self from the rec dump (R507-4), the PDB sets, every distinct slot symbol HP25's SLOT_CANDIDATES.tsv gives at the target
  (coordinator rule 1), rtti-vtables-full.tsv slot indices and classes (RHP7-10), T3 columns 2/3, HOLDS, locks, open claims, HP26 / HP27 rows,
  a mangled-diff bucket, and the engine header for the class (coordinator rule 2). Result: B1_gated 6, port_onto_header 17 (the header already
  declares the PDB spelling; the row models the class locally), header_lane 5 (a header exists and lacks the member: declaration written in the
  queue line), held 4 (HOLDS / T3), not_respell 37 (signatures beyond R489-3, stand-in class types, conventions).
  - Folding (rule 1): no target is the identical-COMDAT case. Where SLOT_CANDIDATES lists more than one symbol at a target, the others are
    placeholder / `??_E` / base-scope spellings that other emitters bind at that slot, and rtti-vtables-full.tsv puts the target in one class
    hierarchy at one slot index (e.g. the 43 NUISystem vftables holding the CComponent slots all descend from CComponent); written in each line.
    0x00431E30 (GetSizeofClass) sits in one vftable only (CFrontEndDef slot 20); it is header_lane, not respelled.
- **B1 = the six targets with no engine header for the class** (so no header declaration is owed and the existing local model is the place):
  0x0045E2E9 COpinionDeedMaskDef::Transfer, 0x00464B8A CSimVoicesDef::Transfer, 0x00477288 CEngineLocalDetailGeneratorDef::Copy,
  0x0047989B CEngineLocalDetailGeneratorDef::Transfer, 0x004E6248 CIdleSchedulerDef::Transfer, 0x0071A4E0
  NTCScriptedControl::CActionTalkToThing::GetActionName. Each its own unit (UNITS.tsv, kind `-`); no binder of any old self (rec dump spellings:
  self only; census REFS NONE for every old spelling); no table line names any target.
- **Slot pairs confirmed with HP26's witness501 slot reader** (tools/witness501_hp26.py `slots_obj`, RV_A = my folder, W501_OWNER=NF520,
  W501_COMPILE_ONLY=1) on fresh HEAD objects of the five vftable emitters (compile-only census work/tc_cenAB: 0x00456D25, 0x00455E72,
  0x00455C8A, 0x004E3F21, 0x00717D40): each emitted slot symbol is the PDB name, and retail (vtable_va, slot) in rtti-vtables-full.tsv is the
  target: 6/6 REPRODUCED (evidence/SLOT_CONFIRM.tsv); none is in the table -> 6 HAND_TABLE_CHANGES adds (apply_table --dry on today's table:
  add 6, misses 0, multi-target 21 = 21). No llvm-objdump slot reading was used (item 1 emits no `??_7`).
- PDB names: all six in Ego_r + FableWin (character for character). RHP7-10: one slot index, one class each.
- **Edits (local model only):** `virtual` added; the HEAD pad shrunk by 4 so the body's +0x3c stays (CSimVoicesDef / CEngineLocalDetailGeneratorDef
  Transfer / CIdleSchedulerDef: `char pad[0x38]` after the vfptr; R1); the empty COpinionDeedMaskDef takes the vfptr (R488-1); CDefClassBase (the
  local base of 0x00477288) takes the vfptr with `virtual void Copy(CDefClassBase const*)` declared only, base_storage 0x3c -> 0x38, base at +0,
  `sub` at +0x3c; CActionTalkToThing's unreferenced `int dummy` at +0 gives way to the vfptr (R488-2), `const` added. Pointer -> reference
  (R489-3): the bodies only forward ctx (no null test, no reassign, no index). Callees keep their HEAD spellings. Tests unchanged (self-contained
  flat copies, RHP11-3). RULINGS_NEEDED R520-2 asks to confirm the three shapes.
- Lock NF520 on all six, then clang precheck PASS (HEAD and new sources, HEAD tests).
- **Gates:** vland HEAD = new RELOCATION_MATCH 6/6; objgate (gate505) **ALL_EQ 6/6** under the self renames; leaf RAW_EQUAL 6/6; .drectve EQUAL
  6/6; no `??_7` / `??_R` / `??_G` / `??_E` in any HEAD or new object (llvm-nm). Strict (r449d, HEAD side fresh): 5 rows HEADER_POLICY both sides
  (the row-local CPersistContext / CDefClassBase models: HEAD debt, not worse, RHP6-1), 0x0071A4E0 PASS both. name_gate NO_WORSE 6/6.
  newname491 0 conflicts. Layout (clang record layout, evidence/layout/RL_<a>_{H,N}.txt): sizeof equal on all six except the empty
  COpinionDeedMaskDef (1 -> 4, R488-1); the only moved fields are the stand-in pad / base_storage arrays (0 -> 4, shrunk by 4) and the dropped
  `dummy`; every offset the bodies use is unchanged (bytes equal by objgate). pk_all `--leaf` on all six new objects: 0 NEQ, 0 copies.
  rgate507: callee differential + absolute PASS 6/6; definers PASS / control flags 6/6. Table re-derivation: no line changes (REPRODUCED /
  sidecar); three stand-in callee pairs (?Xfer_00464b9a / ?Xfer_004798ab / ?Xfer_004e6258 @CPersistContext) read `add`, but HEAD's objects
  carry the same pairs (added 0): not added (R520-3, FOLLOWUPS F520-2), so TABLE_CHANGES.tsv is header only.
- **Census:** ref_scan505 compiled the 17 text namers of the six classes (rs_B1): every old spelling NONE; each new spelling REFS exactly its
  vftable emitter. No header under rebuild/include names the classes (no engine/<Class>.h; CSimVoicesDef.h is in engine/_quarantine).
- **Definer link** (stated first: batches/B1/evidence/deflink_expect_stated.txt; the six rows + the five emitters): HEAD 0 duplicates with the six
  PDB slot names UNRESOLVED -> new 0 duplicates, all six resolved, the six old selves RESOLVED_TO_GONE, no new unresolved; plant (a copy of the
  new 0x00464B8A object, strongdefs505 = 1): 0 -> 1, +1 as stated (evidence/link_B1_def.txt, link_B1_plant.txt).
- T3 (re-grepped after nf378 / nf303 closed): no line names a B1 target in columns 2 or 3; no HOLDS line; no other open claim; hash-keyed lists:
  none names a B1 row. No catalog change (labels and Modules already the real class / member). SELF_SYMBOLS.tsv: 6 lines (3 replacements, 3 new).
- **Tracker** (expectations first: tracker/EXPECT_B1.txt; same tree A v overlay B): exactly the six move (0x0045E2E9 / 0x00464B8A / 0x00477288 /
  0x0047989B / 0x004E6248 rtti_identified -> agree_pdb, 0x0071A4E0 agree_unverified -> agree_pdb); 0 new splits; agree_pdb 31,988 -> 31,994.
  **ALL (A1 + B1, CATALOG.tsv first; tracker/compare/trkcmp_ALL.txt): the nine expected moves only, 0 new splits, agree_pdb 31,988 -> 31,997.**
- lint499: OK A1 (accept 2, table 2), OK B1 (accept 6, table 6). origcheck506: 0 stale (A1, B1).

## Hand-back status
- A1 (2 rows, 2 units): ready. B1 (6 rows, 6 units): ready. The ctor 0x0064F659: stopped on a header change (R520-1). 63 slot targets queued
  with their status in SLOT_QUEUE.tsv.
- Locks: released at hand-back (LOCKS.txt). New tools: tools/objeq520.py (object equality without bytes), tools/slotq520.py (the slot triage),
  tools/witness501_hp26.py (HP26's reader, unchanged; run with RV_A=<my folder>).
- Departure (recorded): the A1 plant control was compiled in the foreground (one cc.py compile under `timeout 900`, a few seconds).

## Final rechecks (after the advisor review; HEAD 41b73bb142, HP26's MiniMap landing)
- **A1 emitters derived, not asserted:** llvm-nm over the 137 rs_A1 census objects: DeleteData<QI> is defined by 0x00443D70, 0x00444EB0 and
  0x0043B570; Reset<QI> by 0x0043B570 only. grep of rebuild/src/compiled for PDrawQuestInfo / CCountedPointer<...CDrawQuestInfo>: 18 rows, all in
  rs_A1 except 0x00439070, compiled fresh (tc_c439): it defines neither name (only `??C` CCountedPointer<QI>).
- **HP26's headers:** clang -MM of the A1 HEAD / new sources and of 0x00443D70 / 0x00444EB0 reaches none of CDrawMiniMap.h / CMiniMapDisplay.h /
  CFadeInFadeOutBase.h (evidence/hp26_header_check.txt), so the A1 chain objects stand. 0x0043B570 (which includes CDrawMiniMap.h) was recompiled
  fresh (tc_b570) for the pk census and the definer link.
- **A1 definer link rerun** (link_A1r_*; 13 objects incl. the fresh 0x0043B570 and 0x00439070): HEAD 8 duplicates (7 @OnDie@4 + one
  ?PeekGuiDef@CPlayerGui between 0x00439070 and 0x0043B570, HEAD debt on both sides) -> new 7 (0x00445370 leaves @OnDie@4); same GONE /
  RESOLVED_TO_GONE lines; no new unresolved; plant 7 -> 9 (+2 as stated).
- **B1 strict WARN sets** (evidence/strict_warns.txt): HEAD = new for all five HEADER_POLICY rows; the only line is SHARED_HEADER_AVAILABLE
  CPersistContext (four rows) or CDefClassBase (0x00477288); none names the row's own class.
- PDrawQuestInfo: struct_layouts_egor.tsv `CPlayerGui 864 464 CCountedPointer<NPlayerGui::CDrawQuestInfo> PDrawQuestInfo` (the rows' comment).
- SLOT_QUEUE.tsv tightened: header_lane lines carry header, class and line (CHoverable.h is a generated flat global `struct CHoverable` with no
  virtuals, so the three CHoverable targets need a retail NUISystem::CHoverable branch, not one declaration); port_onto_header lines name the
  declaration read; the regex `c_signature` bucket is relabelled `unclassified` (29) to be read by eye (0x004AB0C0 is int -> bool plus the letter).
- B1 is 6 rows, not the briefed 30: the first 30 targets in file order were triaged, and only these six had no header decision owed; it lands
  only on R520-2.
- reloc_bindings.tsv changed (HP26) after the B1 payload: apply_table --dry rerun on today's table for A1 (replace 1 + delete 1, misses 0) and B1
  (add 6, misses 0). origcheck506 0 stale. No oracle.tsv under batches/, tools/, tracker/, evidence/. All eight locks released (LOCKS.txt).
