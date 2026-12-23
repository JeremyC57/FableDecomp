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
- clear() pairs (typed names, tools twins.py nm.py, TYPED_1/twins.txt): main's rule corrected 2026-12-23 (EXTRA_RULES, LF21): in ONE unit lower = _Rb_tree::clear, higher = map/set::clear. RS5 has it reversed (its "21 of 24" are the landed pairs B corrects now). So swap RS5's names for 0047c880/0047cae0, 00528340/00528b40, 0052de50/0052dfd0, 00783d90/00783e20, 007ace20/007adaf0 (caller 007ae3d0 TransferMap must then call map::clear).
  RS5 right (map/set::clear), because the twin in the other unit is called by ~_Rb_tree: 0067b160 0067b2e0 006daec0 00801570 008015b0; 0082f310 set (twin 00824e40 landed tree). Lone: 004c3620 004c4cd0 0056dfe0 00630b20 00674790 006f4cc0 tree. 00638e50 has a twin 004ab570 (generated name, other unit).
- CIntelligentPointer rows (6): use engine/CIntelligentPointer.h FABLE_RETAIL_CINTELLIGENTPOINTER + _CONVERT_MUTABLE, not RS5's local classes.
- 17:0x kit 2 E1_OWNDTOR_1 sent to main. Now: kit 3 trial compile. Asked claim 007ae3d0.
- main: E1_OWNDTOR_1 reviewed and queued. 007ae3d0 is B's claim (B6): keep 007adaf0 / 007ace20 out until main answers. NO swapped clear() pairs shipped before main's answer (B may have corrected some). Before every pre-check: worktree at origin/FullDecomp (pk_all.py sees Leaf-line homes now, fewer NOHOME_BOOK lines needed). New tools: coordinator/kit/obj_homes.py HOME:PLACE, coordinator/order_link.py HOME:COPY.
- Kit 3: all 36 rows EQUAL (trial compile 17:0x). 004ae3b0: trying inline map ctor in the helper.
- main (17:2x): the clear() pairs are mine incl. 007ae3d0 with 007adaf0/007ace20. B's plan: origin/FullDecomp agents/B/plans/O2_CLEARA (README.md, src/<addr>.cpp 42 rows, O2_CLEARA_lines.tsv, CLEAR_ORDER.md). Kit E1_CLEAR_1 after E1_RTREE_1: both rows of a pair in one kit; leave out 00756d00 and pair 007560c0/007563e0 (B_CALLERNAMES_4); 004cff70/008ac500 right at HEAD; 009aace0/009ef320 stays. Compare B's texts with today's landed files.
- 004ab570 claimed for me (E1_CLEAR_1: _Rb_tree<long>::clear). 0043027a is B's, main asks: keep it out unless main says so. E1_CLEAR_1 README needs: table of all clear() bodies (allclears.txt), one line each for the 5 single trees, RS5 REPORT.md correction (0x00674790 map, 0x00638E50 set, five pairs reversed) as a docs patch in the kit.
- 17:3x kit 3 rebuilt: the 17 container destructors ARE in FableWin.pdb (no descriptive line), only the 17 ~_Rb_tree are descriptive. Always check new names against fablewin/egor_obj_functions.tsv. EXPECTED_MOVES now from the builder + fixmoves.py.
- 0043027a is mine now (E1_CLEAR_1). main asks: bind 0043020a by its landed _M_erase name in 0043027a and 00674790; check the other rows for invented callee names; list in README every map::clear copy that is a 5-byte jump (example 00869900 in 0046190a) and check the order with coordinator/order_link.py HOME:COPY.
- 00741db0 and 008ddfb0 are ED2's with all entries (main): never in my kits.
- E1_CLEAR_1 is 60 rows now: 0047c880 0047cae0 0056dfe0 00783d90 00783e20 moved to E1_TYPED_1, because their _M_erase rows (0047c6a0 0056de50 00782fe0) do not carry the tree's name at HEAD. E1_TYPED_1 needs claims: 0047c6a0 0056de50 00782fe0, callers 0047ae50 007832b0 (007837c0 is mine).
- main claimed for me: 0047c6a0 0056de50 00782fe0 0047ae50 007832b0 (E1_TYPED_1, whole pairs). Search ALL callers of the three (retail calls + census).
- E1_TYPED_1 callers of the three _M_erase (Fable.exe + orphan cache): 0047c6a0: 0047ae50 0048d7c0 00607330 006096e0 already call the FULL name (no edit); 0047c880 0047cae0 0048d6e0 0048d770 mine. 0056de50: 0056dfe0 0056e450 0056e4e0 mine; 0056e4a0 already full. 00782fe0: 007832b0 and 007837c0 call ?_M_erase@CHeroCrowdMap@@ (edit both); 00783d90 00783e20 00783e60 00783ff0 mine.
- TYPED_1/callers/007832b0.cpp, 007837c0.cpp: drafts over engine/CTCBoastingCrowdControl.h, NOT compiled (007837c0 also closes RS2's table finding)
- E1_TYPED_1 destructor pairs (dt9.py): 004ae490 and 00569a80 (_M_erase of two pairs) also have stand-in names: claim needed; also lone clears 004ae550, 0056a290 (generated). All six: lower = ~_Rb_tree (callee before caller); ctor directly before the higher for 0048d770 0056a5c0 0056e4e0 005e30c0 006f5040 00783ff0, not for 004ad1d0 004ae710 00825f20.
- E1_RTREE_1: all gates pass, but orphan_run found 004c5da0 (~CTCGraphicAppearance, no editor's row) emitting ??1CRetailTree_erase004c2950/004c4490 inline: ORPHAN. Must be edited in the kit (std::map members); claim 004c5da0 asked. Old names of the kit = respelled.
- 004c5da0 claimed for me with its RS6 entries (E1_RTREE_1 = 37 rows). Main: search all sources for every retired CRetailTree_erase name of the 17 trees first; unclaimed rows: take them, report address at hand-over; claimed by B or C: take that tree out.
- 008f4480 (RS6 G004): bind 008ddfb0 as ??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@MMMM@Z (not PAVCThing), only after ED2's kit E2_MODES_1 has landed.
- retired.py KIT: names a kit retires, searched in all sources and cached objects. E1_RTREE_1: only 004c5da0 outside. Run it BEFORE each build.
- 17:4x fourth build of E1_RTREE_1 (38 rows: +004c5da0, +004c3550 = ~_List_base) running; 0x004C3E60 (~list, jmp) has no row
- E1_TYPED_1 = 7 destructor pairs (0048d6e0/0048d770 004ac4e0/004ad1d0 0056e450/0056e4e0 005e2980/005e30c0 006f4df0/006f5040 00783e60/00783ff0 00825830/00825f20) + 5 clears + 3 _M_erase + 2 callers + 8 CVectorMap + 6 CIntelligentPointer + 3 CGlobalDef = 41 rows.
- LATER kit (two trees with many users): 004ae490 (users 004ae550 004ae6c0 004ae710 004ae760 004ae7b0 004ae810) and 00569a80 (0056a290 0056a320 0056a5c0 005625f0 00562e10 00562ff0 00569df0). 004ae760 = probably ~CScriptConversationManager. No claims asked yet.
- TYPED_1: dtors.py (part_dt.json), companions.py (part_cp.json) written, run as 'dtors.py ROOT; companions.py ROOT' (ROOT=$L/tree7 for drafts); still to write: merge into edit.py/inputs, CGlobalDef, trial compile of everything
- RS6 G017/G018 (main, from B's kit B_IPTR_1): 00419365 calls ??1CNetworkClient@@UAE@XZ (00419352; NOT CRegisteredMusicEntry); 0041977d calls ??1CFrameRateSmoother@@UAE@XZ (00419764); 00455e90 and 0045c523 call ??1CSimVoice@@UAE@XZ (00455e59). Bind after B_IPTR_1 has landed.
- I ran restore.sh during a strict check once: result thrown away, strict repeated (run_R1b.log). restore.sh now refuses while run_kit.lock is held.
- 17:45 E1_RTREE_1 (38 rows) handed to main. E1_OWNDTOR_1 landed (68691ee1ac). Next: trial.sh CLEAR_1 E1_CLEAR_1, then build, jump copies + order_link.
- E1_RTREE_1 reviewed and queued. 0x004C3E60: leave (catalogue sweep). E1_CLEAR_1 README: list jump copies of map::clear with homes + order_link.py result; a USED copy needs a line in DIFFCOPY_REF.tsv (as E2_HOME_1).
- 17:48 E1_CLEAR_1: 60 of 60 rows equal in the trial; build runs (go4.sh, run_C1.log). trial.sh KEEPFOLDER KIT = trial compile + HAND without a first build.
- After TYPED_1: kit of RS5 'own destructors' (89 open; plan.py GROUP lists other lists per row): 64 have RS2 auto_row texts ($S/research/RS2/rows, HEAD unchanged since ef54e71a97); RS5 .dtor.diff merges on 38 of them, 26 (creature actions, shared header) need a look. 21 more with RS3 F_CIVCountedPointeeBase.
- TABDTOR_1/edit.py ROOT: 64 constructors (RS2 text + RS5 dtor patch; 20 use engine/CCombatActionBase.h from RS2), drafts in $L/tree8, not compiled.
- 008e1580 is ED2's (main): not in my kits; TABDTOR_1/skip.txt holds the rows given away (008e1580 00741db0 008ddfb0).
