# NF528 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528 (M below). Lock owner NF528.
Tools: NF526's tools/, hptools/, tracker/, hp18tools/ copied (agentNF526 -> agentNF528, W501_OWNER / lock owner / token NF526 -> NF528).
New: tools/sel528.py (item 3 selector -> work/I3_SELECT.tsv), tools/gen528.py (gen526 + `copy` harness + GEN_DECLARED=opt-in parsing),
tools/job_b1.sh, tools/job_b1g.sh.

## HEAD
Brief: 3bcc8fb6b4 or later. Coordinator "HEAD moved" -> c977677ff3 (NF526's 8 rows landed). B1 orig/ taken after that message (cmp equal).
Base tracker work/trk/base1 at that tree (REPO_STABLE): agree_pdb 32,062.

## Item 1: 0x004784E4 -> batch B1 (1 row, unit 004784e4): GATED, ready
- Folded-address check (NF520): rtti-vtables-full.tsv has 0x004784E4 in one vtable only (0x01236434 slot 18, CAppearanceModifierScalingDef);
  CVillagerInteractionsDef::Transfer is a different address (0x00456F27). Plain respell.
- Source: engine/CAppearanceModifierScalingDef.h (FABLE_RETAIL_DEF_CLASS_BASE row-side) + engine/CPersistContext.h, pragma after the includes
  (F519-3); members Attractiveness / Scariness / Goodstrength at +0x3C/+0x40/+0x44 = the stand-in's fieldA/B/C. No header edit.
- Strict vland (root_head both sides): HEAD HEADER_POLICY (WARN SHARED_HEADER_AVAILABLE CPersistContext) -> new RELOCATION_MATCH PASS, 0 WARN.
  The HEAD test is self-contained (defines its own copy of the old function) and still PASSes with the new row: test unchanged, no tests/ dir.
- objcmp: leaf raw-equal and masked-equal (46 B); only DEF change = the stand-in gone, the PDB name gained (strong). pk_all --leaf: leaf only,
  source_a=yes, no other symbol in the object (nothing gained). .drectve equal (alternatename + LIBC + OLDNAMES both sides).
- clang layout (R484-1, evidence/layout): sizeof 72 both; the three transferred fields at 60/64/68 both sides; HEAD's pad covers the vfptr.
- name_gate: HEAD FAIL (3: self agree_unverified, SHARED_HEADER_AVAILABLE, LOCAL_CLASS) -> new PASS (self agree_pdb). Callee: the same pair
  both sides (??$Transfer@M@CPersistContext@@QAEXAAM@Z -> 0x00431061 x3, existing DEBT split_unknown; grade_src JSON h1 v g1 identical).
- Definer link (EXPECT_link.txt): X = HEAD objects of 0x00478512, 0x0047A08C, 0x00478533, 0x004784B3, 0x0047852E, 0x004784E0. unit 0 -> 0;
  control (+ byte copy of the new object) exactly +1, the strong ?Transfer@CAppearanceModifierScalingDef... As stated. (A first run before the
  EXPECT file was written read the same; unit2/control2 are the stated run.)
- Slots: witness501s slots_obj + derive (v base1 rec) on the fresh HEAD object of 0x00478512: slot 18 = ?Transfer@CAppearanceModifierScalingDef
  -> 0x004784E4, missing from the table -> HAND_TABLE_CHANGES 1 add (witness 00478512). 0x004784B3's object has __purecall at slot 18
  (its row-local abstract model; existing, not added). apply_table --dry at c977677ff3: TABLE_CHANGES {} , HAND {'add': 1}, misses 0, multi 21 = 21.
- Table lines the row witnesses: none (no reloc_bindings line has witness 004784e4); its callee pair is recorded under witness 00433FE0 (NF517).
- Census: old spelling only in its own source + its self-contained test; 0 lines in reloc_bindings / self_symbols / descriptive_names. New
  spelling (R508-2, sources): the row, plus declarations in 0x0047A08C / 0x00478533 row-local models; defined by no other object (link 0).
- Tracker (EXPECT_trk.txt first): base1 v u1, both REPO_STABLE: exactly 0x004784E4 rtti_identified -> agree_pdb (spellings 1 -> 1);
  0 NEW_SPLIT; agree_pdb 32,062 -> 32,063.
- T3: nf324 0x004784E4 (`this: the body uses def typed CVillagerInteractionsDef*`) is answered by this unit: T3_PULL.tsv (--release-t3 nf324).
- Hash-keyed lists: no line names 0x004784E4.

## Item 2: the NF526-1 probe (15 no_vftable_emission rows)
- Probe row 0x004D8B82 (CTCTavernTankard), harness `delete new T(*p)` in the anonymous namespace (tools/gen528.py `copy`, work/i2gen):
  VC7.1 C2558 (no copy constructor: CTCBase : CBaseClassNonCopyable, whose copy ctor is private and undefined). Probe FAILED.
- Compile check of all 15 with the same harness (work/i2_compile.tsv): 13 fail (C2558 non-copyable base, C2514 no constructors, C2259
  abstract on the screen config) -> FOLLOWUPS.tsv `nf526_1_wait_p7` (wait for the constructor row's port, PLAN2 P7).
- 2 compile with the ??_G leaf grading OK (pk `# leaf` source_a=yes): 0x005455F0 NUISystem::CSpellContainerList (about 130 gained pick-any
  STL / CCountedPointer definitions, all leaf n reach n, 0 NEQ) and 0x00A0A920 CSystemFont (gained implicit copy ctors of CSystemFont /
  CInitBaseClass / CBaseClass, ??_GCInitBaseClass NOADDR, ??_GCBaseClass NEQ to 0x0099A470 leaf n reach n: debt under R524-1). Both are
  inside ruling NF526-1 as worded; they go into the first item 3 batch with the full gates (advisor), not a batch of their own.

## HEAD moves
- c977677ff3 (NF526 A1/A3 landed): B1 graded after it. 3be1abd775 (NF527's 19 rows; tracker closes funclet thin rows, RP-1): B1 orig/
  re-checked equal; new base tracker work/trk/base2 (REPO_STABLE, agree_pdb 32,081); B1 rerun base2 v u2 on that tree (EXPECT_trk2.txt):
  exactly 0x004784E4 rtti_identified -> agree_pdb, 0 NEW_SPLIT, 32,081 -> 32,082. B1 apply_table --dry rerun at 3be1abd775: HAND {'add': 1},
  misses 0, multi 21 = 21. B2 is graded entirely on the 3be1abd775 tree.
- HP31 (header agent): B2's headers are not in HP31's brief (CThingPhysicalSwitchDef.h, CANavQuadTreeNode.h, CPersistContext_Transferable*,
  CTBaseSingletonNoDefaultAlloc.h); none of my rows needs a header edit.
- NF527 rule (pk `# leaf` is not a byte check): the screens below used pk as a pre-filter only; every batched row passes on the vland grade.
  It mattered: 0x0090119C read pk source_a=yes and vland DIFFER(38v28) -> held.

## Item 3: HP30's 161 opt-in pairs (MACRO_YIELD.tsv is the measurement)
- Selector tools/sel528.py -> work/I3_SELECT.tsv: 161 pairs; excluded 6 (3 T3: 0x00A9CE20 nf422, 0x0062DA90 / 0x0045845A route4-identity;
  3 already the PDB self: 0x00431E30, 0x0045853A, 0x0046C294). No NF527 / HEADER_QUEUE / claim / lock overlap. 146 of the rows have no
  `// Leaf:` line: their old self is the tracker rec self_leaf (R507-4).
- Rows (tools/gen528.py GEN_DECLARED=opt-in, work/i3gen): NF526's A1 form; the screen's macro set defined row-side (R522-1); harness
  `delete new T` when the header class has no user ctor, else `p->T::~T()`.
- VC7.1 compile screen of all 155 (tools/screen528.sh -> work/scr3/SCREEN.tsv; one probe per macro family is a subset of it): 19 compile with
  the ??_G leaf DEFINED (15 pk source_a=yes), 30 compile without emission (the `p->T::~T()` harness: out-of-line user ctor, vfptr store elided,
  NF526's finding), 101 fail to compile (C2259 abstract 76: the class's overrides sit under other opt-ins; plus C2065 / C2118 static-size /
  C2143 ... on the screen config: HP30's screen was clang), 3 timeouts.
- Abstract-fix rescreen (tools/absfix528.py: add the class's OWN-header opt-ins that guard `virtual` declarations; no header edit) on the 22
  C2259 rows that have such an opt-in (work/i3abs, work/scr3abs, CCT=600): 2 pass (0x0045896B +FABLE_RETAIL_CLIGHTNINGDEF_RTTI_DECLS,
  0x00478855 +FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS), 18 still fail, 2 time out (> 600 s). The rescreen's follow-up rerun of the 3
  first-screen timeouts was stopped at the 30-minute background limit and not restarted: those rows are unprobed (FOLLOWUPS i3_timeout).
- CTC classes (CTCBASE family, 18 + most mixed sets): no VC7.1 harness exists today: CTCBase : CBaseClassNonCopyable (private copy ctor) and
  CTCBase(CThing&) only, so neither `delete new T`, `new T(*p)` nor `p->T::~T()` makes VC7.1 emit ??_7 / ??_G. They wait for P7 (FOLLOWUPS).
- pk pre-filter holds: 0x004317B0 (leaf-referenced NEQ ??1CUIMiscThingsDef), 0x00903249 (gained reach-y NEQ vector<CIntelligentPointer> dtor).
  leaf_differs 4 (0x00529C30, 0x00529CA0, 0x005299A0, 0x00A009A0: the header class body gives another ??_G length).

## Batch B2 (15 rows, each its own unit; 14 item 3 + 0x00A0A920 item 2): GATED, ready
- Run 1 (work/B2_run1, `delete new T` for 15 + copy for 2 item-2 rows): vland 16 of 17 RELOCATION_MATCH PASS, 0x0090119C DIFFER -> held;
  0x005455F0 leaf-referenced NEQ ??1CSpellContainerList (pk --addrs) -> held (HOLDS.tsv). Definer link: 13 rows each added a duplicate: the
  harness's pick-any ??0<T>@@QAE@XZ is the class's landed ctor row (the emitter), defined STRONG there (and ??0CBaseIntelligentPointer strong
  at 0x00A01B10): the 0x004E0D62 pattern. (Run 1's link set also listed some emitters twice; job_link.sh now takes each object once.)
- Run 2: those 13 rows moved to the implicit copy-constructor harness (`delete new T(*p)`, NF526-1's form; RULINGS_NEEDED NF528-2), the gained
  copy ctors are named by no landed row. Strict vland (root_head both): 15/15 RELOCATION_MATCH PASS (tests unchanged, the HEAD tests pass);
  HEAD HEADER_POLICY on 9 -> RELOCATION_MATCH; WARN 2->1 or 1->1, the remaining WARN is STANDIN_LEAF from the catalog label, cleared by
  CATALOG.tsv (15 relabels to `scalar deleting destructor', A1's form; applied in the tracker spec).
- objcmp: leaf raw-equal HEAD v new 15/15. pk_all --leaf --addrs (addrs from the base2 rec): 0 leaf- or reach-referenced NEQ, 0 reach-y NOADDR;
  the NEQ copies are leaf n reach n (CBaseIntelligentPointer / CIntelligentPointer<T> ctors and ??_G, ??_GCBaseClass 0x0099A470 ...): R524-1.
  .drectve equal 15/15. Gained-symbol census evidence/gained.txt (gained528: the binding leg reads rec `names`).
- Definer link (EXPECT_link.txt stated first): X = 17 emitters + every landed row whose self is a gained symbol, each once (60 objects).
  unit 1 -> 1 (the existing ?EmitIntelligentPointerDeletingDestructor@@YAXXZ 0x0050F3A0 v 0x0048A4F0 HEAD debt), added 0; control +1,
  exactly the planted harness. As stated.
- Callees / table (evidence/table_rederive.txt, grade_src h_B2 v g_B2): every leaf pair present; one witnessed line no longer reproduces:
  0x00458C4A's stand-in callee ?CMeleeCombatAbilityDef_Destruct@@YIXPAX@Z -> 0x00458C66 becomes ??1CMeleeCombatAbilityDef@@UAE@XZ (Ego_r.pdb,
  pk EQ 0x00458C66): TABLE_CHANGES replace (old spelling emitted by no other source).
- Slots (witness501s slots_obj + derive v base2 rec): HAND 15 adds (??_E<T> slot 0 of each emitter's HEAD ??_7, now the row's self);
  TABLE 16 adds (the new objects' class-specific slots whose target self is that spelling); 71 other-spelling / no-self pairs NOT added
  (evidence/slots/NOT_ADDED.tsv; RULINGS_NEEDED NF528-3). apply_table --dry at 3be1abd775: TABLE {'add': 16, 'replace': 1}, HAND {'add': 15},
  misses 0, multi 21 = 21.
- Census: no old self spelling is emitted by another source or named by a table line (evidence/census.txt; HEAD tests name them, the tests
  are self-contained and pass). No T3 / HEADER_QUEUE / hash-keyed list line names a B2 row. Folded-address check: each row's address is in
  one class's vtable only (rtti-vtables-full).
- Tracker (EXPECT_trk.txt first): base2 v ub2, both REPO_STABLE: the 15 rows rtti_identified -> agree_pdb; the 16 slot targets CHANGED for
  the added witness only; 0x00458C66 split_unknown -> split_fixable (2 -> 2 spellings, stand-in -> PDB: narrowing, R513-2). 0 NEW_SPLIT;
  agree_pdb 32,081 -> 32,096 (+15). As stated.
- clang layout (R484-1): not run as a separate tool (as NF526): the HEAD models are `void*` + offset stand-ins or row-local stubs; the header
  classes assert their retail sizes; leaf raw-equal is the byte proof of every member offset the ??_G touches.
- Stop rule: B2 is not a full batch (17 rows probed into it, 15 ported); the opt-in pool is exhausted (all 155 free pairs probed), so no
  further item 3 batch exists to stop.
- name_gate (evidence/name_gate/SUMMARY.txt): HEAD FAIL (1-4: stand-in self, local models) -> new NAME_GATE PASS on all 15 rows.

## Corrections and final checks (after the advisor's review)
- **What B2's rows rest on:** only 0x00478855 (plain `delete new`) is unconditional. 0x00A0A920 rests on NF528-1. The 13 copy-harness rows
  (0x00456851, 0x004E3BF2, 0x008FEC45, 0x008FF0BE, 0x008FF4C6, 0x0090109E, 0x00901AAD, 0x009002C9, 0x008FFBC8, 0x008FF027, 0x008FFC9C,
  0x00458C4A, 0x0045896B) rest on NF528-2, which extends NF526-1's form to classes whose default ctor is a landed strong row.
- **Copy constructors gained, corrected:** the class / base / AIStateGroup copy ctors are NOADDR and named by no landed row. But the
  CIntelligentPointer<T> copy ctors ARE landed rows' selves (e.g. 0x006EF410, 0x004A9730, 0x0065D795, 0x0065D7D6, 0x00654D58; gained.txt `:self_leaf`).
  Their HEAD objects are in the link set (X, 60 objects) and add no duplicate, so those rows define them pick-any. pk reads them NEQ /
  NEQ_AMBIG, leaf n reach n: R524-1 allows them.
- **Link DUP lines (run 2, evidence/link/unit.txt):** set 0 and set 1 each hold exactly one DUP line,
  `?EmitIntelligentPointerDeletingDestructor@@YAXXZ 0050f3a0.obj 0048a4f0.obj` (HEAD debt between two landed rows). link_dups' `added`
  summary is not a line diff (run 1 printed 0 with 21 more DUP lines): FOLLOWUPS tool_warning.
- **Behaviour:** work/B2/g/new/done.txt reads RELOCATION_MATCH PASS for all 15 rows.
- **Proposed-table slot check with a planted control** (evidence/slots/PROPOSED_TABLE_CHECK.txt, derive with `--table` = the ub2 / u2
  sandbox table):
  - B2: all 31 added pairs read same_witness. With the first two HAND symbols swapped, exactly those 2 read missing.
  - B1: the Transfer pair reads same_witness. In the plant (its symbol replaced) it reads missing.
- **0x006F5120** (screen rc 0, leaf not DEFINED, pk `# leaf` on another symbol): nm shows no ??_GCCombatManager, so it is not a candidate and
  stays no_vftable_emission.
- **Item 3 dispositions:** for 17 non-CTC rows filed no_vftable_emission / no_default_ctor, the copy-constructor harness was NOT tried.
  They read `i3_copy_untried` (FOLLOWUPS, DISPOSITION), not "waits for P7". For the CTC rows P7 is settled (non-copyable base).
- **0x00458C66** is now split_fixable with a PDB spelling bound (??1CMeleeCombatAbilityDef): FOLLOWUPS respell_candidate.
- **HEAD at hand-back:** 5d800479ff (ref file read; no git; no "HEAD moved" message received for it). Every B1 and B2 orig/ file (src + test)
  is equal to the repo (cmp). The tracker inputs had changed since 3be1abd775, so I reran on that tree (base3 / ub1_3 / ub2_3, all
  REPO_STABLE): B1 exactly 0x004784E4 -> agree_pdb (32,092 -> 32,093); B2 the same 32 CHANGED lines as on base2 (15 rows -> agree_pdb,
  32,092 -> 32,107), 0 NEW_SPLIT. apply_table --dry re-run at 5d800479ff: B1 HAND add 1; B2 TABLE add 16 + replace 1, HAND add 15;
  misses 0; multi 21 = 21.
- **Claim:** the open COORDINATION_CLAIMS line `NF528 PLAN2 P1: 0x004784E4 ...` names B1's address. The lander must close it, or it holds B1.
