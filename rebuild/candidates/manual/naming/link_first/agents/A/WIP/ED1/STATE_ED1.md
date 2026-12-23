# STATE ED1
2026-12-23 ~16:00 UTC started. Base 4deffa4e53. Tools in $L: comp.py (closures), sh.py (shared names), nb.py (PDB object of the neighbours), xr.py (references in Fable.exe), dg.py (deleting destructors of an object).
Kit 1 = E1_SHARED_1: rows that share one name although their code differs (RS5 SHARED "different code").
RS5 patches found WRONG: 009e23a0 keeps GFXToY, 009e23f0 = ?GFYToX@@YIMM@Z (FableWin/Ego_r lib_global_tools.obj order); 0040ec50 is called by 00e7fd50 as ??_GCWideString (keeps the name);
 00953890 = ~CCreatureAction_DragonBurninateInto (needs ED3's header); 00c52a80 = SDK readTsc (SalCpuInfo.obj, static).
MAIN (16:0x): account C has proven patches for 16 of my rows, editors/FROM_C.tsv; compare agents/C/plans/<plan>/ (EDITS.tsv, RESULTS.tsv) and carry both findings in ONE edit per row:
 C2 00cdbd00 00d167c0 00d16bb0 00dfde30 00ea5130 00ecca10; C3 009825f0; C4 00aed2f0 00b94d30; C7 004189c2 008110a0 0084ae00 00883180 009e7f00 009f1650 00a399e0. None is in kit 1.
MAIN (16:1x): 005359a0 (RS6 G018) went to account B: leave it out of every kit.
More wrong RS5 names: 008fcf30 = ?UpdateMain@CAIStateGroupBase@@QAEXXZ (Ego_r ai_state_group.obj 3, FableWin 4), not Process; 008fcf50 = ClearTerminateFlag (Ego_r 5). Own later kit with callers 0088b7a0 0088bac0 0088bcb0, header CAIStateGroupBase.h (ED3).
0076d850 = std::find over the const_iterator (0076d760 landed that way), RS5 gave find_0076d850. 00982db0: shared header engine/CThingFilter_IsCreatureType.h exists, RS5's patch makes a local class.

## 16:00 kit E1_SHARED_1
24 rows (SHARED_1/rows.txt), all 24 compiled EQUAL. Inputs in SHARED_1 (edit.py, edits.patch, HAND, DESCRIPTIVE, MANIFEST_RELABEL, LABELS, inputs.py, README_draft.md with the markers COPIES, ENTRIES_LINE, CHECKS still to fill). Build: `run_kit.sh E1_SHARED_1 SHARED_1 "<subject>"`, log $L/run_S1.log.
README claim to verify: GetDataType slot 3, tables' candidates. 0072a430 (non-const GetPointType<ScriptedSpline>) = later kit, needs ED3's header. 00850780 is free: CLAIM_REQUEST.txt + main.
Still to run: tests, redef.py, overlap.py after fetch, pk_all, vtgate2, orphscan, calltargets, slot_name_check.

## Rule from main (16:1x): wide text is `unsigned short`, mangled `G`, never `_W` (EXTRA_RULES.md, last entry)
Read every PDB name with `_W` as `G`. RS6 0x00401490 = ?GFStringsAreEqual@@YI_NPBG0@Z, not the PB_W form.

## Kit 2 in preparation: E1_OWNDTOR_1 (DTOR_1/)
37 rows (rows.txt): 35 constructors whose deleting destructor called the base's destructor, plus 00458a33 and 00458a4f (??1CGlobalDef@@UAE@XZ, implicit, equal over engine/CGlobalDef.h with the new opt-in FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT; both rows free: claim request).
edit.py [ROOT] makes the edits; trial tree $L/tree2. cop.py ADDR OBJ checks every copy and table of an object against retail.
004e48a7 left out: 0x004E3C6E is ??1CTCContainer@@UAE@XZ (equal over the header chain; FableWin tc_register.obj 808), RS5's ~CTCSearchableContainer and RS6's DestroyMembers@CObject_004e3c6e are wrong. Cluster 004e3c6e 004e48da 0074fe30 004e48a7 waits for ED3's CTCContainerRewardHero.h ($L/NEEDS.txt); trial sources $L/dt2.

## 16:17
- 0x00458A4F is B's (K1_21): CGlobalDef's three rows left kit 2 (trial texts in CGLOBALDEF/, finding for main). Kit 2 = 34 rows, no header; DTOR_1/ has KIT, MODEL, HAND (empty), edits.patch, README_draft. Build: `run_kit2.sh E1_OWNDTOR_1 DTOR_1 "<subject>"` (knows MODEL.tsv). Census fill first; both kits wait for each other in the one worktree.
- Kit 1: first build stopped at HDR_GATE LEAF_MISMATCH: HAND lines for rows whose self_symbols name is in the object push out prep's own self pair. mkin.py leaves them out now. Rebuild running since 16:14, log $L/run_S1.log.
