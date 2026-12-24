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
- E1_CLEAR_1: 57 rows. Out: 006daec0 00801570 008015b0 (copy of the tree's clear differs from its size home, no landed emitter; asked main for an exception). PKD.tsv for 00674790 0067b160 0067b2e0. HAND has self lines for the 19 upper rows (container names). 4 jump copies, unused; landing needs order_link.py --write with 7 pairs (in the message to main and README). rb.py prints why rows went back.
- main: 006daec0 00801570 008015b0 may land with a harmless-copy proof (coordinator/kit/harmless_copy.py on FullDecomp; respell_batch build --harmless DIR; DIFFCOPY_REF.tsv line, DIFFCOPY_OK.txt proof line [emulator runs 51 vs 41 bytes, every block, deliberate mistakes, ordered trees], hash by `harmless_copy.py hash SYMBOL OBJ`, README line "Cures tried for 0x<ROW> 0x<HOME>: ..." with the force-inline trial). Home first in link_order.txt: send pairs to main. Bring them in E1_TYPED_1 (or a small kit), not in E1_CLEAR_1. The seven link-order pairs of E1_CLEAR_1 are written by main. Merge origin before the next build.
- harmless proofs for the three rows measured (keep/ED1/HARMLESS/NOTES.txt); hash and DIFFCOPY lines still to write, for E1_TYPED_1
- E1_CLEAR_1 build ok 57 rows; strict 56/57: 006096e0 RELOC_SECOND_TARGET only because strict.sh reads HEAD's bindings (names swap 006166e0/00615250); repeat that row with the kit's tables, say so in README
- 18:12 worktree at b9b76ba406; fixmoves.py drops lines without a class change; finish.sh now runs tabs.sh (kit tables) before strict; E1_CLEAR_1 checks run again: log $L/run_C2.log
- E1_CLEAR_1: strict 57/57 (kit tables), pre-check PASS, kit tests 57/57, call targets 633/0. Three landed rows use a differing copy (005ad305 00524290 00cbfb7d): DIFFCOPY_REF/OK written by CLEAR_1/diffcopy.py (run it on the kit folder after every build). ship.sh stops at 6b (304 definers, 290 identical): needs main's review (SHIP_DIFFCOPY_OK). post.sh = late checks; log $L/post_C1.log. Tell main: builder's --pk-debt T3 line lacks "emitted by N row(s): addr", needed when the home is a kit row.
- E1_RTREE_1 landed (7af5895285).
- 0073d860 (~CModeStandBase, mine): ED2's ready edit in keep/ED1/FROM_ED2/ED1_0073d860.patch, name ??1CModeStandBase@@UAE@XZ (Ego_r, FableWin). Take it into E1_TYPED_1 or later, not E1_CLEAR_1; check callers' spelling (hand lines, retired.py).
- tool patch for main: keep/ED1/T3_EMITTER.patch (respell_batch T3 line names the emitting row; test P6 fails before, passes after)
- E1_CLEAR_1 (57) complete 18:40, handed over to main; next E1_TYPED_1 (45 rows incl. 3 harmless clears, CGlobalDef 3, 0073d860)
- E1_CLEAR_1 reviewed and QUEUED by main; T3_EMITTER.patch applied. E1_TYPED_1 trial: 31/45 equal, errors: six CIntelligentPointer ctors (task classes incomplete), 007832b0/007837c0 (CQuestManager::CBoast), log $L/try_E1_TYPED_1.log
- E1_TYPED_1: trial 45/45 equal, order right for the three clear pairs, cures measured (HARMLESS/cures.py), harmless/ + proofs.py, README filled except HOMES TESTS CHECKS; build running (go5.sh, log run_T1.log, 45 rows)
- 00c46c40 and 00c46c60 belong to account B now: NEVER in my kits (with 005359a0 0057ae53 of B, 00741db0 008ddfb0 008e1580 of ED2).
- E1_TYPED_1: 46 rows (00784180 taken: unclaimed, thin on 007837c0; tell main). First build took 37 of 45; causes fixed: pragma s behind the six pointer constructors, INCREMENT_SIZE_BODY in 007832b0, 0073d860 over the shared classes, implicit ~CTCBoastingCrowdControl (header opt-in). After every trial.sh: append TYPED_1/HAND_SELF.tsv to HAND.tsv.
- 00b29720 and 00b36ce0 go to account C: never in my kits again (NEVER.txt)
- plan after TABDTOR_1: 210 'pointer tables' rows; ~190 have RS3 full texts (research/RS3/rows/<file>, compile-proven, unchanged since snapshot); 71 need no other list (42 clean, 29 'copy differs' = ??_G copy in speed form: pragma s behind the function as in E1_TYPED_1). Then + RS2 R_ACTION (31), RS6 HU/HR/G032 hand.
- ED3's class table rows are B's now (editors/ROWS_TABLES_B.tsv). Headers CTCContainerRewardHero.h (004e3c6e) and the AI state header (008fcf30 008fcf50) come from B, later: rows that need them go to the end of my list.
- E1_TYPED_1 built with 40 rows (89 with the includers of the two headers); the six CIntelligentPointer constructors moved to PTR_1 (SIX.txt, six/, cures/). Checks running (run_T1.log); after END: diffcopy lines come from --harmless; run post.sh E1_TYPED_1 TYPED_1 "<subject>".
- later: 00454ad1 (own name still ?map@map_T_00454ad1@std@@; true type map<long,CCharString>, seen from CGlobalDef's constructor): find owner, respell.
- engine/CGameCameraManager.h: account C until its kit with 00699090 landed; do not edit it
- E1_TYPED_1 second build (19:35): 46 rows again incl. the six pointer constructors (harmless proofs, cures measured), 9 new real tests (tests.py, tb.py runs a test on the row's object), EXTRA_MOVES.tsv. Finding for main: 004ad960 = ??1CBulletTimeManager@@QAE@XZ (FableWin world.obj), in no list.
- RULE from main: if a kit of mine lands between pre-check and hand-over and touches callers of the same trees, repeat the tracker part of the pre-check on current FullDecomp before handing over (E1_CLEAR_1 had 21 moves instead of 19; main fixed it and queued it again).
- E1_TYPED_1 built (46 rows, strict 97/97), pre-check at a8de2ac006 stopped only on 0065e37e standin->agree_unverified (added to EXTRA_MOVES); finish.sh repeated on 02b1acd3ae, log lanes/ED1/fin_T1.log. New finding for TABDTOR_1: 0077ee70 = ??1CTCHeroCentre@@UAE@XZ, 00781ce0 = ??1CTCFlammable@@UAE@XZ (+ ??_G 0077ee50, 00781cc0; 007817b0 __destroy_aux<CFirePoint*>) by hand.
- E1_TYPED_1 waits for main (asked 19:55): 007837c0 is B's (ROWS_TABLES_B part 11); 007f2dc0 B: one-line cure FABLE_RETAIL_STLP_SORT_FASTCALL. TO DO at the rebuild: take 0073d860 OUT (clash with B's 008db030/0e0/190), add mapcopies.py rows 0076c750 00767da0 (MODEL.tsv), DIFFCOPY line for 004e62ca's jump copy of map::clear 008015b0.
- TABDTOR_1: units.py = CTCHeroCentre / CTCFlammable units (0077d470 0077ee70 0077ee50 / 00780820 00781ce0 00781cc0), not compiled yet.
- ANSWER from main: 007837c0 stays in E1_TYPED_1 (A's claim again, pushed). 007f2dc0: NOT yet, wait for main's answer from B; kit must work with or without it. 0073d860 + 008db030/0e0/190: asked, later small kit if B releases. 00784180 0076c750 00767da0 004ad960 claimed for me; 004ad960 into a later kit with evidence + look who calls it as a tree destructor. Compare OUTSIDE copies of every new name and take rows that behave differently into the kit. TABDTOR_1: check each row's claim against all three branches first (class tables are B's).
- ANSWER 2 from main: 007f2dc0 #define goes INTO E1_TYPED_1 with 0076c750 00767da0; rebuild once on current FullDecomp, tracker again, hand over. Then a small kit: 0073d860 + 008db030 008db0e0 008db190 (declare ~CModeStandBase; they also emit ??_GCAnimFilterBase, home 0041cce4: equal is good, else leave as HEAD). E1_TYPED_1 before E1_TABDTOR_1.
- TABDTOR_1: unit 0077d470 makes cl.exe hang (90 s limit); look at the cause later (h.cpp in lane).
- E1_TYPED_1 third build started 20:00 on 40ef66deea (48 rows, trial 48/48 EQUAL): log run_T1.log; hand over with post.sh, tracker again. Tell main: order pair 008015b0:004e62ca wrong; claims 0077ee70 00781ce0 wanted for TABDTOR_1; 0076c000/0076c1a0 (std::sort, stand-in names) still open.
- MODES kit (E1_MODESTAND_1: 0073d860 008db030 008db0e0 008db190): take RS3 rows/ texts (F_CAnimFilterBase, proven), then CModeStandBase from engine/CModeStandBase.h as in TYPED_1/0073d860.cpp (declares the destructor), CCharString from fable_string.h (RS4 COPY_HAND: GetAsCharArray, ~CModeBase, ??_GCModeBase copies).
- cl.exe hang = #error; bash $KEEP/pp.sh FILE shows it (gcc preprocessor, no compile). TABDTOR_1/units.py repaired (FABLE_RETAIL_DEF_CLASS_BASE).
- 01221980 and 01221b20 belong to account C (C_ATEXIT_1); in NEVER.txt. E1_TYPED_1 third build: 97 rows proven, 0 left, 9 harmless copies accepted; checks running.
- E1_CLEAR_1 LANDED (7936e3b621). B_SHARED_1 (77 rows) lands soon: compare its names with E1_TYPED_1 (agents/B/kits/B_SHARED_1), then tracker again on the new base.
- E1_TYPED_1: all checks passed at 40ef66deea (20:25); late.sh repeats them on the base with E1_CLEAR_1 and B_SHARED_1, log late_T1.log; then README markers and hand-over.
- RULE: RS4's 'same' is never evidence (its emulator may reach 2 of 13 blocks); use research/RS4/tools/const_diff.py, offset_sets.py and emu_valid with full blocks. E1_TYPED_1 move 00824830 added; pre-check again on 172bbebab7 (late_T1.log).
- E1_TYPED_1 HANDED OVER 20:52 (all checks at 172bbebab7). Asked: order pair 008015b0:004e62ca, claims 0077ee70 00781ce0. NOW: MODES_1 (E1_MODESTAND_1), then TABDTOR_1.
- E1_TYPED_1 QUEUED by main: do NOT touch $KITS/E1_TYPED_1 until landed. 0077ee70 00781ce0 claimed for me. TABDTOR_1 on plain origin; split above ~80 rows. MODES_1 kit E1_MODESTAND_1 being built (run_M1.log).
- E1_MODESTAND_1 HANDED OVER 20:58. mkbook.py makes NOHOME_BOOK from the run log; tdoc.py / gdt.py compare ??_G / ??1 with retail. NOW: TABDTOR_1 trial compile.
- TABDTOR_1: units 6/6 EQUAL and GATE2 OK (units.py final); trial of the 64 rows in lanes/ED1/tabd.log.
- TABDTOR_1: clones.py puts 14 CCombatActionBase rows on the full switch set (GATE2 OK, EQUAL). Left: 004db399 base CTCDriverBase, 007a71b0 shared pointer; slot rows with wrong landed names 008b8900 004d959d 007b7a70 0073b110 0073b120 004db03c 007710f0 00813100 00812e20 00812eb0 (claims?).
- GROUP_1 (later): 00812e20 00812eb0 00813100 00813860 008138a0 (all free): parameter is const CThingAICreature* (both PDBs); do them over engine/CTCCreatureGroup.h / CTCCreatureGroupTag.h with the real std::map, tests exist; callers 009347b0 00934120.
- THIN_1/: edit.py (52 thin rows, RS5 variables), homes.txt; catalogue flags differ for 00b7c510 (needs /d2inlT128) and 00c96800 (needs /Gr): CATALOG_EDITS. Homes 00839940 (B), 00b4ac10, 00b70230 (C) are claimed by others (only included). TABDTOR_1 build started 21:11, log run_TAB.log.
- main 21:2x: E1_TYPED_1 landed (0ea573a3cd); E1_MODESTAND_1 being checked; take both under E1_TABDTOR_1 before its last tracker run (late.sh).
- THIN_1: gen.py writes kit inputs (53 rows incl. 005eb3a0 leaf line); still: trial compile, README, build. GROUP_1/edit.py: six rows over shared headers, not compiled yet. E1_TABDTOR_1: late run log late_TAB.log, then README CHECKS and hand over.
- 21:3x TABDTOR_1 split: gate refuses less-wrong tables; 58 rows stay (rebuild started), 10 in TABDTOR_2 (edits.patch, NOHOME_BOOK.tsv): need right names of 004d959d 0073b110 0073b120 007b7a70 004db03c 007710f0 008b8900 (B), 008f55f0 00923fd0 00924040 00924260 009242d0 (free, claim), group rows (GROUP_1).
- main 21:4x: 12 rows claimed for me (005eb3a0 008f55f0 00812e20 00812eb0 00812f70 00813100 00813860 008138a0 00923fd0 00924040 00924260 009242d0). B is asked for the 7 slot rows. Order: TABDTOR_1, THIN_1, then TABDTOR_2 (names.py) + GROUP_1.
- 21:5x RS6/rs6.py (pick/edit/kit): RS6 groups G001.. with their ready patches, only rows in no other list. CALLS_1 picked (73 rows of G001+G002; kit and HAND written), needs edit+trial+README.
- CALLS_2 (G003,G004: 85 rows), CALLS_3 (G005-7: 90, 6 left) picked. G008-G012 wait for owner question 2, G013-16 for question 3 of RS6.
- owner rule 21:41: USED differing copies must be fixed unless Fable.exe has that form. TABDTOR_1: used ??_G pointer-template copies in 004de700 (home 0048a4f0 30b, copy 28b), 008e8c50 00957210 009572a0 (home 004d6915 28b, copy 30b): try to cure, then rebuild.
- 21:5x all four used copies cured (fixes.py, edits.patch); rebuild run_TAB3.log (ends with BUILDDONE), then remove the labels_kits file, post.sh, README CHECKS, hand over. The safety check refuses rm inside a bash -c script: keep removals out of it.
- next after CALLS: DTOR_2 = RS5 'own destructors' of 24 Def/other rows (00454d9e .. 006e7630).
- DTOR_2/edit.py ready (23 rows, RS3 F_CIVCountedPointeeBase texts + RS5 line), not compiled.
- 22:05 E1_TABDTOR_1 handed over (58 rows, base 70cc95cc39). Next: THIN_1 trial + build.
- 22:15 THIN_1: 53 EQUAL, HAND 12 lines, build started (run_THIN.log)
- 22:25 THIN_1 = 44 rows (build run_THIN2.log), nine rows in THIN_2 (units need cures: NEQ copies; 009582d0 LowerBound const)
- THIN_2 units: all five NEQ copies really differ (other flags/shape); postponed to the end of the list
- 22:35 THIN_1 = 39 rows, SELF_MULTI_OK (14 _$E lines, precedent B_ATEXIT_1), build run_THIN4.log; THIN_2 = 14 rows
- E1_TABDTOR_1 queued (4252e19b24): leave its folder. 00d167c0 00d16bb0 -> C; 00c2ed90 00c2edf0 00c3b7a0 -> B (in NEVER.txt)
- 007560c0 007563e0 00756d00 are MINE now (B_CALLERNAMES_4 landed 76d56c9364; read at new HEAD), into a next kit. TABDTOR_2 waits for C (B winds down); hold nothing for it.
- 22:42 E1_THIN_1 all checks done (39 rows, base 316196c4a2); hand over after the unit-file check.
- 22:47 E1_THIN_1 handed over. Now CALLS_1 trial (trial_C1.log).
- E1_THIN_1 accepted and queued. RULE from main: name every strong->pick-any change in HOME_CHANGE.tsv too (not only README).
- 22:44 CALLS_1 = 76 rows (73 + 007560c0 007563e0 00756d00); order: edit, trial, bycode.py, doc.py, CALLS_1/author.py; build run_C1.log
- ASK main with CALLS_1 hand-over: RS6 owner questions 2 (quick forms, G008-G012, ~240 of my rows) and 3 (address-made landed names, G013-G016)
- 00756d00 (first C, B_SHAPES_1) and 00e00660 (C) out, in NEVER. PAIR_756/ = 007560c0 007563e0 + ready edit of 00756d00: lands only together with or after the caller. CALLS_1 back to 73 rows, build run_C1b.log
- PLAN LINK_1: RS5 link-only/retail dtor/deleting dtor rows with no other list's edit (~40); rows with RS6 HU/G023 second edits: take ??_G of the class whose ~ they call, not a generated name; 00c45210.. CVtable vs CTypedListBase = RS6 question 4
- PAIR_756: all three rows are C's for good (with my edit). LINK_1/rows.txt = 35 rows chosen, edit.py still to write (keep HEAD's comments, rename only code + Leaf; 0065e935 over the shared CCountedPointer.h).
- LINK_1 = 32 rows; 009e23a0, 0040ec50 (called in Fable.exe under the name they have, only home), 004133a0 stay as they are: RS5's lines wrong/not needed. To do: same-code check with real sizes after the compile
- LINK_1: 005b157d = ??_G of pair<CComponent* const, pair<CWideString,long>> (bound by caller 005b1e23): give that name; 0044ac20 (0054f6ac) and 00a96ae0 (00a97ddb, 00a9829e) are referenced in Fable.exe: check the callers' names in compiled objects before renaming; 00c45070 needs caller 00c45080 (mine, RS6 HU) in the kit
- 00a96ae0 = std::vector<C3DIndexedBoneWeight>::erase(first,last): callers 00a97dc0/00a98280 (unlanded resize) call it and _M_fill_insert 00a97180 on the same this
- LINK_1: edit.py + author.py + fix/ ready (31 rows; order: edit, git diff, author.py ., trial, real-size same-code check, README)
- CALLS_1 third build run_C1c.log (004ab210 shared header, 004644fa test, full Leaf lines by bycode.py --leaf). For CALLS_2/3: edit, pin.sh, trial, bycode --leaf, git diff src include tests, doc.py
- CALLS_1: pre-check, kit tests, targets pass; ship STOP on new local models (00c52980 00637ae0 004bb140 004bae90 00472e83 008685a0): curing over shared headers. Same check for CALLS_2/3 BEFORE the build.
- CALLS_1 build 4 run_C1e.log (local models cured; 00472e83, 00c52980 need SHIP_LOCALMODEL_OK=1). localmodels.sh = the ship test before a build. fixmoves.py takes tracker findings over: after a stop run fixmoves + finish_pre.sh
- WRONG LANDED NAMES found by modck.py (RS6 would hand them to callers): 005bc746 = CItem::IsQuestPersistentFlagSet, 004afdb0 (CQuestManager), 008b0600 (CCombatSequenceBase), 007f6150 (CTCTargetingAI): rename the rows, 005bc746 in CALLS_1, others in CALLS_2
- CALLS_1 build 5 run_C1f.log (74 rows, 005bc746 renamed). Tools: modck.py KEEPFOLDER (names out of place), nb.py, dz.py, samecode.py, copyall.py, testnames.py. 007ea280 IsActiveThreadTerminating(S*) is propagated too (caller 006a84f0 CTCTargeted::IsTargetable)
- modck.py over all RS6 lines: $L/modck_all.txt (keep/ALLRS6): many deleting destructors call made-up ??1 names; use before each calls kit
- CALLS_1 handed over 2026-12-24 (built at 8aaf7de441). NEXT: CALLS_2: checkout, rs6.py edit CALLS_2 ., CALLS_2/edit2.py ., pin.sh, trial.sh, bycode.py --leaf, localmodels.sh, testnames.py, git diff, doc.py, build.sh
- main 24.12.: take 5 lines out of CALLS_1 (homes with wrong signature), rebuild, resend; homes with PDB signature + ALL callers = kit E1_SIG_1 after CALLS_3 together with POINTER_REFERENCE.tsv (send main the row list first; 0081fec0+0063a420 go to C); run $S/lfc/pdb_sig_check.py HAND.tsv and modck.py on every RS6 group. Q2: body into the named member, no __forceinline shell (after SIG_1). Q3: name the row first, then callers.
- CALLS_1 build 6 run_C1g.log (69 rows). CALLS_2 81 rows, patch + docs done, trial ok: build next (needs README sentence on 3 homes renamed + 9 short tables). Tools vtq.sh (tables before build), selfck.py. SIG_1 folder collects rows of homes with wrong signature
- users.py ADDR: landed users of a home with their spelling (census cache)
- main 24.12. on SIG kits: list checked, free rows claimed for me (also 007a7bf0, 00830dd0 from ED2). First kit after CALLS_1/2: homes with no C row, max 80. Leave out until C answers: 0047cf3f 007bf460 004dc991 005ec8a0+007d09c0 00a2e5b0 00aed2f0 00b94d30 008ccbd0 00693b30 00857f30 (each home with ALL callers). 00857f30's header CCombatActionBase.h is C's: do not edit. Drop 00ac3e00+00a91640 (C_CLOTHREF_1). CMap group 0081fcc0 00820080 0081fec0 0063a420 0063a660 0063a850 is C's.
NOW: 2026-12-24 00:27: CALLS_1 build 6 (69 rows) handed over. CALLS_2 building ($L/run_C2.log). SIG_1/edit.py (56 rows, constructors) and SIG_2/edit.py (45 rows, functions) written, not compiled. Tools: refparam.py (pointer to reference), allocrow.py (factory rows to CLASS::Alloc), mksig.py (KIT/LABELS tables after bycode.py). Label artefacts are named _2026-12-24 now (remove after a pre-check).
Order: CALLS_2 -> SIG_1 -> SIG_2 -> CALLS_3 (after CALLS_1 landed) -> LINK_1+DTOR_2.

## 00:43 2026-12-24
- CALLS_1 landed (1b2d608bd8). CALLS_2: first build 77/81 strict (four linked tests named the old own or callee name) and 2 residual binders (0070a3e0, 00704790: callers already spell the new name, RESIDUAL_OK.tsv). Tests corrected, rebuild at 671eea5b2a, log /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED1/run_C2.log.
- New tools: rowtest.sh ADDR.. (compiles and runs the tests on the worktree's texts), sigrun.sh, sigdoc.py, own.py, ownkit.py, owntry.py, g8.py. testnames.py wants KEEP exported.
- Ready, not compiled: SIG_1 (56 constructors), SIG_4 (0x00857F30, 70 rows, goes first or second), SIG_2 (53, with the CMap group), SIG_3 (49), OWN_1 (77), OWN_2 (61, after SIG_2), CALLS_3 (84).
- C lends rows: list in the message of 23:5x; they go back when the kits land.
- main: 00706950 moved to ED2 (E2_GETDEF_1, with 007066A0); it was in no kit of mine; in NEVER.txt.

## 01:12 2026-12-24
- CALLS_2: 81-row kit passed all checks at 671eea5b2a except two new-self clashes (0065d8d0 against the differing copy in 00659800; 007ea2d0 defined strongly in 007ea580's own source). Both rows taken out: 79 rows, rebuild at 68ca9fbfc9 (run_C2.log), then finish_pre + post (late_C2.log), copyall, README CHECKS, hand over.
- Later: 007ea2d0 becomes a thin row of 007ea580 (same unit); 0065d8d0 with a cure of 00659800 (both rows on no list, unclaimed).
- newdef.sh FOLDER [KIT]: run it before every build: landed objects outside the kit that define a new own name (the clash check, early).
- Ready, not compiled: CALLS_4 (62), CALLS_5 (43), SETPTR_1 (21, after CALLS_2 landed) + PTR_2 (19), CCPY_1 (48), PTR_1 (65). Tools: claimq.sh ROWS, inpdb.py FOLDER, who.py ADDR, edits.py ADDR.
- 01:45 main: order CALLS_2, CALLS_3, TABDTOR_2 (C_TCHOMES_1 landed 3a94ee5e42), then the SIG kits. New later kits: DEL_1/DEL_2 (thin rows for deleting destructors and retail destructors, thintest.py), DEL_3 (constructor + thin deleting destructor + homes; edit.py).
- 02:10 E1_CALLS_2 (79) handed over and queued (SHIP_LOCALMODEL_OK=1). main: (a) a row whose own name changes gets its header comment changed too; 0x007A5420 (now CTCForcePushPower::CancelMove) still has the old comment and an unused CBaseObject: next kit that touches the file. (b) run step 7b (owner link) on kits in which a row defines a template or inline function strongly. (c) C researches what is left (agents/C/plans/R2/PLAN.tsv, in parts); rows of my kit folders count as mine.
- CALLS_3: edits in the worktree, trial running (trial_C3.log), then bycode.py --leaf, rowtest.sh, copyck.
- 02:14 main: E1_THIN_3 (27 rows) after CALLS_3; six dtor homes claimed for me; the eleven constructor rows of DEL_3 are C's: no kit until main says so. Before declaring a dtor in a constructor row: tpi_flags.py; if both PDBs flag it compiler-generated, the implicit form comes first.
- 02:20 main: run $S/lfc/ownlink.sh (step 7b, ED2's) on every kit from E1_CALLS_3 on, before the hand-over.
- 02:22 main: C says yes, the eleven constructor rows of DEL_3 are mine, WITH RS2's full table text. Order now: CALLS_3, THIN_3, DEL_3 kit, TABDTOR_2, SIG kits.
- 02:30 DEL_3: both PDBs flag all 11 destructors COMPGEN: use the implicit form with the real members (then the ??1 home can also be a thin row of the constructor); declared form only where the implicit copy differs from the home (homes of the size modules 004ddf6f). tpi_flags: export FABLE_PDB_DIR="$S/pdb/debug tlc".
- 02:21 E1_CALLS_3 build running on fae5649fe3 (log $L/run_C3.log). DEL_3: implicit forms written (imp_forms.py, pairs.txt mode implicit; 00684420 and 007fec60 keep the declared form), not compiled. THIN_3: README_draft written (OTHERS to fill).
- 02:36 CALLS_3: first build stopped (funclet row 01215560 needed its own HAND line); added, rebuilding.
- 08:35 woken by main (one editor allowed); RESUME.md read; CALLS_3 rebuilding on 9faf613ab9
- 08:56 CALLS_3: 0073da50 dropped (landed meanwhile), 00753930 added; EXPECTED_MOVES.tsv by hand; third build running. THIN_3 candidate more: 00c45030 = ??_GCPKVoiceHandle@@QAEPAXI@Z of unit 00c44d30.
- 08:58 DEL_3: all 11 (+007ddf90) constructors compile EQUAL with the implicit destructor except 007fec60 (its implicit copy is 51 bytes, home 004ddf6f 47, size module: declared form stays); six homes are thin rows of the constructors now. Trials run in the scratch copy $L/ov (ov.env, ovnew.sh, ov/*.sh).
- 09:12 CALLS_3 built; EXTRA_TABLE/RESIDUAL_OK for the GetMeshBank line; finish_pre running (run_C3b.log), then post2.sh, copyall.py, ownlink.sh, README CHECKS. DEL_3 trial: 30/30 EQUAL, all class tables OK.
- 09:22 CALLS_3: pkgate (stricter) and strong-definition check stopped; out: 00783850 (own differing copies of 00783020 00783090 00783110, whose homes are named CThingSearchToolsMethods), 006a4df0+008445a0 and 0070c0d0+00753930 (home strong, pick-any copies in 00854dd0 / 0070d940 0070e2a0 0070e520 0070fe30; both PDBs: own object only -> unit or MAY list). 79 rows + funclet; rebuilding.
- DEL_3 = kit E1_CTORDTOR_1: inputs whole (edits.patch, KIT/HAND/MODEL/LABELS, README_draft); needs from main: MAY list for ~ 0066c2f0 006ca760 007b2720 009005ec 0090190f 00903456 (compiler-generated in both PDBs, implicit form, no store of a class table).
- 09:26 main: six homes are on the MAY list (merge before building E1_CTORDTOR_1). README must show: class proof per address (table slot 0 -> deleting dtor -> address), member offsets against Fable.exe, copies of each ??_G in other landed rows equal or cured, 007fec60 51 against 47 and what was tried. CALLS_3: the five rows into LEFT.tsv with the reason, hand-over says what step 5 found; copies whose home is not in my kits go to C through main.
- 09:36 THIN_3: 24 rows (out 0065d8d0 00428d39 0042d191 007cbc20), README_draft/HOME_CHANGE ready; asked main for MAY 004ad960 00550800; next: rowtest, newdef, copyobj, strongt then build after CALLS_3.
- 09:38 main: MAY list has 004ad960 00550800 (merge first). README THIN_3: 004ad960 show caller+member of owner, and the map's own dtor name; 00550800 cite 0x004C2F50 only (009FC5C0 is a constructor).
- 09:47 THIN_3: tests of 00512890/005142e0 linked anew (unit 006ddb80), patch 26 files; ready to build after CALLS_3.
- 09:41 CALLS_3 HANDED OVER (needs SHIP_LOCALMODEL_OK=1). THIN_3 build starts.
- 09:43 main: E1_CALLS_3 QUEUED (7009d06593). 00783850 00783020 00783090 00783110 = C's. INLINE kit (after THIN_3, DEL_3): 0070c0d0/006a4df0 homes stay strong; look in Fable.exe whether 0070d940 0070e2a0 0070e520 0070fe30 / 00854dd0 call the home (then header opt-in declaration only) or inline (then one unit); with callers 00753930 008445a0.
- Sound range 00C00000-00C8FFFF is C's since 09:37 (+ libpk/CItem.h, libpk/CSoundEventManager.h, engine/CString.h): no rows there; name left-out ones in the hand-over. THIN_3: 00c45030 00c55660 out.
- GOTCHA own tool: ov/rebuild/tests was a link into wt_gen; ovnew.sh makes it real now.
