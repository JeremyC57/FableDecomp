# C_NSOUND_3 (lane 4, folder lanes/CD2/n3): PREPARED, NOT BUILT (no build: order of the owner). WAITS FOR LANDING. State 29 December, 08:30
Base HEAD4 4c8d6bf941 plus the texts of C_NSOUND_2 as they stood at 06:01 (PKCStaticQueue<unsigned long>). Must land before: C_NSOUND_2, C_NHEAD_3, C_NTEXT_10 (its PKCStaticQueue.h; 00c4b270 and 00c4b300 are EQUAL with it), C_NMIX_21. Lands before C_NR407_6 (01211506).
64 rows, 9 shared headers (all exist already, all nine diffs of 05:28 accepted by the coordinator 07:09, unchanged since), 222 landed rows join (n3/joined.txt), 286 in all. No ticket held, no built kit, no process.
## Where things are
n3/st.orig prepared texts merged with HEAD and C_NSOUND_2; n3/edit3.py with d1..d5.py and keep/ROW.body all edits; n3/mkhdr3.py the headers; gent.py (tst.py, gent3.py, gent4.py; two tests come live from n2/gent.py) the 61 tests; joined.py the 23 sources (first comment line) and 24 tests of joined rows whose text named something that goes; names6.py, fill.sh the tables; copies in n3/keep. `bash n3/remake.sh` makes everything again; never while a trial of the kit runs.
Everything again: remake.sh, then last.sh (LASTDONE in last.log): readers.sh (fresh reader list), full.sh (objects, tests, copies, lists), fill.sh, co.sh, join.sh, exe286.sh, vt6, chk.sh (6b trial), tries, tests of the joined rows, noobj, error controls, rdm.py. README: lanes/CD2/readme_nsound3.md -> readme_nsound3_v.md.
Tables: lanes/CD2/in/C_NSOUND_3; the edited joined rows stand in src/ and tests/ and in MODEL.tsv, not in rows.txt: the builder adds them, it sees the changed files. Header diffs: swarm/hdr/C_NSOUND_3/*.diff.
## Results (logs in n3)
run1.log 64 EQUAL; tests.log 61 PASS; out/exe.txt and out/retail286.txt (exe.py AND retail.sh, exe286.sh): 286 of 286 EQUAL with Fable.exe, rc 0. 01211de8 01211df3 01211dfe need their Unwind@ marks in the names table (HEAD's self_symbols.tsv has no line for them; exe286.py adds them): see at the build whether the kit's SELF_SYMBOLS.tsv has them, else add them.
copiesonly 48 NAME_ONLY, 16 TEST_NEEDED, all with a passing test. chkall.log 0 gained copies, 0 wrong access. vt6.log PASS, 9 rows with tables. chk6b.log: 6B VERDICT PASS, 0 clashes, on the objects of the lane and the tables of wt_cd2 (53040946ed); 2 pairs of HEAD (00c1b6d0 and 01212420 against 00c1ac40, HEAD had them).
oldw.py: the names that go, looked up in all 286 rows and their tests: 0 hits.
readers.log: 1431 readers, 222 join: objects same or only names; 01211d70 01211d89 differ in ReadBankStandIn alone, a helper of 00c16c10 that is no row.
headtry.log against FullDecomp-B with the headers of C_NSOUND_2 (06:48): 61 of 64; 00c0a6b0 00c1b720 00c88870 are thin rows and take HEAD's host there.
## Open
MAY list of home_change.py: 00c17740 (PKCAutoDelete<CBankData>::GetChecked, strong -> pick-any) is asked of account A. When it stands on the head: copy n3/keep/HOME_CHANGE.wait to n3/keep/HOME_CHANGE.lines, then fill.sh. Without it the unwind row 01211ea0 is not proven by the builder.
C_NHEAD_3 may rename IAudioStream::GetState: then the class table in 00c88780, its row 00c88870 and the two tests follow.
## Not run (needs the base with C_NSOUND_2, or a build)
chain / pretrial, the builder's proof of the unwind rows, kitchk.sh in wt_cd2, expect.py, exekit.sh, readaid, full gate. tools/units.py and tools/homes/run.sh do not work for this lane's folder form.
## Next, the build steps
1. The kits above have landed, main moves lane 4. 2. remake.sh, last.sh: the reader list is made FRESH on that head; new readers join (compare n3/joined.txt with the one before). 3. README figures by rdm.py, oldw.py 0 hits. 4. Ticket lane4, kitchk.sh, build1.sh (stops when C_NSOUND_2 is not in the base), expect.py, pre2.sh, fin.sh, exekit.sh. README tokens left: BASESHA GATEDSHA STEP6 PREBASE STEPS TESTLINE NONAMELINE NEQOLD; check then "286 rows equal on the built objects".
