# C_NSOUND_3 (lane 4, folder lanes/CD2/n3): PREPARED, NOT BUILT (no build: order of the owner). NEEDS MAIN. State 29 December, 07:10
Base HEAD4 4c8d6bf941 plus the texts of C_NSOUND_2, which goes first. 64 rows, 9 shared headers (all exist already), 222 landed rows join unedited (n3/joined.txt), 286 in all. No ticket held, no built kit, no process.
## Where things are
n3/st.orig prepared texts merged with HEAD and C_NSOUND_2; n3/edit3.py with d1..d5.py all edits; n3/mkhdr3.py the headers; gent.py (tst.py, gent3.py, gent4.py) the 61 tests; names6.py, fill.sh the tables; copies in n3/keep. `bash n3/remake.sh` makes everything again; never while a trial of the kit runs.
Whole kit again: `bash n3/full.sh`; `flock lanes/hdrcmp.lock bash n3/readers.sh`; `bash n3/fill.sh`; `bash n3/co.sh`; `bash n3/join.sh`; `bash n3/k1.sh [ROW..]` (error controls); then in the environment of ht.sh `python3 n3/rdm.py` (README: lanes/CD2/readme_nsound3.md -> readme_nsound3_v.md).
Tables: lanes/CD2/in/C_NSOUND_3. Header diffs: swarm/hdr/C_NSOUND_3/*.diff (nine; CInstanceManager.h against the text of C_NSOUND_2).
## Results (logs in n3)
run1.log 64 EQUAL; tests.log 61 PASS (own-object tests); unwt.log 86 landed tests on the new objects, 0 not PASS (83 rows that include a source of the kit, and 00c17640 00c08d40 00c0e600, which keep their landed tests); unwt2.log 012116c5 again.
out/retail.tsv 64 EQUAL with Fable.exe; out/retail_joined.tsv 218 of 222 EQUAL, the other four (01211de8 01211df3 01211dfe 01211e82) EQUAL by n3/chk4.py: copiesonly.py does not read their head comment ("offset 0x.. of the parent's").
out/copiesonly.tsv 47 NAME_ONLY, 17 TEST_NEEDED, all with a passing test. chkall.log 0 gained copies, 0 wrong access. vt6.log PASS, 9 rows with tables. noobj.log 61 LINK_FAIL (wanted). k1.log 269 of 296 errors caught, 27 with a reason in the README.
readers.log 1431 readers: 222 rows join, 142 same, 78 names only, 2 (01211d70 01211d89) differ in ReadBankStandIn alone, a helper of 00c16c10 that is no row.
headtry.log against FullDecomp-B with the headers of C_NSOUND_2: 61 of 64; 00c0a6b0 00c1b720 00c88870 are thin rows and take HEAD's host there. HEAD has no change in rebuild/ since the base.
PKCStaticQueue.h of swarm/prepared_C/C_NTEXT_10: its two readers in the kit, 00c4b270 and 00c4b300, are EQUAL with it. The kit does not edit it.
## For main
1. Final diff of CSoundSystemOwner.h to the coordinator (his condition), and CSoundPlayer.h, CSampleRef.h, which were not among the seven he read.
2. home_change.py needs the entry 00c17740 (PKCAutoDelete<CBankData>::GetChecked, strong -> pick-any); its unwind row 01211ea0 is proven through it, as 00c48860 in C_NSOUND_2. The line is ready in n3/keep/HOME_CHANGE.wait; when the entry stands on the head: copy it to n3/keep/HOME_CHANGE.lines, then fill.sh.
## Not run (needs wt_cd2 or a build)
6b trial (kitchk.sh), chain / pretrial, the builder's proof of the unwind rows, expect.py, exekit, readaid, full gate. tools/units.py, tools/homes/run.sh, tools/pdbname.py do not work for lane folders n2 and n3 (they look in v12/).
## Next
C_NSOUND_2 lands, main moves lane 4, `bash n3/remake.sh`, full.sh, readers.sh, fill.sh; ticket lane4, kitchk.sh, build1.sh (stops when C_NSOUND_2 is not in the base), expect.py, pre2.sh, fin.sh. README tokens left: BASESHA GATEDSHA STEP6 PREBASE STEPS TESTLINE NONAMELINE NEQOLD; check then "286 rows equal on the built objects".
