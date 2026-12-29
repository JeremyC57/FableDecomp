# C_NSOUND_3 (lane 4, folder lanes/CD2/n3): CURED, NOT BUILT (no build: order of the owner). WAITS FOR LANDING, and for main's word on eight header diffs. State 29 December, @@TIME@@
Base HEAD4 4c8d6bf941 plus the texts of C_NSOUND_2 as they stand since 09:06 (n2/hdr, n2/src). Must land before: C_NHEAD_3, C_NTEXT_10, C_NSOUND_2. Does not depend on C_NMIX_21 (no common row or header). Lands before C_NR407_6 (01211506), C_NSOUND_4, C_NHEAD_1.
66 rows, 14 shared headers (all exist already), 223 landed rows join (n3/joined.txt), 289 in all. No ticket held, no built kit, no process.
## What the cure changed (after the check of 08:52)
1. 00c271f0 (home of the call in 00c20a20) and 00c356f0 (home of the call in 00c267e0) are rows of the kit, with the callers' types; 012133c0 joins. namepairs.py: pairs 0.
2. Local classes: 00c10c90, 00c14dd0, 00c22080, 00c1a510 (CString, CDebugBreak) and 00c12300 stand on the shared headers; 00c12300 is CSoundEventManager::GetEventStatistics. Four stay (PKCDefaultFileManager in 00c1a510 and 00c1ac40, PKCBufferedReader in 00c4b270 and 00c4b300): the shared layout has none of the members they use.
3. 00c15d50: no one type fits caller and home (seven spellings of the home tried, n3/x15/gen.py); the cast stays with its reason in source and README.
4. Tests: 63 own-object tests; stack filled with 0x5A in front of every call; every callee and every destructor of lock and text throws once in the rows with a frame. Controls: mut2.py (STACK=1, all stores out, numbers of test / and).
5. Comments (CTarget and other stand-in names in the `Retail bytes` lines, unit size, 00c0af20, 00c351b0) and the README sentences.
## Header diffs: swarm/hdr/C_NSOUND_3/*.diff
Unchanged since the yes of 07:09: CInstanceManager, CSampleRef, CSoundPlayer, CSoundSystemOwner, PKCAutoFile, PKCDefaultFileManager. MAIN HAS TO READ: CAudioFormat, CSoundEventGroup, CSoundEventManager (the texts before are in old0910/) and new CSoundEventSet, CResourceVisitors, CStreamBuffer, CString, PKCHandleBasedMemoryPool. All eight only add text behind switches that are off by default; the reader list shows no reader more than before. PKCHandleBasedMemoryPool.h is also in C_NHEAD_3: the diff applies on its text (tried).
## Where things are
n3/st.orig prepared texts merged with HEAD and C_NSOUND_2; edit3.py with d1..d5.py, keep/ROW.body, then cure.py and cure/ROW.cpp (whole texts); mkhdr3.py the headers; gent.py (tst, gent3, gent4, gent5: fill, fuse, late; two tests come live from n2/gent.py) the 63 tests; joined.py the 25 sources and 31 tests of joined rows; names6.py, fill.sh the tables; keep/SELF_ADD.tsv the three Unwind@ marks. `bash n3/remake.sh` makes everything again; never while a trial of the kit runs.
Everything again, in this order: remake.sh; readers.sh (under hdrcmp.lock and head4.lock), then joined.txt = out/join.txt less rows.txt; r1.sh (objects, HEAD objects, tests); fin1.sh (tables, copies, lists, Fable.exe, vt6, oldw); j2.sh (tests, programs into rt/p, joined tests, noobj); k3.sh (controls, compiles nothing) and why.py (reasons.tsv; by hand: hand.tsv); chk.sh (6b trial, takes the lock itself); rdm.py. r1.sh and j2.sh under head4.lock and trial4.lock.
README: lanes/CD2/readme_nsound3.md -> readme_nsound3_v.md. Tables: lanes/CD2/in/C_NSOUND_3; the edited joined rows stand in src/ and tests/ and in MODEL.tsv, not in rows.txt: the builder adds them, it sees the changed files.
## Results (logs in n3)
@@RESULTS@@
## Open
00c17740 turns strong -> pick-any (member of a class template): no MAY line and no HOME_CHANGE.tsv line (coordinator 08:24). If step 7d or leafeq_eh.py stops at it all the same: the exact line to main.
00c11330 calls 00c21e20 by a name that its home does not have, as at HEAD: C_NR407_6 edits the home. 00c271f0 calls 00c21e90 as CPlayerList::Add, as at HEAD: C_NSOUND_4.
00c4b270 and 00c4b300 are NAME_UNKNOWN in out/retail.tsv for the two homes 00c4bb00 and 00c4be80 alone: C_NSOUND_2 brings them; exe.py and retail.sh with its table say EQUAL.
## Not run (needs the base with C_NSOUND_2, or a build)
chain / pretrial, the builder's proof of the unwind rows, kitchk.sh in wt_cd2, expect.py, exekit.sh, readaid, full gate. tools/units.py and tools/homes/run.sh do not work for this lane's folder form. headtry against FullDecomp-B ran at 06:48 with the texts before the cure.
## Next, the build steps
1. The kits above have landed, main moves lane 4. 2. `N2=0 bash n3/remake.sh` (C_NSOUND_2 stands in the base then), then everything of "Everything again"; the reader list is made FRESH on that head; new readers join. 3. README figures by rdm.py, oldw.py 0 hits, namepairs.py 0 pairs. 4. Ticket lane4, kitchk.sh, build1.sh (stops when C_NSOUND_2 is not in the base), expect.py, pre2.sh, fin.sh, exekit.sh. README tokens left: BASESHA GATEDSHA STEP6 PREBASE STEPS TESTLINE NONAMELINE NEQOLD; check then "289 rows equal on the built objects".
