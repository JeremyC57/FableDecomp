# C17 (wfr3 closure pool, porter W3C17): notes

## For the coordinator (hand steps; no lane tool reads them)
1. T3_PORT_QUEUE line 345 (nf296 0x00a043a0, entry 270) names both batch rows in column 3 ("Left: 0x006894C0 ..., 0x005BC5C6"): the
   holds stage will stop on it until the line is closed (T3_PULL.tsv: close; this batch is that entry's answer). Line 471 (nf300
   0x009F4C60) names 0x005BC5C6 in column 4 only: pull_and_restore (unchanged pair).
2. No claim line `wfr3-C17` exists yet (land_check pre stops there, evidence/land_check_shape.txt; both screens and the results stage are OK).
3. Ruling question C17-R1 (u24): RULINGS_NEEDED.tsv.

## Result
- 28 units probed (VERDICTS.tsv, one reason each): **1 ported** (u11), 4 header_lane (u6, u9, u10, u28), 23 held, 0 not_naming.
- One land_scripted run dir, `batches/C17/`, 2 rows: 0x005BC5C6 and 0x006894C0 (u11), one unit (UNITS.tsv: both carry unit 005bc5c6,
  the C06 two-binder precedent: the expected move needs both rows).
- Tracker dry run (one run for this batch, base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own
  TABLE / HAND files via apply_tables; `evidence/trkdiff_C17.txt`): exactly the move of EXPECTED_MOVES.tsv, written first
  (`evidence/expected_written_before_run.txt`): 0x00A043A0 split_fixable (3 spellings) -> agree_pdb (1). 0 new splits, nothing else
  changed. Counts at that base: agree_pdb 32,977 -> 32,978; split_fixable 3,569 -> 3,568. The repo stamp was re-checked at the end
  (evidence/staleness_recheck.txt): unchanged since the run; orig/ equals the repo for both rows.

## Route (u11, target 0x00A043A0 CInputEvent::GetJoystickPosition)
- 0x005BC5C6 NInventory::CTCInventoryBase::GetRightStickPosition: the row-local `CInputEvent { _data[0x34]; ctor; dtor; GetAnalogueVector }`
  -> `#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS` + `engine/CInputEvent.h` (before the existing `#pragma optimize("s", on)`, F519-3),
  call `event.GetJoystickPosition()`. The local C2DVector stays, as in the landed NF160 rows 0x00690480 / 0x00689C40 / 0x0068CAC0 that use
  the same header + opt-in. Leaf line: the full self (was the bare "GetRightStickPosition").
- 0x006894C0 CInputProcessInventoryBase::ProcessInput: the row-local `enum EInputEventType` + `CInputEvent { struct C2DVector; GetType;
  GetAnaloguePosition }` -> `engine/C2DVector.h` + `FABLE_RETAIL_CINPUTEVENT_ACCESSORS` + `engine/CInputEvent.h`; the local
  `CInputEvent::C2DVector stick` becomes `C2DVector stick`. Leaf line: the full self (was the bare "ProcessInput").
- No header edit, no overlay, no test edit; both selves unchanged (agree_pdb).

## Gates (batches/C17/evidence)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS for both rows on both sides (vland/). Strict (r449d): HEADER_POLICY ->
  HEADER_POLICY both rows (not worse; new drops the CInputEvent warning on both rows and the C2DVector warning on 0x006894C0; strict/).
- objcmp: leaves RAW_EQUAL 114/114 and 476/476, relocation offsets equal; `.drectve` equal (SUMMARY.txt). Each Leaf is defined by its new
  object (exact match).
- Rename-only object proof (R521-1, proof_C17_objmap.txt): HEAD v new ALL_EQ for both rows under one undefined-symbol map each
  (?GetAnalogueVector@CInputEvent@@QBE?AVC2DVector@@XZ / ?GetAnaloguePosition@CInputEvent@@QBE?AUC2DVector@1@XZ =
  ?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ). The full gates were run as well.
