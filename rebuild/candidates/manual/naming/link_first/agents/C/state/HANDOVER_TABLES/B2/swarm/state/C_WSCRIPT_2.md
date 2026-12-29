# C_WSCRIPT_2 (lane 3): BUILT 29 December 02:53, see the end. Head 6f19eb851eb0bf7470078f5765cf411b5f55a728 (29 December)
S=SCRATCH ; L=$S/lanes/CB3
- Input `$L/in/C_WSCRIPT_2`: 90 src, 90 tests (all new), no header, 29 lines in CATALOG_EDITS.tsv (/d2inlS20), HAND.tsv and HOME_CHANGE.tsv empty, hand_fix.py (drops the line of the unnamed namespace), CONTROL.tsv, logs/. README `$L/sh2/README_C_WSCRIPT_2.md`, only BASESHA and GATEDSHA open.
- Taken out (BACK.tsv, finished texts and tests in `$L/ws2/later`): 004313e9 (C_NCURE_18), 005808a0 00580d21 (C_NCURE_7), 00cd3a16 (after a cure of 00cbfb7d). Reason: step 6b, used copies outside the kit that differ from these homes.
- Work folder `$L/ws2`: edit.py + hand/*.code write in/src from ord/C_WSCRIPT_2 (do NOT run again: rows.txt is fine for it, but it rewrites all sources); t/a..d.py + mkt.py x = tests (reads objects from ws2/keepn: copy nv/vtp/C_WSCRIPT_2/n there first); rt.sh ROW.. = error control; inc.py control = the test that includes its source (007884f5); go3.sh = all checks again.
- Do NOT run hn/mkt.py or a chkkit.sh that knows this kit in hn/mkt.py: the tests are finished files (today chkkit's mkt.py ends in a KeyError, that is right).
## Results at the head above
- own functions against Fable.exe 90 EQUAL (in/.../logs/retail.tsv); used copies that differ 103 -> 0, unused 66 -> 18, new 0 (ws2/uc_h.out, uc_n.out); uckpre no NEWDIFF; vtpre 90 OK.
- 6b 0 clashes, 1 HEAD debt (sh2/ws2/sd6b_t.out; sd6b.out there is the older run with 94 rows); headpairs rc 0 (ws2/headpairs.log), control ws2/hpctl.log; HEAD_PAIRS.tsv and HEAD_PAIRS_CONTROL.txt lie in in/.../logs and go into the kit's logs/ after the build.
- tests 90 PASS (d1/pt_C_WSCRIPT_2.log), 89 need the own object, 007884f5 includes its source. Error control 1504 / 1473, the 31 explained in the README (ws2/rtl); 007884f5 9 / 9.
- lm 0 new, slots 6 of 6, sel 0, hdrpol 0, includers 0, callers 0. calltgt NEW 7 = names of _M_find 005b1a43 005b1a8d and __copy 0059266b, right here, their home rows are respelled by C_NTEXT_2 / C_NTEXT_1; bytes equal, as at HEAD through reloc_bindings.
- leaf.out lists the helper functions and the stand-in twins of 0042c*: no fault.
## Next (FINISH)
1. ticket lane3; if PIN is another head: basesame.py, delete nv/vtp/C_WSCRIPT_2/h objects of changed rows, `bash $L/ws2/go3.sh`.
2. `rm -f $L/sh2/finws2.done; nohup setsid bash $L/sh2/afterws2.sh &` (buildws2.out, fin_C_WSCRIPT_2.log, finws2.done). About 90 rows.
3. HEAD_PAIRS files into the kit's logs/, read KIT.pk5.txt, close.sh.

## FINISH, 29 December (after the check)
- All five faults of the checker were true and are cured, and two more of the same kind: 004e5ba7 (CCompareDefString is in engine/CFireEffectCreationSet.h) and an unused CTBaseSingleton in 005958f5. 0057b783 takes all classes from shared headers but CTCHeroStats. Texts and old texts: `$L/ws2/fin/src`, `$L/ws2/fin/old`; 22 rows changed (ws2/fin/changed.txt).
- Checks again on all 90 rows (ws2/fin/go4.sh: ws2/vtpre4.log, go3.sh outputs, ws2/rt4.log): same numbers as above; error control of the 22 rows as before (334 / 333).
- Build: ws2/fin/wait.sh waits for the ticket and starts sh2/afterws2.sh; log ws2/fin/wait.log.
- Build 1 (01:54 to 02:20) went through, but KIT.pk5.txt had 10 NEQ-CHANGED lines: unused copies of header inlines (0x0041C7C0, 0x0041C830, 0x00C25860) that differ from their homes at HEAD and differed in another way in the kit; step 5 of the gate counts these as gained. Cured, not booked: `optimize("s", on)` stands after the includes in ten rows, 007bc004 has the three CROSS switches of 00c25860. Unused copies that differ: 18 -> 2 (HasTC in 0057b783 005bf32d, as at HEAD). For later kits: look at pk5 on trial objects, uckpre does not show changed debts.
- **BUILT (build 2, 02:27 to 02:53). Stage sha 2c2be53a1f621669c1414efbb15a3d7ef9090bae, 180 files, 90 rows, base 6f19eb851e.** pk5 0 findings, pre-check PASS, 6b 0 clashes and 1 HEAD debt, 90 tests PASS, retail.tsv 90 EQUAL, close sh2/close_C_WSCRIPT_2.out, readaid swarm/state/C_WSCRIPT_2.readaid.txt.
- exekit rc 1: one NAME line, 007884f5, `STrapReset` of the unnamed namespace (its hash comes from the file path; address 013badfc is right, bytes equal). README says so; main decides.
- Do not touch the kit folder, lanes/CB3/b/C_WSCRIPT_2, runb_C_WSCRIPT_2 until it has landed. Next: main reads, gate.
