# C_NR407_5 (lane 1), steps PREPARE and CURE (state file). Not built (HOLD). needs_main (one point, below)
- Folder: S/lanes/CB1/v12/n75 (F). Base: private tree F/kt/head_1017891cdf of wt_coord 1017891cdf48d5e15be972a6ea095449d2cf034d. Always `source F/envr.sh`, then cd back to F. State before the cure: F/cure0.
- 37 landed rows: F/all.lst; 2 new rows: F/new.lst (0075f6a0, 00b15bb0), in the kit through S/lanes/CB1/k/C_NR407_5/after_finish.sh (newrow.py, new6b.tsv). 9 rows of the order left out: F/gone.
- Thin rows: 00b21a00 and 00b22b40 of 00b22670, 007b8570 of 007b8cc0, 00b20b60 of 00b22530, 00640df0 of 00640e60, 0075f6a0 of 0075ddf0, 00b15bb0 of 00b149d0.
## Done after main's answers
- CArray<C3DVector>: 0075f6a0 and 00b15bb0 are new thin rows, bytes in NEW_ROWS from our own objects (exe.py and retail.sh: 19 bytes and target equal). The two wrong bindings go. 00bd8b30, 00b21dd0 and 00b21630 use engine/CArray.h. 46 copies (16 in the kit, 30 in 23 rows outside) equal the two homes, bytes and target: F/cachk.out. No DIFFCOPY_REF.
- 00b21630 was not on main's list: it is the second row that needs the wrong binding of ??0, so it joins.
- 00bd8b30 also stands on stlport/fable_map.h: engine/CArray.h brings the shared vector, and the made-up tree does not compile beside it. C_NMIX_23 goes on top.
- 00923510: engine/CAIStateGroup_ServeFood.h with FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_MEMBERS, EQUAL (diff accepted 07:09, unchanged). 009236c0: enum EAIActionReturn from the shared header.
- Found by pt.sh on the whole kit: the constructor 00b21a00 is strong and 00b22b40 carried a pick-any copy of it (CLASH). FableWin.pdb: an ordinary function (number 15), so 00b22b40 is now a thin row of 00b22670, all three equal. Its two ReleaseData() are Reset(0) there.
- 00b15bb0 defines FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA before the include (unused copy of ReleaseData 0075f060).
- 00b217b0: line in S/swarm/LATER_ROWS.tsv.
## Results on the final texts
- Every log is newer than the last changed text (29 Dec 08:26).
- exe.py 39 of 39, other bytes 0, other target 0; retail.sh 39 EQUAL (F/exe_new.out, F/retail_new.out). Differing copies with the two new homes: 0 (F/homes_h.out).
- Tests: 37 of 37 and the two new ones pass (F/alltests.out, F/newtests.out); 3 are model tests (MODEL_TESTS.tsv). 19 tests got better input.
- Controls: 36 rows, 1663 changed, 1592 fail, 71 pass, in 17 groups with one reason each (controls.tsv; before: 1603, 1413, 190).
- Reader comparison of the four headers: 394 rows, 0 differ (S/lanes/CB1/pm/hdrpre_n75.out).
- localdefs.py: 20 local classes with a header in 5 rows; README table and F/LOCAL_KEPT.proposed.tsv agree with it. F/LOCAL_KEPT.tsv holds the accepted rows only.
- SWITCHES.tsv: each new switch taken out once.
- Whole kit: mkkit.sh without a stop; pt.sh S/lanes/CB1/pm/pt_C_NR407_5.out: rc 0, 0 clashes, ktrial failed 0, access wrong 0, tables gone 2 without a line 0, one ASK (005f9eea, accepted).
- Selection strong -> pick-any: 005f9eea, 00764e90, 00bcd8f0, in S/swarm/MAY_WANTED.tsv.
## Waits for main
- 00b21630 (no claim yet): the row and its six local classes in F/LOCAL_KEPT.proposed.tsv. With the shared headers it is EQUAL once CPSCSplineBase.h declares WriteBinary of both parts; that changes the accepted header diff and the names of the homes 00b20630 and 00b20b10, which are not in this kit.
- taken.py differs from what was expected: it still stops for ??0 and ??4 of CArray<C3DVector>, because it reads the old bindings and does not know the two new homes. The literal 0129aaf4 is the accepted one (F/TAKEN_OK.txt). Nothing was put into a list for the other two.
## Not run, not done
- Build, gate, landing (HOLD). The game was not run. The new texts were not read by a second agent.
- The trial kit C_NR407_5T (S/lanes/CB1/v12/n75x, k/C_NR407_5T, pm/pt_C_NR407_5T.*) was not made by this step and stands; delete it before the build.

