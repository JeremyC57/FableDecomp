# C_NTEXT_2 (lane 4, folder lanes/CD2/nt2), begun 07:47
- st.orig = stage.sh; cure/ROW.cpp = whole new texts (hand work); 00706640 with its test left out (yes/C_NTEXT_2.txt), nine rows of SAME.tsv unchanged.
- By mistake begun in lanes/CD2/t2, the old work folder of the landed kit C_SCRIPTEDTHING_2: its generated lane scripts, rows.txt, names.tsv and flags were written over by mklane.sh; its sources, tests, objects and logs are as before.
- 09:00: cure/ holds the rows up to 00691130, all EQUAL (q.sh ROW); header switches in hdrs.txt (hdr.py). Next: 0069c380 and up
- 09:35: cure/ done up to 0073d250, all EQUAL
- 10:15: all 94 rows EQUAL as single compiles (cure/); next: hobj.sh, copiesonly, chkall, tests, tables
- 11:00: copiesonly co0.tsv: 21 NAME_ONLY, 73 need own-object tests; tests written by gent.py + gent1..4.py (stubs gens.py), run with trun.sh LOG ROW..
- 11:40: r5.sh runs all checks (log r5.log); tests t1/t3 wait for the lock; tables by fill.sh + names6.py; header diffs by mkhdr.sh in swarm/hdr/C_NTEXT_2
- 12:30: 86 own tests written (own.lst), all passed singly; tc.sh runs all tests (logs/tall.log) and the controls (ctl2.py, ctl.log)
