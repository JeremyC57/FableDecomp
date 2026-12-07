# BEH63 run uPA (land_scripted): the PerformAction unit, respelt onto CAIStateGroup_ScriptingBase<CAIStateGroupBase> (7 rows; unblocks nPA 0x00902021)
| row | old self (made-up / local) | new self (PDB) | sets |
|---|---|---|---|
| 0x008FE95B | ??0CAIStateGroup_ScriptingBase@@QAE@XZ (non-template local model) | ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ | one PDB |
| 0x008FEA25 | ?CAIStateGroup_ScriptingBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z (free) | ??_G?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@UAEPAXI@Z | slot 0 of 0x0128B044 (Ego_r has the ??_E / ??1) |
| 0x008FEF8B | ??0CAIStateGroup_PerformAction@@QAE@XZ (base = ??0CInterestingToVillagersDef@N_008fe95b@@, a third spelling) | unchanged self; base call now the template ctor | FableWin |
| 0x008FEF9D | ?CAIStateGroup_PerformAction_ScalarDeletingDestructor@@YIPAXPAXHI@Z (free) | ??_GCAIStateGroup_PerformAction@@UAEPAXI@Z | FableWin |
| 0x00935160 | ?Check@Condition@NCondition00935160@@QAE_NXZ (row-local structs) | ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ (re-port, 327 bytes) | Ego_r + FableWin |
| 0x009352B0 | _CAIStateGroup_PerformAction_IsRunnable (extern "C" stub -> _ForwardTarget_00935160) | ?IsRunnable@CAIStateGroup_PerformAction@@UAE_NXZ (`return CanFire();`) | Ego_r + FableWin |
| 0x009352C0 | ?Update@CAIStateGroup_PerformAction@@UAEXXZ (self unchanged) | its Fired call: ?Fired@CAIStateGroup_ScriptingBase@@QAEXXZ -> the template's IAE spelling (closes 0x009350C0's split) | Ego_r + FableWin |
- Headers (BEH set, CAIStateGroup*.h; BRIEF_DEF53's set untouched): engine/CAIStateGroup_ScriptingBase.h add-only opt-in
  FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT (protected ctor, Fired, CanFire, NextFrameFireable; implicit dtor) and
  engine/CAIStateGroup_PerformAction.h add-only opt-in FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION (the real class on the template; R1 macro
  _R1_IMPLICIT_CTOR drops the ctor for the Alloc). hdrcheck2: default=same, every old macro =same; includer proof 4 / 4 SAME (HEADERS_TOUCHED.txt).
- Thin ??_G rows (NF467 form): 0x008FEA25 / 0x008FEF9D include their ctor rows; they grade on a shadow root holding this run's two ctor sources
  (tools/mkshadow.py + gsubfr.sh), exactly what the tree holds once the run lands. 0x008FEF8B gains `optimize("s")` (its ??_G's `pop ecx`; the ctor's
  bytes are the same under /O2).
- CanFire shape: the PeekTC<CTCPerceiveThing> lookup has to sit in the final && chain; an early `if (!PeekTC) return false;` swaps ebx / ebp through
  the body (bisected against the landed local model, which matches).
- TABLE_CHANGES (5): ??_7 respell (R58-3 census in evidence/CENSUS_vftables.txt: only 0x008FE95B, and its includer 0x008FEA25, emit either
  spelling; ??_7CAIStateGroup_PerformAction@@6B@ is unchanged), the base-ctor respell, the Fired respell, the CanFire add, the GetPosition delete.
- descriptive_names.tsv: delete the 0x008FE95B line (??0CAIStateGroup_ScriptingBase@@QAE@XZ, one-source:caller-binding); the new self is a one-PDB
  name, used as proven (owner 2026-11-30): no new descriptive line.
- T3: nf290 (0x00980BD0) names 0x009352C0 as a stand-in binder of AIAction_SpeakToTarget; this run does not change that call, so the line is
  pulled for the land and restored byte-identical (R47-2 / R58-2, the landing beh58 rG1 T3_SETASIDE.tsv form). T3 nf314 (0x008FCF80 census, "00935160:NOTPDB") is now stale for
  0x00935160 (its self is PDB); left for the coordinator (R522_7.tsv).
- Catalog relabels (relabel.tsv): 0x008FE95B, 0x008FEA25 / 0x008FEF9D (`scalar deleting destructor', the sibling 0x008FEF6F form), 0x00935160 CanFire.
  Regraded with them in the oracle (logs/vland_s4.log): RELOCATION_MATCH + PASS 6 / 6, strict headers + strict leaf, no WARN.
- DERIVED_TABLE_CHANGES_proposed.tsv: the IsRunnable / Update slot lines (witness 008fef8b), slotscreen ok 2 / 2.
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + test PASS 7 / 7 (logs/vland_s1.log, s2 for 0x00935160 after the CPlayer header fix, s3 for
  0x009352C0). Strict headers: PASS for 6; 0x009352C0 is HEADER_POLICY at HEAD too (logs/vland_009352c0_head_strict.log; R57-3 parity), so it is
  graded non-strict.
- pk_all (worktree bindings, PK_post.tsv; main-repo HEAD bindings, logs/pk_main.txt): NEQ 0 on all 7 objects.
- vtgate2 with this run's selves applied (logs/vtgate2_sim.txt): 0x0128B044 14 / 14 OK, 0x0128B398 14 / 14 OK; the two remaining lines
  (??_7CIntelligentPointerConstThing / ..Creature "retail vftable not found") come from 0x009352C0's local models and print the same at HEAD
  (logs/vtgate2_009352c0_head.txt).
- Tracker (trksim2): 8 moves, all to agree_pdb (EXPECTED_MOVES.tsv).
- Witness (witsim, uPA alone): pre PASS 7, derive 7 / 7 RELOCATION_MATCH, 0 rows miss a pair, control 7 / 7 reproduced; wsweep 0 missing.
- land_check pre (no-claim copy, T3PORT=009352c0:nf290): PASS (logs/REPORT_pre_noclaim.md).
