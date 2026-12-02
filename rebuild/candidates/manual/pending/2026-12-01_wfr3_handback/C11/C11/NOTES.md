# C11 (wfr3 closure pool, porter W3C11): notes

## Result
- 30 units probed: **3 ported** (u3, u5, u23), 7 header_lane (u14, u16, u17, u19, u26, u27, u29), 20 held (u1, u2, u4, u6..u13, u15,
  u18, u20, u21, u22, u24, u25, u28, u30), 0 not_naming. One reason each in VERDICTS.tsv; header declarations in FOLLOWUPS.tsv.
- One land_scripted run dir `batches/C11/`, 3 rows (each its own unit): 0x005580B0 (u3), 0x0043A2A0 (u5), 0x0096A250 (u23).
- Tracker dry run (base then new in one session, both REPO_STABLE with the same stamp; spec `evidence/spec_C11.json` with the batch's
  TABLE / HAND files via apply_tables; `evidence/trkdiff_C11.txt`): exactly the 4 moves of EXPECTED_MOVES.tsv (written before the run,
  `evidence/expected_written_before_run.txt`): 0x005578A0, 0x009E21D0, 0x0091D820 split_fixable -> agree_pdb; 0x0096A250
  rtti_identified -> agree_pdb. 0 new splits. Counts: agree_pdb 32,956 -> 32,960; split_fixable 3,586 -> 3,583; rtti_identified 1,939 -> 1,938.

## Rows
- 0x005580B0 (u3): `bool __fastcall AreAllowedToCoexist(EGameAction, EGameAction)` declared with engine/EGameAction.h (no header declares
  the function; Ego_r + FableWin ?AreAllowedToCoexist@@YI_NW4EGameAction@@0@Z); the call casts the two row-local longs (DEBT C11-D1,
  RULINGS_NEEDED C11-R2: T3 nf312 called a cast stand-in debt). `// Leaf:` line added = the tracker self (unchanged). Rename-only.
- 0x0043A2A0 (u5): the row-local pointer-form declaration gives way to engine/SubtitleDrawGlobals.h (FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29 +
  FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29, as the landed 0x0048FAB6) + rebuild_abi.h; call by reference (R489-3 clean). Rename-only.
- 0x0096A250 (u23): the stand-in `struct C` + `base_init` -> engine/CAIStateGroup_WhisperRetreat.h VIRTUAL_MODEL with the landed
  sibling 0x0090188B's four defines; `NumHits = 0; FrameOfLastHit = 0; CAIStateGroup_EnemyCreatureBase::Initialise(...)` (retail tail jump).
  The self moves ?Initialise@C@@QAEXXZ -> ?Initialise@CAIStateGroup_WhisperRetreat@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z.
  Catalog name is already CAIStateGroup_WhisperRetreat::Initialise (no relabel). No ctor in the TU, so no vftable is emitted.
- No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is. No landed row includes any of the three sources.

## Gates (batches/C11/evidence)
- vland --recheck-landed HEAD and new (work/vland_C11{h,n}.log): 3/3 RELOCATION_MATCH / PASS on both sides.
- Strict r449d: 0x005580B0 / 0x0043A2A0 HEADER_POLICY at HEAD and new alike (row-local header classes, untouched: DEBT C11-D2, "not worse");
  0x0096A250 HEAD RELOC_NAME + STANDIN_LEAF warnings -> new clean RELOCATION_MATCH.
- objcmp (SUMMARY.txt): leaves RAW_EQUAL 189/189, 218/218, 13/13 with relocation offsets equal; `.drectve` equal on all 3; each Leaf is
  a symbol its new object defines.
- Rename-only proof (R521-1, rename_proof/): 0x005580B0 and 0x0043A2A0 HEAD v new objects equal (symbol table + every non-debug section's
  bytes and relocations) under the one undefined-symbol map; planted control (0x0096A250, whose defined self changes) reads MAP_DIFF.
  RENAME_MAP.tsv carries the two lines for land_check's rename stage. (These are rename-only rows but took the full gates anyway.)
- name_gate HEAD v new: 6 -> 5, 11 -> 10, 4 -> PASS (no worse).
- purity: genuine both sides; no __asm / naked / _emit / volatile.
- pk_all --leaf on each new object: neq 0 (HEAD 0). Copies equal HEAD's (rename-only objects); 0x0096A250's object defines only its leaf.
  The one copy with an address (??2@YAPAXIPAX@Z at 0x00405C10, 0x0043A2A0) reads EQ, unchanged from HEAD.
- Definer link (expected counts written first, link_C11_expected.txt): link_C11 HEAD 0 / new 0 duplicates, HEAD's three stand-in
  callees unresolved, new none; link_C11plant (new set + a second copy of the new 0x0096A250 object) 1 duplicate, the planted leaf.
