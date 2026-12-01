# Unit wh4b_thingmgr = F-WB1-THINGMGR (WH4B-THINGMGR, workflow wfh4; HEAD = current repo copy; tracker base = own sandbox base = lwb1/post_trk)

**This unit lands two of the item's three rows: 0x004C7AC0 and 0x0051DF80. The binder 0x004C97B0 is NOT in the unit.** Its one-line
respell probes clean, but its object keeps HEAD's leaf-referenced NEQ stand-in copy at 0x004CC290, and RHP18-4 / R502-2 hold a pure callee
respell of such a row (RN-W2B-1 and RN566-3 refuse "HEAD has it too"). It is handed back held with its draft and evidence
(`../../held/004c97b0/`), a ruling question (RN-WH4B-TM-1) and a PRIORITY follow-up (F-WH4B-TM-1). Consequence: 0x0051DF80 goes
split_unknown -> split_fixable and stays at 2 spellings (PDB self + the pointer spelling the held binder still binds), instead of closing
to agree_pdb. That is a same-count narrowing (R513-2 / R516-2), not a new split.

## Header (HEADERS/, HEADERS_wh4b_thingmgr.diff against the CURRENT repo header; add-only: 6 lines added, 0 removed)
- engine/CThingManager.h, before the `#ifdef FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS` block: a new opt-in
  `FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST` with `public:` and the declaration `void AddToRenderList(CThing& thing); // 0x0051DF80`
  plus two comment lines. Declaration only, no layout change. The hunk is the wfb1 P4 overlay text (F-B4-1) re-applied onto the current
  repo copy; `patch` of the repo header with the diff gives the HEADERS/ file (evidence/cmp_at_handback.txt).
- The macro is new: grep of rebuild/, tools/ and docs/ outside pending/ finds no `CTHINGMANAGER_ADDTORENDERLIST`.
- Name: `?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z` is in two PDB sets, Ego_r (0x00527EA0) and FableWin (0x01D40160); not in the
  Ego_d carved set (evidence/pdb_sets.tsv). No descriptive line (DESCRIPTIVE.tsv is header only).
- pin_asserts (evidence/pin_asserts.txt): pinned 0; the header's one assert is already `FABLE_STATIC_ASSERT_AT(216, ...)`.
- No new header: the RHP37-3 new-header census does not apply.

## Rows
- **0x004C7AC0** `CThing::AddToRenderList`, self `?AddToRenderList@CThing@@QAEXXZ` unchanged (Ego_r + FableWin). The HEAD row had a
  row-local `CRenderManager` stand-in, a vtable-only `CThing`, and the baked read `(*(CRenderManager**)0x13b8a1c)->Add(this)`. The new row
  (the wfb1 P4 draft `drafts_held/004c7ac0_ov.cpp`, character for character) includes engine/CThing.h and engine/CThingManager.h under the
  new opt-in and reads `if (DrawIsDrawable()) PCurrentThingManager->AddToRenderList(*this);`. HEAD had no `// Leaf:` line; the new one
  names the self.
- **0x0051DF80** `CThingManager::AddToRenderList`, self `...QAEXPAVCThing@@@Z` -> `...QAEXAAVCThing@@@Z` (pointer -> reference parameter,
  R489-3). Edits against orig/: the first comment line, the Leaf line, a 3-line wfh4 note, the member declaration and the body
  (`thing->` -> `thing.`, `thing` -> `&thing`). Its row-local `ThingLList` / `CThingManager` models stay character for character except
  that one declaration (a respell inside a row-local model, R522-7). Checkable reason the header cannot serve: engine/CThingManager.h
  types the member as a private `unsigned long RenderList[2]`; typing it is an #ifdef / #else wrap of an existing line, not add-only
  (follow-up F-WH4B-TM-2, DEBT).
- Tests: unchanged on both rows (standalone models), so tests/ is empty; both pass on both sides. R-WFB1-TEST debt (DEBT.tsv).
- UNITS.tsv: both rows share unit 0051df80 (the binder's unit is its owner).

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed from a sandbox root; overlay on the new side only; the runs graded the three-row
  payload, the 0x004C97B0 lines were moved to held/): non-strict HEAD 004c7ac0 RELOCATION_MATCH PASS, 0051df80 MATCH PASS; new the same.
  Strict: 004c7ac0 HEADER_POLICY -> RELOCATION_MATCH PASS (improved); 0051df80 HEADER_POLICY -> HEADER_POLICY (not worse, the same two
  SHARED_HEADER_AVAILABLE warnings).
