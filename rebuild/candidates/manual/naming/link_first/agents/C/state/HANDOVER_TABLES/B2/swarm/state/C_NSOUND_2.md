# C_NSOUND_2: 29 December, 03:45: new agent; base 57bc23204b; HOME_CHANGE.lines has 5 lines; run1 70 EQUAL, 70 PASS, objects the same as before; ticket lane4 HELD since 03:45; rest.sh, then run.sh, expect.py, pre2.sh, fin.sh. Older state below.
# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): state 29 December, 03:25
Coordinator's yes to the headers (02:33) is worked in. BUILD STOPPED ONCE (02:56), NOT BUILT, no stage sha. No ticket held. WAITS FOR ACCOUNT A: three entries in MAY of home_change.py: 00c169d0 00c16b10 00c48860.
Base 53040946ed (HEAD4). 70 rows, 70 own-object tests, 9 headers; 74 landed rows join unedited (n2/joined.txt: 22 ordinary, 52 unwind rows), 144 rows in rows.txt of the built kit.
## Point 1: names (all read in Fable.exe, README on top)
+0x170 m_length / GetLength 00c38890; +0x174 m_position / GetPosition 00c38880; +0x178 m_loopCount / GetLoopCount 00c38870; GetCurrentInfo(position, loopCount, length). Rows 00c38870 00c38880 00c38a40 00c38ac0 00c39130 joined for it. C_NSOUND_3: its text of CInstanceManager.h and 00c15d50 has to take these.
## Point 2: no switch; the builder (respell_batch --headers) puts the readers into rows.txt.
## The stop, and what cures it
C_NSOUND_2.build.log: rows that do not prove. (a) lines for the names in the joining rows were missing: cured, n2/unwhand.py writes them (targets from Fable.exe), fill.sh adds them to HAND.tsv. (b) five unwind rows (01211d00, 01211d20, 01215810, 01215818, 01215820): their parents are members of class templates and turn strong -> pick-any; leafeq_eh.py wants a HOME_CHANGE.tsv line for the parent, home_change.py allows a line only for MAY.
n2/ehtry.log: the builder's proof of all 52 on its own objects: 26 equal as whole objects, 21 PASS, the five fail for (b) alone (second column: PASS with a private copy of the list in a trial folder, deleted).
## Next, when A's entries stand on the head and main has moved lane 4
1. n2/keep/HOME_CHANGE.lines: add the three lines (text in n2/keep/HOME_CHANGE.wait), then `bash n2/remake.sh`; if the head changed libpk or a row: `bash n2/rest.sh` with run1.sh before it.
2. n2/joinobj holds the objects of the stopped build for unwhand.py: make them again from b/C_NSOUND_2/_work/obj when a joining row changed.
3. (retail check: HAND without the __ehhandler lines) Ticket lane4, `bash n2/run.sh`, n2/expect.py, n2/pre2.sh, n2/fin.sh, copiesonly --retail on the built objects into logs/retail.tsv, swarm/tool/exekit.sh into logs/exe.txt, readaid, sha, BUILT.tsv.
## Results on 53040946ed (n2/)
run1.log 70 EQUAL, tests 69 PASS there, 00c39130 PASS after its test was mended (run7.sh; k1.log and noobj.log ran on it); out/r70.tsv and out/retail_joined.tsv: 70 and 74 EQUAL against Fable.exe (copiesonly --retail with out/hand_noeh.tsv = HAND.tsv without the `__ehhandler$` lines: with them the tool stops before the unwind pieces and says NOT_FOUND for 20 unwind rows); k1.log 253 of 264 errors caught, 11 with reason; noobj.log 0 link; chkall.log 0 gained; kitchk.log 6b PASS, 0 clashes; vt6.log PASS 7; unwt.log 45 PASS; headtry.log 70 of 70; altstage 0.
README has 70 changed + 74 joining = 144 rows; check that against the built rows.txt.
