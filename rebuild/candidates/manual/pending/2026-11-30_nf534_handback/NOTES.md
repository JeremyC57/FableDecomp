# NF534 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF534 (A). Lock owner NF534.
Tools: NF532's tools/, hptools/, tracker/, hp18tools/ copied (agentNF532 -> agentNF534, W501_OWNER NF534; fin531 reason stamp NF534).
New: tools/screen534.py (item 1 screen: P6, klass < "CF", member donor), tools/job_cen0.sh / job_cen0b.sh (object census).

## HEAD
- base1 (12:54) was taken while the working tree held the later-reverted NF532 run-1 landing (0x00764F70 / 0x007650D0 respelled, agree_pdb
  32,159): discarded (work/trk/base1_stale). base2 (work/trk/base2, symlinked as trk/base1 for the tools) on 25fd5af672's tree: REPO_STABLE,
  agree_pdb 32,156 = the coordinator's figure. Every graded run (I0, P1) and every orig/ copy is from after the revert.
- The ref later read 5c7808cba6 (13:00): no rebuild/src, tests, include or oracle file is newer than base2; orig/ of all 8 rows cmp-equal to
  the tree (sources and tests) at hand-back.

## Item 0 -> batch I0 (6 rows, two units): GATED, ready
Census first (work/cen0: the 18 landed sources naming CCameraPointModeBase; work/cen0b: 13 more naming CSnapToPoint / CFixedDolly):
- **Three NEQ emitters of ??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z, not two:** 0x0056E3E0 and 0x0069DF50 (30 B, the `new` harness
  constructing the derived class, whose inline base ctor stores the base vftable) and **0x0056E2D0 itself (28 B)**: the destructor's TU emits
  the vftable 0x0124DDDC and so its ??_G; under the row's `#pragma optimize("s",on)` the ??_G calls the destructor instead of inlining it.
- ??_7CCameraPointModeBase is also emitted by 0x0056E330 and 0x0069DF80 with slot 0 `?v00@...` (emitter-model debt, F534-1).
- The lead holds: 0x0056E2D0's source at the lane's /O2 (pragma dropped) keeps its leaf raw-equal (28/28, vland RELOCATION_MATCH PASS both)
  and emits the inlined 49-byte ??_G, pk EQ at 0x0056E2F0. Retail compiled 0x0056E2F0 in the destructor's TU (F529-2 pattern).

Unit 0056e2f0 (0x0056E2F0, 0x0056E2D0, 0x0056E3E0, 0x0069DF50):
- 0x0056E2F0: NF532's respell carried (protected dtor in the row-local model, UAE -> MAE ??_G).
- 0x0056E2D0: pragma dropped (separable: RULINGS_NEEDED NF534-1; fallback = 3-row unit + R525-1 debt on the 28-byte copy).
- 0x0056E3E0 / 0x0069DF50: `void* MakeOne() { return new X; }` -> anonymous-namespace `p->X::~X()` (qualified, non-virtual): only the class's
  own vftable and ??_G are emitted; no base vftable / ??_G, no ??0 copies, no strong MakeOne (HEAD duplicated it across 3 rows).
Unit 00764f70 (coordinator NF532-4): NF532's 0x00764F70 unchanged; 0x007650D0 declares no CTrack constructor and its helper only destroys
(`track->NShape::CTrack::~CTrack()`), so no ??0CTrack@NShape@@QAE@AAV...vector copy is defined; vftable slots 0-5 as retail 0x0126A288
(llvm-nm U list: GetType / OnSerialise (base) / EditorDraw... / IsPosInShape / UpdateSubdivisions (base)).