- Layout (laymove r3, layout/): 0x0096A250 C::NumHits / FrameOfLastHit 40 / 44 -> CAIStateGroup_WhisperRetreat 40 / 44, 2/2 SAME_OFFSET.
- Callee pairs: differential (callee/*_diff.txt: exactly the one renamed pair per row) and absolute against the new dry-run records
  (callee_abs.txt): 12 SELF, 2 pre-existing non-self spellings emitted identically at HEAD (DEBT C11-D4), 0 NOT_BOUND.
- Table (rederive.tsv): every other line witnessed by the rows reproduces. TABLE_CHANGES: 1 replace (the PDB AreAllowedToCoexist pair is
  tabled nowhere) and 2 deletes (the PDB pairs are already tabled under 0x00646A46 / 0x0095A380, NF517). apply_table --dry on a copy
  equal to the repo table: misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES header only.
- Old-spelling census (source level, every landed source): AreAllowedToCoexist is named only by this row and the target row; of the 25
  landed sources naming GFACoordToVCoord only 0x0043A2A0 declares the pointer form (all others the reference form or the header); base_init
  is spelled only by 0x0096A250 (0x0055AC90 names a different stand-in in a comment). Hence deletes, no rewitness.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): 7 lines (110, 272, 789, 1012, 1148, 1297, 2964),
  all pull_and_restore in T3_PULL.tsv. Line 110 (nf289) names 0x0043A2A0 in column 2 as a target of another binder (0x00892810): the
  lander holds the row unless the coordinator pulls it. Line 2964 (nf386) is answered by this batch once it lands (the other four binders
  it names already use the reference form): the coordinator may close it instead of restoring.
- land_check by import (land_check_shape.txt): screen OK, results OK (3); holds stops only on the open wfr3 claim (as C08 / C10).
- Hash-keyed lists: no HEAD sha1 hit (hash_lists.txt). orig/ copied from the repo at 04:15Z after the DEFG / SPELL landings
  (orig_copied_at.txt); DESCRIPTIVE.tsv header only (every spelling is in Ego_r + FableWin).

## Not ported (VERDICTS.tsv)
- header_lane (7): u14 C3DBoundingBox::CalculateMatrix + the two GetBoundingBoxTransform overrides; u16 C3DMeshPartitionElement::WriteToFile;
  u17 C3DPrimitive2::CalculateTextureChangeFlags(const C3DMesh2&); u19 CThingAICreature::UpdateBrain + CAIBrain::Update; u26
  CThingCreatureBase::UnsheatheDefaultWeapon; u27 a CTCNymph inline accessor; u29 CAIStateGroup_RecoverStealableItem::FindPTargetPoint.
- held (20): u1 DIFFERs at HEAD; u13 / u22 target selves look wrong (RULINGS_NEEDED C11-R1); u21 definer collision with 0x00967D40's
  out-of-line WanderWithinTavern (FOLLOWUPS C11-F5); u4 / u15 / u28 same-TU stand-in bodies of the targets; u12 / u18 the binder's own
  signature or body is wrong; the rest are whole-row ports of large row-local models onto headers (research-sized).

## Process
- Every probe, lock, orig/ copy, compile chain and tracker run checked LANDING_IN_PROGRESS first; two landings (wfr3-DEFG, wfm4 SPELL)
  ran during the round and the u5 probe waited for them. The sandbox catalog / oracle copies were refreshed after them, before the gate chain.
- At most one compile job at a time; one tracker session (base + new, compacted, one dump at a time). Compile dirs and tracker
  sandboxes cleaned with clean.py at the end.
- Tools are C10's (tools/, folder name changed) plus tools/renameproof.sh (the R521-1 object-map proof).
- No git, no rm / sleep / kill, no writes outside this folder.

## For the coordinator
- **If u3 (0x005580B0) is not accepted (RULINGS_NEEDED C11-R2: the cast at the call):** drop `005580b0` from rows.txt, RESULTS.tsv,
  UNITS.tsv, SELF_SYMBOLS.tsv and RENAME_MAP.tsv, the `replace ?AreAllowedToCoexist@@YI_NJJ@Z -> ...` line from TABLE_CHANGES.tsv, the
  0x005578A0 line from EXPECTED_MOVES.tsv (3 moves remain), and the nf312 (line 1297) line from T3_PULL.tsv. u5 and u23 are independent
  (separate units, separate table lines, no shared object): their gates stand unchanged.
- u23 slot pairs: the landed ctor 0x00901867 emits ??_7CAIStateGroup_WhisperRetreat@@6B@ from a row-local model whose only virtual is a
  dtor, so no landed object emits a slot-1 pair onto 0x0096A250 and no table line targets 0x0096A250; nothing to add under R527-1.
  The new self ?Initialise@CAIStateGroup_WhisperRetreat@@UAE... is bound at no other address (reloc_bindings / self_symbols grep: none).
- Pool overlap: pools/C04.tsv u32 names 0x0043A2A0 only as a TARGET (binder 0x00892810, the ShowOnScreenMessage stand-in); this batch
  edits 0x0043A2A0's own source (its call to GFACoordToVCoord), not 0x00892810, and leaves 0x0043A2A0's self unchanged.
- name_gate: the new failure sets are HEAD's minus the one fixed line (evidence/name_gate/HEAD_v_new_diff.txt).
- u5 precedent: 0x0048FAB6 (CSubtitleRenderer::DrawButtonText) defines both FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29 (line 13) and
  FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29 (line 32).
- Staleness after the wfm4-AUDIO landing (04:24-04:26Z): orig/ still equals the repo for all 3 rows, head/payload.json equals a fresh
  recheck.py payload entry by entry, and apply_table --dry on a fresh table copy still reads misses 0 / multi-target 21 -> 21
  (evidence/orig_cmp.txt). The tracker numbers above are at the pre-AUDIO base; the lander's pre / tracker stages re-grade.
- u21's definer collision was measured (0x00967D40's HEAD object: strong NoDuplicates ?WanderWithinTavern@...).
- Final cleanup: all compile dirs, rsroot (catalog / oracle copies), tracker compacts and the stray rows link removed with clean.py;
  land_check's screen over the whole C11 folder reads OK (evidence/screen_whole_folder.txt). Locks released 04:26:39Z (LOCKS.txt).
