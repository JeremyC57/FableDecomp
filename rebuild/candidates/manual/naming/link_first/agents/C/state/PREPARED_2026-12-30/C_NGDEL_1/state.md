# C_NGDEL_1 (lane 2), PREPARE 29 Dec 04:07 to 04:55, CURE from 04:57 (block at the end)
Folder: lanes/CB2/r/C_NGDEL_1 (e/, et/, in.txt = all.txt, 69 rows), lanes/CB2/extra/C_NGDEL_1 (CATALOG_EDITS, ORACLE_EDITS, MANIFEST_RELABEL, HOME_CHANGE), swarm/state/C_NGDEL_1.work (outclash, newdef).
Rows: 63 deleting destructors and the implicit destructors 00a9c980, 00a9c9a0, 00a9d3f0 as thin rows, 3 constructors with code (007d09c0, 007d49e0, and since the cure 0072c6e0). One shared header changes since the cure (engine/CTCTavernGameCoinBase.h, diff in swarm/hdr/C_NGDEL_1).

## The form (for C_NGDEL_2)
1. Row file = 4 comment lines and one include, no code of its own, no `#pragma` before the include (it would change the state for templates):
   // CClass::`scalar deleting destructor'(unsigned int)
   // Leaf: ??_GCClass@@UAEPAXI@Z          (the whole symbol out of the .obj; namespace: ??_GCText@NUISystem@@UAEPAXI@Z)
   // Retail: Fable.exe (TLC, VC7.1) @ 0xADDRESS.
   // Unit: thin row of 0xCONSTRUCTOR: that file writes the class table and with it this function.
   #include "../src/compiled/XX/YY/<file of the constructor>.cpp"
2. The parent is the row of the class' constructor (it stores the class table). Same compiler flags as the parent (compare build_candidates.ps1).
   Not a destructor row (004e769f gets the table only by a factory function that is not in the game). Try the constructor's file first, always.
   Two rows of this kit differ from that:
   - 004e7683 (CTCLightningNode) includes the DESTRUCTOR's file 004e769f, whose CreateLightningNode (`new CTCLightningNode(owner)`, constructor with a pointer) is made up and landed long ago. The constructor's file 004e6d17 writes an equal ??_G too, but the ??1 that it calls has 35 bytes there and 64 in Fable.exe (local classes without the destructors of the definition pointer and the vector): a used wrong copy.
   - 007d2200 (CTCTavernGameCoinBase) includes the constructor of a DERIVED class, 007d09c0: the base class' own constructor is inline and has no row.
   00a9c980 is no deleting destructor: an implicit destructor out of the file of the constructor 00aa9e10, whose deleting destructor calls it.
   The parent's flags go into CATALOG_EDITS.tsv when the row has others (00a9bbe0 has /Gr).
   Run outclash and newdef (oc.sh) for every new parent: its object may hold a pick-any copy of a function whose home is a hand-written strong row (00a9d3f0 here). Cure: that home becomes a thin row too.