- name_gate: 0x005BC5C6 HEAD FAIL (9) -> new FAIL (6); 0x006894C0 HEAD FAIL (7) -> new FAIL (3) (the 00a043a0 lines FAIL -> OK, the
  CInputEvent / C2DVector SHARED_HEADER lines gone; the rest are HEAD's other local models, DEBT C17-D2 / D3).
- purity: genuine both sides, both rows; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf: HEAD and new outputs identical for both rows (no pick-any copy at all; neq 0 both). No gained copy.
- Defined symbols HEAD = new; undefined: exactly the one swap per row (syms/); vt/dtor definitions 0 / 0.
- Definer link (expected counts written first, link_C17_expected.txt): C17 0 / 0 duplicates; C17plant 1 / 1 (the planted
  0x005BC5C6 leaf copy, as stated); C17def (+ the HEAD object of 0x00A043A0): 0 / 0, the new reference resolves, HEAD's two stand-ins
  stay unresolved. All as stated.
- Callee pairs: differential (callee/<a>_diff.txt: exactly the 0x00A043A0 pair per row) and absolute (rederive.tsv: the two stand-in
  lines GONE, every other new pair REPRODUCES or is tabled under another witness; the four __real constants are skipped by the table).
- Layout (laymove r3, layout/laymove.tsv), SAME_OFFSET on every line:
  - 0x005BC5C6: CInputEvent _data +0 -> Data +0; sizeof 0x34 both (the local `_data[0x34]`; the header's static assert, = Ego_r
    struct_layouts_egor.tsv CInputEvent 52 bytes). The row constructs the event on its frame, so the size pair matters and is equal.
  - 0x006894C0: HEAD's local CInputEvent had no data members (sizeof 1): laymove has no member line for it. The row only takes it by const
    reference (`const CInputEvent& event`, GetType / GetJoystickPosition calls), so no size or offset of it reaches the code; the real
    class is 0x34 bytes (struct_layouts_egor.tsv CInputEvent 52). The nested stand-in C2DVector X +0 / Y +4 -> engine/C2DVector.h X +0 / Y +4
    (sizeof 8 both); the row defines no FABLE_RETAIL_C2DVECTOR* macro, so it compiles the header's default branch (pack(1) X, Y; default,
    (x, y) and copy constructors). The stick is returned by hidden pointer into the local either way (leaf raw-equal, object ALL_EQ).
- Old-spelling census (census/oldspelling_census.txt): mangled tokens and source spellings of GetAnalogueVector / GetAnaloguePosition
  over rebuild/src, rebuild/include, rebuild/tests: the only declarations / calls in landed rows are the two batch rows (the rest are
  comments, and two test mocks whose test objects have no retail target). Hence 2 deletes, no rewitness (TABLE_CHANGES.tsv); the new pair
  is already tabled under 0x00A0DFC0 (NF517: no add).
- apply_table --dry on a sandbox copy equal to the repo table (re-copied at the end): delete 2, misses 0, multi-target 21 -> 21.
- Hash-keyed lists (hash_lists.txt): neither HEAD row_sha1 nor address is keyed in datum_witnesses / einit_anchors / einit_thunks; no
  landed row includes a batch source.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): lines 345 (close) and 471 (pull_and_restore) only.
- land_check pre (land_check_shape.txt): both screens OK (batch and this folder), results OK (2); holds stops on the missing claim line.
- Tests: none edited; both HEAD tests are self-contained behaviour models (DEBT C17-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane (FOLLOWUPS C17-F1, F2, F4, F5): u6 (CMap.h Clear + CHeightMap friend), u9 (NUISystem_CIME.h Shutdown), u10 (CIndexedArray.h
  accessors), u28 (CLocalDetailPrimitiveMeshZSpriteBatch.h RelocateData / SetupPrimitiveDesc).
- u3 held on its census: ?Copy@CMemoryBuffer@@QAEXKPBX@Z is emitted by 26 landed rows (FOLLOWUPS C17-F3 lists them); 0x00773B20 alone
  cannot close 0x009F1760.
- u24 held after a full probe (FOLLOWUPS C17-F6, RULINGS_NEEDED C17-R1): 0x00BF8030 and its co-emitter 0x00BF84C0 both grade
  RELOCATION_MATCH with an inline destructor + class operator delete (gained ??_G reads EQ at 0x00BF8C10), but the inline
  ??1CLandscapeBackgroundLoadTask@@QAE@XZ Any copy duplicates the landed NoDuplicates owner 0x00BF63E0 at link (like-for-like 0 -> 1),
  the pattern the C04 verifier pulled. Drafts, objects-free evidence and both link outputs: work/u24_parked/. Locks taken and released.
- The rest: whole-row migrations of header-served classes (u1, u2, u4, u13, u14, u16, u21, u26), binder selves that are stand-ins
  (u7, u8, u12, u15, u17, u20, u22, u25), identity in doubt (u5, u23), the CIntelligentPointer retype family (u18, u19), u27 (T3 column 2
  + HEADER_QUEUE, three stand-in classes).

## Process notes
- Tools are C15's, copied with the folder name changed (tools/); chainC.sh, trkrun.sh rewritten for C17; wait_space.py added (inotify
  wait on free disk space, no sleep / polling loop).
- Disk ran out twice during the coordinator's STAM landing (8.6 MB free at worst): no lock, copy or compile was started until
  LANDING_IN_PROGRESS was gone and space was back (wait_marker.py / wait_space.py).
- Every lock, orig copy, vland compile and tracker step checked LANDING_IN_PROGRESS first; the laymove run (clang only) and the two u24 link
  checks (no compile, objects already built) did not check it. At most one compile job at a time; one tracker
  dump at a time (compacted, then cleaned). The batch briefly held four rows (u11 + u24); u24 was moved out to work/u24_parked when its
  link gate failed and the two-row evidence (whose tracker run, table files and row sources are unchanged) was restored; vland and strict
  were rerun for the two rows so the logs and head/payload.json describe exactly rows.txt.
- No rm, rmdir, sleep, kill, git, or writes outside this folder (checked: no new __pycache__ / .pyc under the repo's tools/ or rebuild/, no
  new files of this session in /tmp). Compile dirs, sandboxes, objects and the tracker dumps were removed with
  clean.py.
