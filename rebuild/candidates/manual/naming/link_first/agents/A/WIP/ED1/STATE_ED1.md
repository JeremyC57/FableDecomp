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

## Main, 16:2x: AT MOST ONE COMPILE JOB AT A TIME, with nice, until main says otherwise (machine is full). All checks stay.
- Kit 1 rebuilt with qualified destructor calls (no more ??_GCCharString copies); log $L/run_S1.log.
- Kit 3 in preparation: RTREE_1/ (52 rows: ~_Rb_tree / ~map / ~set, texts from RS5 rows/; precedent B_RTREEDTOR_1, ruling R-B1-2). Trial compile $L/t3.sh (log $L/t3.log), only when no build runs. Callers to follow (RS5 USES): 004ae3b0, 00756cc0, 00784180. Lists 00512890 / 005142e0 later (also RS6 G018; callers 0065b598 0065c36e 006d58f0 007bb630).

## Kit 3 RTREE_1, names checked with pairs.py (16:2x)
- Rule (ruling R-B1-2, B_RTREEDTOR_1): lower body = ~_Rb_tree, higher = the container's destructor, directly behind its constructor. Extra proof: 004ae3b0 (~CSkeletalMorphResourceManager, member is a map) calls the higher body 004ae200.
- In: 13 trees with exact callee and constructor; 00527950 and 007e8fe0 (constructor directly before, still CUnprovenContainer_); 00738eb0 and 00869bb0 with RS5's name CORRECTED to ??1?$multimap@ (constructors 00739a70, 00869ec0 are multimap; Ego_r CTCCombat +124). Model for multimap: B_RTREEDTOR_15 row 00ad6650.
- Later: 0047c6a0 004ae490 00569a80 0056de50 005e1f30 00782fe0 (the _M_erase row has no or another name: rename it in the same kit), 004aa650 006f4c20 00824830 (constructor not directly before).
- Callers in the kit, both free (claim request): 004ae3b0 00756cc0.
- main: row 0057ae53 (RS6 G002) belongs to account B with all its lines; never in my kits (as 005359a0).
- 16:4x kit 1 E1_SHARED_1 (23 rows, 004133a0 taken out) sent to main; ship dry stops at 3 local leaf models, main decides. Kit 2 build started.
- main accepted E1_SHARED_1 (queued). Claimed for me: 00850780, 004ae3b0, 00756cc0. No kit limit now, 40 to 80 rows per kit; one compile job at a time stays. Names by elimination: not used (candidates stay in README).
- NOTES FOR ED3: header for 004e3c6e cluster (CTCContainerRewardHero.h); CAIStateGroupBase header lines UpdateMain 008fcf30, ClearTerminateFlag 008fcf50; shared home for leaf classes CTCCameraPointFixedDolly / Track / FixedPoint / Scripted.
- 00458a4f (+00458994 00458a33): B is asked whether it lands them or gives them to me; trial texts CGLOBALDEF/ kept.
- Gate step 7d prints SELECTION_CHANGE lines: template members and ??_G only in README, other rows with their inline places.
- 00982db0 (kit 1): asked main for the MAY list, place 00986e30; waits for the answer.
- 00982db0: on the MAY list (place 00986e8a), queued kit stays. inline_places.py was rewritten: take origin/FullDecomp's version for later rows.
- 00458a4f, 00458994, 00458a33 are mine now (B released 00458a4f): land the three in one kit with the opt-in in engine/CGlobalDef.h. Implicit ~CGlobalDef only if `link_first/coordinator/tpi_flags.py '^CGlobalDef$' <pdb>` flags it compiler-generated and the other three conditions of the 2026-12-19 rule (EXTRA_RULES) hold; write the four into the README.
- Kit 2 E1_OWNDTOR_1: precheck pass, tests 34/34, pk_all stops: 33 ??_G copies without a booking (need NOHOME_BOOK.tsv?), ship dry: CByteArrayEnd CByteArrayRange local models in 00a5b710.
- CGlobalDef (for the next name kit): condition 1 holds: tpi_flags.py says ~CGlobalDef [COMPGEN] in Ego_r.pdb and FableWin.pdb (ctor too). Condition 4: definition_manager.obj in both, slot 0 of 0x01234C8C = 0x00458A33, which calls 0x00458A4F.
- Kit 2: 00a5b710 now uses engine/CCachedFile.h with opt-in FABLE_RETAIL_CCACHEDFILE_COPY_CTOR_INLINE (no local classes); 31 lines NOHOME_BOOK.tsv; rebuild at 48b3b91d21 running (log run_D1.log).
- Next kit after RTREE: typed names (grp.py 'typed names', 39 rows: clear() of trees, CVectorMap Sort/Update, CIntelligentPointer from task classes) + CGlobalDef 3 + remaining tree pairs. Leave 008fcf30 (ED3). clear pairs: map lower in 21 of 24, weak, say so.
