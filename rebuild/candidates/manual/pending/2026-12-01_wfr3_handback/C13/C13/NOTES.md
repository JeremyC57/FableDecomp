# C13 (wfr3 closure pool, porter W3C13): notes

## Result
- 27 units probed: **1 ported** (u9), 11 header_lane (u2, u5, u7, u11, u13, u17, u18, u20, u21, u25, u27), 15 held (u1, u3, u4, u6, u8, u10,
  u12, u14, u15, u16, u19, u22, u23, u24, u26), 0 not_naming (VERDICTS.tsv, one reason each). Two rows handed: u9's binder and the
  0x0054E640 half of u11 (u11 itself stays `header_lane`).
- One land_scripted run dir, `batches/C13/`, 2 rows, one unit each (UNITS.tsv): 0x005546F0 (u9), 0x0054E640 (u11 partial, RULINGS_NEEDED C13-R1).
- Tracker dry run (one run, base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own TABLE / HAND files
  via apply_tables, no relabel; `evidence/trkdiff_C13.txt`): exactly the 2 moves of EXPECTED_MOVES.tsv (written first,
  `evidence/expected_written_before_run.txt`), plus the stated non-move narrowing 0x0052C730 split_fixable 3 -> 2. 0 new splits.
  - split_fixable -> agree_pdb: 0x0052C920 (u9 target), 0x0054E640 (the binder's own stand-in self -> PDB).
  - Counts at that base: agree_pdb 32,959 -> 32,961; split_fixable 3,584 -> 3,582; everything else unchanged.

## Route per row
- 0x005546F0 (u9): the row-local global `struct CChangingStateComponent` (non-virtual QAE ProcessChangeState, 150 placeholder virtuals) and the
  CMorphingSprite / SStateInfo layout views -> engine/NUISystem_CMorphingSprite.h (CSprite : NUISystem::CChangingStateComponent): the base call
  is the qualified protected virtual ?ProcessChangeState@CChangingStateComponent@NUISystem@@MAEXXZ; GetState(TargetState)->StateChangeFlag & 8
  (slot 135, CUIState +0), ChangeGraphic(GraphicIndices[TargetState], UpdateTime) (slot 151; the float argument pushes the same dword).
  Self unchanged (agree_pdb). Two defines only (FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE, FABLE_RETAIL_DEF_CLASS_BASE, as the landed 0x00555140).
- 0x0054E640 (u11 half): the row-local CChangingStateComponentInitialiseCalls / CViewportInitialiseView views, local NUISystem::CManager,
  CSpriteGraphicsPointer / CGraphicDataBankCalls stand-ins (and the _quarantine CGraphicDataBank include) -> engine/NUISystem_CViewport.h,
  NUISystem_CManager.h (inline GetGraphicsBank), CGraphicDataBank.h (_GRAPHICSIZE + _FRAMESIZE opt-ins: GetGraphicFrameWidth / Height at
  slots 21 / 22), CCountedPointer.h with the TU-mate 0x00554740's release recipe (RELEASEDATA + _CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY + the
  /Os destructor specialisation; without it the gained ~CCountedPointer<CGraphicDataBank> pick-any copy read NEQ 53 v 5 at 0x004194B5, run1).
  Self -> ?Initialise@CViewport@NUISystem@@UAEXXZ (Ego_r / FableWin; the spelling caller 0x0053F810 already binds). The unit's other binder
  0x00547360 needs NUISystem_CSwappingStateComponent.h to declare its Initialise override (FOLLOWUPS C13-F4).
- No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is.

## Gates (batches/C13/evidence)
- vland --recheck-landed HEAD and new: 2/2 RELOCATION_MATCH / PASS both (vland/). HEAD warns SHARED_HEADER_AVAILABLE (CMorphingSprite / CManager);
  new has no warning. Strict (r449d): HEAD 2/2 HEADER_POLICY -> new 2/2 RELOCATION_MATCH PASS, no warning.
- objcmp: leaf RAW_EQUAL 72/72 and 176/176, relocation offsets equal; `.drectve` equal on both (SUMMARY.txt). Each Leaf is a symbol its new
  object defines (exact match).
- name_gate: HEAD FAIL (4) / FAIL (8) -> new PASS / PASS.
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on each new object: neq 0 (HEAD neq 0). 0x0054E640 gains five pick-any copies, all leafref n / reach n: three read EQ at their
  addresses (ReleaseData 0x00419108, ~CCountedPointer 0x004194B5, copy ctor 0x0041BA30), two NOADDR (operator-> and the inline GetGraphicsBank:
  no address in the table, self_symbols or the dry-run records) (pk/addrs_note.txt). 0x005546F0 gains none; its new object also references
  __fltused (UpdateTime is now a float, as in the header; a CRT symbol, not a table pair).