## KITWORK BUILD (29 Dec, 21:0x on)
- Head a7fd3c414d. Between 1017891cdf and it no row, test or header of the kit changed but engine/CEngineInternalPrimitiveBase.h (C_NHEAD_3: another switch; our hunk lies on top since 20:56). BASEREF in the scripts of n75 = a7fd3c414d; state before: n75/bak_kw. Script kw1.sh, log kw1.out (ends KW1END).
- 21:12 on a7fd3c414d (kw1.out, kw2.out): 39 + 37 (HEAD) objects the same as on the old base; exe.py 39, retail.sh 39 EQUAL; 37 + 2 tests PASS; cachk 46 copies differ 0; pairs 0; step 6b reader 0 clashes; pretrial PTEND 0 clashes, 1 HEAD debt (009236c0 v 005cc10e), 0 T3, access wrong 0.
- 21:25 first start of the build stopped before the packer (testsfirst.sh), three causes: (1) LOCAL_KEPT.tsv named six classes that localkept.py does not count (tag stands in another class's header): list cut to the 14 it counts, the README table keeps all 20; (2) tests 007b8570 and 007b8cc0: dead /alternatename:_puts line taken out (in 007b8cc0 also its unused function), controls the same; (3) homes.py compares eight copies of CArray<C3DVector> with the wrong old bindings (006f0810, 0075b8d0).
- (3) and the three accepted taken.py lines go through scripts for this kit only in swarm/kitwork/C_NR407_5 (testsfirst_ok.sh, taken_ok.sh, build_check_taken.sh, b3_taken.sh); every check itself is unchanged; homes.py on the 39 rows (v12/n75h) = 0 to cure. MAIN HAS NOT SEEN THESE SCRIPTS: question in the answer.
- after_finish.sh writes the ORACLE_EDITS line of 00641eb0 (main 15:05).
- 21:42 build stopped in the builder: a skipped copy keeps its old address (the builder does not know new rows; outside rows carry the copies). Cure: kitwork/C_NR407_5/tabcommit.sh, a local base commit like flagcommit.sh with the two names of CArray<C3DVector> at 0075f6a0 / 00b15bb0. MAIN HAS NOT SEEN IT.
- 21:52 drafts, tests, exe/retail, pretrial, reader comparison (399 rows, 0 differ) again on dde60db67b (C_NTEXT_10 landed): as before (kw4.out, kw5.out).
- 22:03 base 52bf96e2eb (C_NCURE_8 landed): CENSUSPRE STOP, 77 rows without a census entry; drafts run again there (kw6.out, kw7.out).
- 29 Dec 23:23 BUILD done as far as it goes: kit C_NR407_5, 39 rows, sha 905ebfd3cd2e740d6c5fa20be4443318301f3c3a, base 05336d501c. Real pre-check: CHAIN_STOP census. WAITS FOR MAIN.
  - for main's yes: kitwork/C_NR407_5/RESIDUAL_OK.proposed.txt (2 lines), kitwork/C_NR407_5/CALLTGT_OK.proposed.txt (2 lines), and the scripts testsfirst_ok.sh, taken_ok.sh, tabcommit.sh, build_check_taken.sh, b3_taken.sh. None of the proposed lines stands in the kit.
  - dry runs with the proposed lines, only in the build tree's copy: 1st CHAIN_STOP tracker (25 moves, 24 expected), 2nd with those 25 moves PRECHECK_PASS (precheck.dry.log, precheck.dry2.log). They are no replacement for the real pre-check.
  - after the yes: bash swarm/kitwork/C_NR407_5/afteryes.sh (in background; ends AFTERYES_END; not run yet), then the BUILT line again.
  - drafts tried on head 3716148568: 39 objects the same, 39 EQUAL, tests PASS (kw8.out).
