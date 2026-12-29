# C_NTEXT_2 (lane 4, folder lanes/CD2/nt2) - PREPARE, 29 December
- Base 4c8d6bf941 (lane head). 91 rows = 104 of the order - 00706640 (C_NR402_1 has it) - 9 with nothing to do - 7 left out (005b1a43 005b1a8d 005cc6c0 006b6560 006f25a0 00748af0 00bdb8e0: gate step 6b stops at copies in rows of C_NCURE_1, 5, 6, 7, 17, 19, C_NMIX_5 and in 00bdbb70, 005aecc0 (no kit); finished texts and tests in nt2/later) + 4 joined (005bba28 005bc29e as home and caller; 0058148d 00689370 as inline homes, HOME_CHANGE.tsv, need the MAY list of account A).
- Texts: cure/ROW.cpp = whole hand-made texts (copied to src/ by r5.sh); rows without a cure/ file keep the prepared text in src/. Headers: hdrs.txt, mkhdr.sh writes hdr/, t/ and the 22 diffs in swarm/hdr/C_NTEXT_2 (all switches off by default; overlaps in OVERLAPS.tsv).
- Tests: gent.py + gent1..6.py write tests/ROW.cpp (stubs gens.py), each links its own object; run7.sh ROW.. builds and runs, ctl3.py ROW.. makes the deliberate errors in the linked program (ctl.log).
- Tables: fill.sh + names6.py + HOME_CHANGE.add -> in/C_NTEXT_2; expect.py -> expected.tsv.
- r5.sh = everything (objects, tables, tests, controls, copiesonly normal and --retail, chkall, 6b trial, vt6, readers), log r5.log, end word R5DONE.
- README draft: lanes/CD2/readme_ntext2.md (tokens BASESHA GATEDSHA PREBASE STEPS TESTLINE ERRLINE STEP6 SELLINE NONAMELINE NEQOLD for the finish step).
- Mistake at the start: mklane / refresh ran once in lanes/CD2/t2, the old folder of the landed C_SCRIPTEDTHING_2; its generated scripts and tables there were overwritten, its source, test, objects and logs are untouched.
- Not built (order: preparation first).
- State: all preparation done (r5.log, r6.log: 91 EQUAL to Fable.exe, 6b PASS 0 clashes, VT6 PASS, 91 tests PASS); waits for main: header diffs and the three MAY addresses. nt2/x was deleted, hobj.sh makes it again.