- Definer link (expected counts written first, link_C13_expected.txt; COMDAT selections comdat_selections.txt): C13 HEAD 0 / new 0;
  C13plant HEAD 1 (?ProcessChangeState@CMorphingSprite planted) / new 1 (?Initialise@CViewport planted; its five copies Any, no duplicate);
  C13def with the HEAD census objects 0x00419108, 0x004194B5, 0x0041BA30, 0x00554740, 0x0053F810: HEAD 0 / new 0; 0x0053F810's reference to
  ?Initialise@CViewport@NUISystem@@UAEXXZ is unresolved at HEAD and resolved by the new row. All as stated.
- Callee pairs: differential (callee/*_diff.txt: exactly the two base-call respells) and absolute against the dry-run records
  (callee_abs.txt: 5 SELF, 1 __real constant skipped by the table, 0 NOT_BOUND).
- Layout (laymove r3, layout/): 12 lines, all numeric, all SAME_OFFSET (TargetState 328, UpdateTime 336, GraphicIndices 396, StateChangeFlag 0;
  Size.X 204, Size.Y 208, GraphicIndex 368, PGraphicsBank 16, the counted pointer sizeof 8 and its info record RefCount / DeleteFunc / Data).
- Old-spelling census (oldspelling_census.tsv, oldspelling_census_objects.tsv): every source naming ProcessChangeState or
  CChangingStateComponentInitialiseCalls, HEAD objects of all of them compiled (work/hobj, all MATCH / RELOCATION_MATCH): each dropped pair is
  emitted by its batch row only (the 0x0054E640 HEAD mock test object spells the stand-in too; a test object has no retail target). Hence 2
  deletes, no rewitness.
- Table: TABLE_CHANGES 2 delete (each new pair is already tabled under 0x0053E4E0 / 0x00543D30, NF517: no add; rederive.tsv). apply_table --dry
  on the sandbox copy (equal to the repo table): misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES header only.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): lines 270 (close: entry 42 is this port) and 2950
  (keep: names 0x0052C730 only in its reason column; the batch narrows it) (T3_PULL.tsv). No T3 line names a batch row in column 2 / 3.
- land_check by import (land_check_shape.txt): screen OK, results OK (2), holds stops only on the missing wfr3-C13 claim line (the
  coordinator's); per row: no T3 line, no open claim, lock W3C13 (released at the end, LOCKS.txt).
- Hash-keyed lists: no HEAD sha1 hit; no landed row includes a batch source (hash_lists.txt). orig/ equals the repo for both rows and no
  header / oracle / row source changed after the gate run (orig_cmp.txt). HEAD descriptive_names.tsv lists neither row nor the targets, so
  DESCRIPTIVE.tsv is header only.
- Tests: none edited; the HEAD tests are self-contained mocks (DEBT C13-D1, R-WFB1-TEST).
- Superseded evidence: evidence/run1/ (0x0054E640 without the counted-pointer release recipe: one gained NEQ copy; otherwise identical).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane (11), declarations copied from the PDB name files (FOLLOWUPS C13-F1..F11): u2 (~CBossDef), u5 (CCameraManagerDef Copy /
  operator=, the NF386 _COPY_DECLS form), u7 (nested CChangeText ctor), u11 (CSwappingStateComponent::Initialise override), u13 (out-of-line
  CCharString::MakeOwnCopyOfData / SetChar, as C12-F1), u17 (CDataOutputStream::WriteMatrix3x4; seven family emitters of the old pair),
  u18 (CDataInputStream::ReadMatrix3x4; ten family emitters of the non-virtual base spelling), u20 / u21 (CCombatAbility*Data(ECombatAbility
  InterfaceType) and the Def default ctors), u25 (CCombatRing ctor), u27 (CCombatManager::GetCombatWheelRadiusForAttacker + inline GetWheelRadius).
- u17 / u18: 0x00AA4CA0 and 0x00A98AF0 each probed RELOCATION_MATCH on their engine headers (drafts/, evidence/probes/), but neither would move
  or even narrow a record alone (the old spellings have six / nine more landed emitters), so they are not handed; locks released unedited.
- held (15): binder selves that are stand-ins needing their own port or emission design first (u1, u6, u8, u12, u14, u15, u16, u22, u23, u26),
  whole-row migrations (u3, u4, u10, u24) and identity in doubt (u19: no PDB names a CParticleMorphManager).

## Process notes
- Cross-pool overlap: pools/C*.tsv name neither row nor the targets 0x0052C920 / 0x0052C730 outside C13.
- Every probe, lock, orig/ copy, census compile, link and the vland / strict / name_gate / tracker chains checked LANDING_IN_PROGRESS first
  (the scripts refuse on it); it was absent at every check. At most two compile jobs at once (in practice one). One tracker dump at a time
  (trkrun compacts and cleans).
- Tools are C12's, copied with the folder name changed (tools/), plus tools/hobj.py / hobj.sh (HEAD census objects without a lock) and
  tools/link.sh. Compile dirs, the rsroot sandbox, census objects and the compact extracts removed with clean.py at the end.
- No rm, sleep, kill, git or writes outside this folder.