- **leaf compare** (objcmp/, maskcmp/; for 004c7ac0 the masked compare is the gate: objcmp/004c7ac0.txt reads RAW_DIFF and pairs the
  relocations by order, so its RENAME line is not the real pairing):
  - 0051df80: leaf RAW_EQUAL 81/81, no relocations on either side.
  - 004c7ac0 is the baked-address row, so the compare is relocation-masked: MASKED_EQUAL, 0 unmasked differing bytes of 26. **New
    relocation: DIR32 at +0x0E to `?PCurrentThingManager@CThing@@0PAVCThingManager@@A`, where HEAD's bytes hold the immediate 0x013B8A1C**
    (new addend 0; the table already binds that symbol to 0x013B8A1C, line 19958; the spelling is in one PDB set, the Ego_d carved set). The REL32 at +0x14 keeps its offset and type and is
    renamed `?Add@CRenderManager@@QAEXPAVCThing@@@Z` -> `?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z` (target 0x0051DF80). The
    slot-27 displacement (+0x6C) lies outside both relocation fields, so it is byte-equal.
- **symbols** (syms/): 004c7ac0 defined set equal, undefined: lost Add@CRenderManager, gained the PDB callee and PCurrentThingManager.
  0051df80: the one defined symbol renamed, nothing else. No `??_7` / `??_G` / `??_E` on any side (VTDEF_EQUAL 0 / 0): no slot lines.
- **.drectve**: DRECTVE_EQUAL on both rows (SUMMARY.txt).
- **purity** (purity.tsv; crawl/purity.py classify + baked_data_addresses, overlay set): new 004c7ac0 genuine (HEAD: baked_address
  0x013B8A1C), new 0051df80 genuine (HEAD genuine). No `__asm` / `naked` / `_emit` / `volatile` in the rows or the header hunk.
- **pk_all** (pk/; `--leaf=<self> --tsv --merge-anon --fold-eg`, HEAD and new): `# leaf` names the self, source_a=yes, on all four
  objects; no copy line at all on either row, HEAD or new (0 NEQ, 0 gained copies). So no `--addrs` run is needed (no gained reach-y
  copy exists).
- **layout** (layout/spec.tsv, laymove.tsv; committed laymove.py r3, `--new-inc` = overlay): 0051df80 6 / 6 SAME_OFFSET numeric
  (CThingManager sizeof 140, RenderList 132; ThingLList PHead 0 / PTail 4; CThing RenderListPrev 124 / RenderListNext 128; the row's
  model is unchanged apart from the one declaration). 004c7ac0, two sizeof lines:
  `CThing sizeof 4 -> 152 DIFF`: HEAD's CThing is a vtable-only view (27 placeholder slots + slot 27), the header class is the full
  record with `FABLE_STATIC_ASSERT_AT(703, sizeof(CThing)==0x98)` (NF531-2: a truncated view moved to the header class). The row touches
  no data member of `this`; its one use of the class is virtual slot 27 at +0x6C, proven by the masked-equal leaf.
  `CRenderManager sizeof 1 -> CThingManager sizeof 232 DIFF`: HEAD's CRenderManager is an empty stand-in for the manager, used only as a
  pointer type for the call; the header class has its record (`FABLE_STATIC_ASSERT_AT(216, sizeof(CThingManager)==0xe8)`, the 0xE8
  allocation at 0x0049EBF1 named in the header). The row touches no member of it. Both DIFF lines are sizeof lines of stand-in views
  with numeric offsets; no member line differs.
