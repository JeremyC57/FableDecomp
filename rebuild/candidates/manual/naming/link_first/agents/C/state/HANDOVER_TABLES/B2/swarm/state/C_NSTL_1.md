# C_NSTL_1 (lane 4, folder lanes/CD2/nstl1): BUILT 29 Dec, base 53040946ed, stage sha 63143ff52d4d35ae3015f51bbd41215beed29fa3, 31 rows, 60 files. Not gated
31 rows as in the order, no header, no flag, no new name, no HOME_CHANGE, no row in BACK.tsv, no question. No kit has to land first. Not in the order's file list: 26 more tests.
- Texts: remake.sh = st.orig (prepared texts, made at 09f1451f84; no kit file has changed since) + edit1.py (the 6 hand rows) + edit2.py (hand/ROW.cpp: 22 rows on the shared headers, comments mended) + edit3.py (comments) -> st, src; gen/ = the 29 new tests -> tests/.
- hand/ came from u.py (one try with the owner's header, one with the owner's class kept; u.log, u2.log), f3.py, b70.py. uw/*.m_used46.cpp: plain local movie object, function equal, but the 46 byte ??_G comes back: not used.
- Tests: th.py (frame.inc + spec.py): `record` runs a row's object and keeps the log in rec/, `write` makes gen/ROW.cpp. ctlm.py = error controls. told/ = the two landed tests of the copies-only rows (MODEL_TESTS.tsv).
- 00cd344a: no object of the kit holds a copy any more (HEAD: 00d0f640, 00d45060, 70 bytes); nothing is left for account A to decide. Stands on top of the README.
## Results
- cmt.log (2e271a9715): 31 objects equal, retail.tsv 31 EQUAL with all targets proven, co.tsv 2 COPIES_ONLY pass + 29 TEST_NEEDED pass, hg gained 0, objects the same as those that were tested.
- pt.log 31 PASS; again.log: none of the 29 links without the object; ctl.log 232 errors, 224 caught, the 8 others explained in the README.
- last_done.log (6f19eb851e, same objects): used differing copies HEAD 38, kit 29, new 0, new unused 0, gained 0, access 0 wrong; 6b in the frozen tree PASS, 0 clashes, no new self; VT6 PASS, 27 rows with tables. Own selection of all 31 rows unchanged (homechk rc 0).
- Not run: 6b in wt_cd2 (kitchk0.sh), owncheck.py, headtry.sh, the build line.
## FINISH step, 29 Dec 02:55 (base 53040946ed)
- Check's findings all true, cured by nstl1/edit4.py (enumerators, no CHeldMovie, no needless braces, Inline-budget lines, 00d45060 comment); loop form: 00e05360 without region, 00e2a320 two regions. Tries: nstl1/tries.tsv (mktries.py, tr/). again4.log = tests, controls, copies, 6b, class tables after it.
- BUILT: nstl1/build1.log, line.log, ct2.log (used new 0), fin.log (FINDONE), retail_built.tsv 31 EQUAL, exe.out rc 0. No pre2.sh: the chain announced all 5 tracker moves itself. readaid: swarm/state/C_NSTL_1.readaid.txt. The files of the tries (tr/) are deleted; results in nstl1/tries.tsv. Ticket given back.
## Build
1. If HEAD4 has moved: `bash nstl1/cmt.sh` (texts, objects, retail again; cmt.log, CMTDONE).
2. Ticket lane4. `bash nstl1/build1.sh > nstl1/build1.log` (takes the base from lanes/HEAD4), then HOWTO step 14: expect.py, pre2.sh, fin.sh (fin.sh runs rdm.py: README ../readme_nstl1.md -> readme_nstl1_v.md, MODEL_TESTS.tsv, retail.tsv and ctl.log into the kit).
3. README tokens left: BASESHA GATEDSHA PREBASE STEPS STEP6 TESTLINE NONAMELINE NEQOLD.
4. Run copiesonly.py --retail again on the built objects.