Gates (batches/I0/evidence):
- vland strict root_head HEAD v new: 0x0056E2F0 HEADER_POLICY both (CIntelligentPointer shared header, HEAD's; not worse), non-strict
  RELOCATION_MATCH PASS both; the five others RELOCATION_MATCH PASS both.
- Leaf: raw-equal 28 / 36 / 36 / 36 (objcmp); 0x0056E2F0 and 0x00764F70 exact HEAD v new compare (foldcmp532: objcmp's head pick is the
  known prefix mismatch): EQUAL 49/49 and 43/43 with equal relocations. .drectve equal 6/6.
- pk --leaf --addrs (work/addrs.tsv = base2 rec + the two CPMB lines): new 0x0056E2D0 ??_G MAE EQ at 0x0056E2F0 (HEAD NEQ 28); 0x0056E3E0 /
  0x0069DF50 / 0x007650D0 gain only ??1CSnapToPoint / ??1CFixedDolly / ??1CTrack (pick-any, NOADDR, leaf n reach n, in no table) and TU-local
  helpers; 0x00764F70 gains ??_GCShape EQ at 0x00764FC0 and ~vector<C3DVector> EQ at 0x004DCFBB. Coordinator check (gained copies named in
  reloc_bindings): only those two (EQ) and ??_7CTrack@NShape@@6B@ (data, landed definer 0x00761F40).
- Definer link (EXPECT stated first, evidence/link): unit HEAD 2 duplicates (MakeOne 0x0056E3E0 v 0x0069DF50 / 0x007650D0) -> new 0, added 0;
  control exactly +1 (planted strong ??1CCameraPointModeBase@NCameraModes@@MAE@XZ). X = 0x0056E330, 0x0069DF80, 0x00761F40 + XTRA 0x00765080,
  0x00765370, 0x00761BD0, 0x00765050, 0x007624E0.
- Slots (witness501s slots_obj cn_I0 / cw_I0, derive v base2): adds ??_E MAE (witness 0x0056E2D0: NF532's HAND line with witness 0x0056E3E0 is
  superseded, that object no longer emits the base vftable; the coordinator's post_I1 SLOT_TABLE_CHANGES_1 line 1 likewise) and the three CTrack
  slots; the cw ?v00 other-spelling pairs are emitter-model errors (F534-1 / F534-2), not added.
- Table: TABLE add 4, replace 1 (??1CBase_00764f70 -> ??1CShape@NShape@@UAE@XZ), delete 1 (??_7CTrack@@6B@); HAND none. apply_table --dry: misses
  0, multi 21 = 21. Every line the rows witness re-derived (evidence/rederive.txt).
- Census (evidence/census.txt): the dropped spellings are emitted by no other landed object.
- name_gate: 0x0056E2F0 FAIL(4) / 0x0056E2D0 / 0x0056E3E0 / 0x0069DF50 FAIL(2) like for like (LOCAL_CLASS, HEAD's); 0x00764F70 FAIL(3) -> PASS;
  0x007650D0 FAIL(5) -> FAIL(1) (LOCAL_CLASS CTrack).
- Layout (layout523): SAME x4; 0x00764F70 DIFF names / types only (sizeof 32 both); 0x007650D0 NO_DUMP on HEAD (no NShape in HEAD source).
- Tracker (EXPECT first): base2 v u_I0: 0x0056E2F0 / 0x007650D0 CHANGED -> agree_pdb, 0x00764F70 / 0x0126A288 SPLIT_CLOSED -> agree_pdb, slot
  targets 0x007650C0 / 0x00761620 / 0x00761740 stay agree_pdb (+1 witness); 0 NEW_SPLIT; 32,156 -> 32,160. As stated.
- T3_PULL: HEADER_QUEUE 50 close; HEADER_QUEUE 55 (F532-9 inline ~CShape) stays; HOLDS 114 / 136 / 141 answered; no T3_PORT_QUEUE line.

## Item 1 -> batch P1 (2 rows): GATED, ready; stopped on budget (stop rule not reached)
- Screen (tools/screen534.py on base2 -> work/screen2.tsv): 214 P6 rows below CF with t3 empty -> 80 pass with a member donor (a landed row of
  the class that includes engine/<header>.h); 63 families, largest 4 rows: no batchable family.
- Measured slice: 4 hand ports of non-ctor member retypes (clean, same_name y, hdr_declares y) on the donors' macro sets (work/p1, work/p1v):
  0x004FAB10 (one-expression body: 41 B MATCH; the if-nest form read 38), 0x009CC0B0 (+ CCRC opt-in) pass; 0x00A57BD0 (222 v 227) and
  0x00ABC370 (21 v 20, three spellings) held (F534-8 / F534-9, held_rows/P1). Seven more read as text only (not compiled): 0x0070E650 /
  0x0070E6A0, 0x00995EB0, 0x00BEBBB0, 0x00BC6B50 need a declaration or inline body (F534-3 / -5 / -6 / -7); 0x006403A0 is probe-able (F534-4).
- P1 gates: vland HEADER_POLICY -> MATCH / RELOCATION_MATCH PASS; leaf raw-equal 41 / 163; .drectve equal; pk: nothing gained besides the leaf;
  link (EXPECT first) unit 0 -> 0, control +1 (planted strong GetRandomValidationValue); no table change (rederive: __imp__GetSystemTime@4
  reproduces); census: the old spellings only in their own rows; name_gate FAIL(3) -> PASS, FAIL(4) -> FAIL(2) (HEAD's GetSystemTime split /
  SYSTEMTIME_ local); layout DIFF: 0x004FAB10 names / types only (16 B both), 0x009CC0B0 HEAD empty view (1) -> header 0x110 (asserted; no member
  touched, no sizeof use: NF531-2); tracker base2 v u_P1: 2 SPLIT_CLOSED -> agree_pdb, 0 NEW_SPLIT, 32,156 -> 32,158. As stated.
- Stopped on budget, not on the stop rule (no full batch was run): every row is its own port (63 families for 80 rows), and ~69 screen
  passes stay unprobed, incl. five CEnginePrimitiveManager* ctors whose headers declare the ctor and the nine NPlayerGui ctors (FAMILY_YIELD.tsv).

## Hand-back
- Ready: batches/I0 (6 rows, +4 agree_pdb), batches/P1 (2 rows, +2). EXPECTED_MOVES.tsv covers both (6 moves; 32,156 -> 32,162 together).
- relabel.tsv / CATALOG.tsv: 0x007650D0 (NF532's line, carried). DESCRIPTIVE / DATUM_WITNESSES header only (every name is in a PDB set).
- Locks released (LOCKS.txt).
- Hash-keyed lists: datum_witnesses.tsv, einit_anchors.tsv, einit_thunks.tsv name none of the 8 rows (grep by address): no replacement line.