3. If the parent does not write ??_G: look for __declspec(novtable) or an incomplete class in it, and mend the parent (as 007d09c0). No class or `new` made up to get the table. A function that two parents write out (inline base constructor) goes once into the shared header behind a switch.
4. Read copychk.sh: the thin object brings all copies of the parent. USED and different = the row stays at HEAD (as 00749a50). Unused and different: cure it in the parent's file first (the parent joins the kit, name it to main). Read how the landed row of the copy's home gets its bytes: here one switch of that row, FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 in 0072c6e0, cured both copies. For a home built for size, `#pragma optimize("s", on)` at the END of the parent is the second try. PKD.tsv only when both fail.
5. Tests (the sentence about the unit comes from the parent's Leaf line; the word a test prints comes from build_candidates.ps1 or from the PassPattern lines of CATALOG_EDITS.tsv: give a line to every row whose old word names another class; mktests.py reads them from extra/C_NGDEL_1, change that path too): `mktests.py [ROW..]` in the kit folder writes et/ROW.cpp from e/ROW.obj: the calls (symbol, offset from ecx) are read from the object, all other externals share one stub that must stay uncalled, flags 0, 2, 1. Works by itself when every destructor called is external; when it stands in the same object, add an entry in SP (set-up, stubs, list of calls). Change the K path at its top.
   Long template names: /alternatename did not work for std::__destroy_aux; the test specialises the template instead.
6. Controls: `bash ctl.sh [ROW..]` changes one instruction of the row's object at a time (call left out, branch always / never, flag bit, returned pointer, freed pointer, member offset, two destructor calls exchanged); every changed object must fail. A test counts as passed by the gate's rule only (return code 0 AND the pass word): wine sometimes returns 0 after a crash. DEAD names blocks that cannot run (empty in this kit now). Change the R path.
7. od.py ROW SYMBOL = disassembly of a function of e/ROW.obj with names.

## Done
- Trial 69 of 69 equal; chain.out ends CHAIN_DONE (05:50): copies new differing 0, homes to cure 0, header readers 22, outside 0, access 0, sd7 0, selfmulti 0, tests 69 of 69 PASS.
- exe.out: rows 69 equal to Fable.exe 69 other bytes 0 other target 0. retail.out: 69 EQUAL. lmod OK, 0 new models. co.sh: 69 TEST_NEEDED, all have their own-object test.
- Controls: 721 of 721 caught (ctl.out), 3 not counted (0072c6e0, a branch that cannot run).
- outclash 0, newdef 0 (C_NGDEL_1.work/oc.out). selchange.log: HOMECHANGE OK, TOSTRONG OK.
- rd.py and mkreadme.py hold the README text; README.md needs the build.

## Wait for main
1. Claims: 0072c6e0 (cures the two copies; main's yes of 05:03 to PKD.tsv is not needed any more, no PKD.tsv is written) and 00a9d3f0 (cures the newdef clash of 00a9c9a0). No other kit has them.
2. home_change.py MAY list: 00a9c9a0 and 00a9d3f0 as well (00a9c980 is on it since 05:09). HOME_CHANGE.tsv has all three.
If 00a9d3f0 is refused, 00a9c9a0 has to go back too: take both out of in.txt, all.txt, e/, et/ and the tables of extra/, and the two README items.
Answered: header diff accepted (05:03), 00749a50 stays at HEAD, 007d21b0 and 007d1aa0 later, 00a9c9a0 taken in (main 05:09).
## Cure: the checker's six faults, all true, and the claim 'no cure' for two copies, which was wrong
1. Inline constructor 007d21b0 written out in two rows: now once in engine/CTCTavernGameCoinBase.h, switch FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY; one wording gives Fable.exe's bytes in both.
2. 00550030 is now a thin row of the constructor 0054f5c0 (the copy check, which the checker had not run, is in copychk.txt). 004e7683 stays with the destructor's file; reason in the form above and in the README text.
3. The test comment is written from the parent's Leaf line; 00550030's sentence is true now, 004e7683's says "file of the destructor".
4. BACK.tsv: a second line corrects 31 to 34 bytes.
5. exe.out, retail.out, lmod.txt and everything after them were run again on the final texts.
6. 12 PassPattern lines in CATALOG_EDITS.tsv; the 12 tests print their own class.
7. vector<bool>::resize and erase in the objects of 0072c6e0 and 0072da40 have Fable.exe's bytes now (53 at 00467686, 52 at 004676bb); constructor and deleting destructor equal. New test for 0072c6e0 on its own object.
8. ctl.py had a laxer rule than the gate (code 0 without the pass word counted as passed); mended, all controls run again.
9. 00a9c9a0 (main, 05:09) is a thin row of 00a9bbe0, equal, no differing copy. It brought a newdef clash with 00a9d3f0, which is a thin row of the same file now.
The texts before the cure: r/C_NGDEL_1/before_cure. I deleted two old control logs of the step PREPARE (ctl_sp.out, ctl_550030.out), which I should have left; ctl.out covers all rows.
## Next
After main's yes: the build. No chain is needed unless a text changes.

## Header try for 0072c6e0 (29 Dec 06:42), HOLD kept, nothing built. This block wins.
- 0072c6e0 stands on engine/CTCSpecialAbilities.h now (std::list for the followers). New switch, off by default: FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST (OnSerialise, FrameUpdate, OnKill, GetInterfaceType, GetClassTypeName). Diff: swarm/hdr/C_NGDEL_1/CTCSpecialAbilities.h.diff, NOT YET READ BY MAIN. C_NTEXT_10 changes another branch of the same header (OVERLAP.tsv).
- Equal: 161 bytes and all targets, class table 28 slots, differing copies 0. 0072da40 (its thin row) equal too. Old text: x_0072c6e0.old.cpp.
- Tests of both rows made again with mktests.py (one more stand-in, the destructor of CBaseIntelligentPointer). LOCAL_KEPT.tsv is empty but for its head line; rd.py corrected.
- Run again on the final texts (07:25 to 08:02): controls 721 of 721 (ctl.out); chain CHAIN_DONE: trial 69 of 69, KIT_TESTS 69 rows 0 not PASS, new differing copies 0, homes to cure 0, header proof 132 reader rows, 0 outside, ACCESS 0, SD7 0; exe.out 69 equal, retail.out 69 EQUAL; co.sh 69 TEST_NEEDED, all with their own-object test; outclash 0, newdef 0 (oc.out); lmod OK.
- COUNT: rows moved to shared headers in this round 1 (0072c6e0, with its thin row 0072da40), rows staying 0.
- 17:58 (lane 2, vt6.sh) PROPOSAL kitwork/C_NGDEL_1.vt6/: 0072dd10 joins (text, test, HAND.add.tsv); cures slot 33 of 012668ec in 0072dd30. 004e7683 leaves this kit once C_NCURE_18 has landed (same thin row there, tested). Draft folder unchanged, no build.
- 18:23 (lane 2) INSTALLED, main yes 18:0x: 70 rows with 0072dd10. Trial 70, tests 70 PASS, exe.py 70 of 70, retail.sh 70 EQUAL, new differing copies 0, step 6 and g0 0 stops, readers 133 rows 0 outside, twicebody 0, local definitions 0. HAND0.tsv and new_names.tsv made by names0.py (66 names). When C_NCURE_18 has landed: take 004e7683 out of in.txt, all.txt, e/, et/, patches; rd.py = swarm/kitwork/C_NGDEL_1.vt6/rd.after_C_NCURE_18.py (69 rows; its control count of 721 must lose the 27 of 004e7683); chain again. inlctl.py reads the stage: at the build. Before: C_NGDEL_1.vt6/before/.

== lane 2, 21:50: 70 rows, prepared, WAITS FOR MAIN: prekit.ok (r/C_NGDEL_1/prekit.ok.proposed.txt, 2 lines) and for C_NCURE_18 (then 004e7683 leaves: kitwork/C_NGDEL_1.vt6/rd.after_C_NCURE_18.py, chain again)
- Chain: header proof 0 outside, reader 0 clashes. exe.py 70, retail.sh 70. ahead.sh, ahead2.sh 0 stops.
- The two prekit lines: 00550010 and 00550020 (outside, thin rows of 0054f6e0) call the vector deleting destructor of NUISystem::CText, the row 00550030 is the scalar one at that address; the same as at HEAD.