- **definer link** (link/; EXPECT_link.txt written before the run): HEAD set {HEAD 004c7ac0, 0051df80, 004c97b0} v new set
  {new 004c7ac0, new 0051df80, HEAD 004c97b0}: duplicates 0 -> 0, added 0. Unresolved by mangled name 6 -> 6: lost
  `?Add@CRenderManager@@QAEXPAVCThing@@@Z`, gained `?AddToRenderList@CThingManager@@QAEXPAVCThing@@@Z` (the held binder's call), exactly
  as stated. Control (new set + a planted second copy of new 0051df80): +1 duplicate, the self, as stated.
- **callee pairs** (callee/; nf.py xr = reloc_identity, data references included): differential 004c7ac0 one rename + one new data pair,
  0051df80 none. Absolute (absolute.txt): 0x0051DF80's pair is its new self in this unit; 0x013B8A1C's pair is tabled (PDB spelling).
- **name_gate** (name_gate/): 004c7ac0 FAIL (3) -> PASS; 0051df80 FAIL (3) -> FAIL (2) (the self FAIL is fixed; the two
  SHARED_HEADER_AVAILABLE lines are HEAD's).
- **table** (table_rederive.txt, TABLE_CHANGES.tsv, apply_table_dry.txt):
  - line 13367 `?Add@CRenderManager@@QAEXPAVCThing@@@Z 0051df80 004c7ac0` no longer reproduces: one `replace` line to
    `?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z`, witness 004c7ac0.
  - the new pair `?PCurrentThingManager@CThing@@0PAVCThingManager@@A 013b8a1c` is already tabled under witness 004c7da0 (NF517
    duplicate): no line.
  - line 7587 `?AddToRenderList@CThingManager@@QAEXPAVCThing@@@Z 0051df80 004c97b0` is KEPT untouched: HEAD 0x004C97B0 still emits
    it (NF514 / R522-6). Target 0051df80: 2 table spellings before, 2 after.
  - 0051df80 witnesses no table line (its leaf has no relocation). HAND_TABLE_CHANGES is header only.
  - apply_table --dry: `{'replace': 1} misses 0`, multi-target 21 -> 21; HAND `{} misses 0`, 21 -> 21.
- **self_symbols**: SELF_SYMBOLS.tsv carries both rows. self_symbols.tsv has a line for 004c7ac0 (leaf_given `AddToRenderList`, now the
  full symbol) and none for 0051df80 (its self came from the Leaf line; the new line is the reference spelling, MATCH).
- **old-spelling census** (census_old_spelling.txt, callers_0051df80.txt): retail has two call sites of 0x0051DF80, in 004c7ac0 and
  004c97b0. `?Add@CRenderManager@@QAEXPAVCThing@@@Z` was emitted only by HEAD 004c7ac0: no landed object emits it after the unit. The
  pointer spelling stays emitted by the held binder only (table line kept).
- **new-spelling census** (census_new_spelling.txt): no header inline body can bind `CThingManager::AddToRenderList` (the only header
  mention is the new declaration; CThing.h line 646 declares CThing's own member), no table line has the reference spelling before the
  unit, and no other landed source calls 0x0051DF80. After the unit it is defined by 0x0051DF80 and referenced by 0x004C7AC0 only.
- **R489-3** (pointer -> reference retype; "a body that null-tests, reassigns or indexes the parameter is a hold", NF534 brief): the
  0x0051DF80 body reads `thing`'s two link members and stores / compares its address; it never null-tests, reassigns or indexes it.
- **includers** (includers/, equiv/): the closure of engine/CThingManager.h is 99 rows (no other header includes it). equiv real:
  0 / 99 differ. Token tree (an `int` planted at the top of the header): 99 / 99 flag (88 through the source, 17 test lines; 11 rows
  reach it only through the test). Stratified objeq HEAD v overlay, 7 rows (includers/objeq_sample.txt, optins.tsv for the strata):
  0051ea30 (FILLRENDERLISTS, the block right after the hunk), 004b39b0 (ACCESSORS, the block right before), 004c7f40 (LOADSINGLE +
  PEEKWORLD + THINGTYPEFLAGS), 004c9920 (ALLPAUSE + PEEKPLAYERMANAGER), 0051f010 (NPCNAMES + NPCSHORTNAME), 004a3740 (ALLPAUSE),
  004a1840 (test-only reach): 7 / 7 SYMS_EQUAL SECTIONS_EQUAL, vland verdict equal on both sides. No landed row defines the new macro.
- **hash-keyed lists** (hashlists.txt): 0 lines for 004c7ac0 / 0051df80 in datum_witnesses, einit_anchors, einit_thunks (case-blind):
  no HASHLIST_CHANGES.
- **T3** (T3_PULL.tsv, t3/t3_scan.txt: every column, case-blind, with and without 0x, for 004c7ac0, 0051df80, 013b8a1c and the held
  004c97b0): one line, nf415 line 3158 (0x004C7AC0 in column 2, 0x13b8a1c in column 4): **close** (R504-3) - it asks for exactly this
  port. The source hand-back cited it as line 3165; it is line 3158 now.
- **tracker** (tracker/; EXPECT.txt written first; own sandbox base v unit, trk_sandbox25): own base v the coordinator base
  lwb1/post_trk/trk/after.json: 0 differing addresses (base_v_coord.txt). Base v unit: 1 changed address, **0051df80 split_unknown ->
  split_fixable, n_spellings 2 -> 2** (`...QAEXAAVCThing@@@Z (004c7ac0,self) || ...QAEXPAVCThing@@@Z (004c97b0)`), NEW_SPLIT 0 by
  n_spellings (trkdiff). trkcmp.py prints a NEW_SPLIT flag because it measures the spellings string length (118 -> 129 characters): a tool
  artefact, noted in the file. 004c7ac0 agree_pdb and 013b8a1c split_fixable (3) unchanged. Totals: split_unknown -1, split_fixable +1;
  agree_pdb stays 32,809. EXPECTED_MOVES.tsv has that one line. Repo inputs stable across the run (repo_stable.txt).
- **land_check** (land_check_screen.txt): stage 1 (screen) run as a function: OK. Stages 2 / 3 of `pre` call git, which this lane may
  not run; stage 2 would stop on my (now released) locks, the open wfh4 claim and T3 line 3158.
- **Leaf lines** (leaf_defined.txt): each row's Leaf is a symbol its new object defines.

## HOLDS / claims (evidence/holds_claims.txt)
- No HOLDS*.tsv exists under rebuild/candidates/manual outside pending/ and batches/, and land_scripted.py reads none: nothing to
  retire. (The wfb1 P4 notes say the old `008e5fb0 004c7ac0` line closed when HP23 landed.) T3 nf415 line 3158 closes with this unit.
- COORDINATION_CLAIMS.tsv names 0x004c7ac0 only in the `wfb1 pool 4` claim, whose newest line (929) is `done`. 0x0051DF80 is in no
  claim line. The open wfh4 header-round claim (line 930) names items, not addresses; it has to be set done before `pre`.
- HEADER_QUEUE line `F-WB1-THINGMGR`: the header part and two rows are done; the 0x004C97B0 part moves to F-WH4B-TM-1
  (../../HEADER_QUEUE_ADD.tsv).

## Not in the unit: 0x004C97B0 (held)
- Draft `../../held/004c97b0/004c97b0_draft.cpp` (three edited lines + the full Leaf): non-strict RELOCATION_MATCH PASS, strict
  HEADER_POLICY both sides, leaf RAW_EQUAL 137/137, .drectve equal, object equal to HEAD under a map of one undefined symbol.
- pk (held/004c97b0/evidence/pk_pk_n_004c97b0.txt): `NEQ NEQ 004cc290 a,b strong 55 118 y y ??0CInterfaceVector@@QAE@ABU0@@Z`,
  identical in HEAD's object. R502-2 / RHP18-4 hold.
- If RN-WH4B-TM-1 is answered yes, or once the copy reads EQ: land the draft with table line 7587 respelled to the reference spelling
  (witness 004c97b0); 0x0051DF80 then closes to agree_pdb.

## Locks / landing
- Locks 004c7ac0, 0051df80, 004c97b0 (WH4BTHINGMGR) were taken with the marker absent and are released at hand-back (LOCKS.txt; each
  owner file reads `released`, evidence/holds_claims.txt).
- The unit's HOLDS.tsv and RULINGS_NEEDED.tsv are header only: the held row and its ruling question are in the folder's top-level
  HOLDS.tsv / RULINGS_NEEDED.tsv, and the unit does not wait on them.
- orig/ (sources + tests) are cmp-equal to the repo at hand-back; the header diff applies to the current repo header
  (evidence/cmp_at_handback.txt).
- Lands: rows/004c7ac0.cpp, rows/0051df80.cpp, HEADERS_wh4b_thingmgr.diff, TABLE_CHANGES.tsv (1 replace), SELF_SYMBOLS.tsv (2 lines),
  T3 close nf415 3158. No relabel (relabel.tsv absent: catalog names unchanged), no descriptive names, no test edits.
