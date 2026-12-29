# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): PAUSED 29 December, 04:06, by main's order (no build until all preparation is done). PREPARED, NOT BUILT
Base 57bc23204be4e798e000ba32c9b6670dae5efc0d (HEAD4, tree/BASE, n2/commit.txt is still written by run.sh). Stage sha: none, no built kit (b/C_NSOUND_2 holds only _work of the build stopped at 02:56). Ticket lane4 given back 04:03. No process of this kit runs.
Build tree wt_cd2: not touched by this agent; clean (git status 0 lines, no diff), detached at 53040946ed, a commit of origin/FullDecomp-B. run.sh moves it to the base itself.
## Last step done
Preparation on the new base: the three lines are in n2/keep/HOME_CHANGE.lines (5 lines), remake.sh, run1.sh, rest.sh, fill.sh, lists.sh, README draft edited (lanes/CD2/readme_nsound2.md) and filled by rdm.py. The head changed no row, no joining row and no libpk header of the kit; sources, headers and all 70 objects are the same as on 53040946ed (time stamps aside).
run1.log 70 EQUAL, 70 PASS; out/r70.tsv 70 EQUAL with Fable.exe (copiesonly --retail, full HAND table); k1.log 253 of 264 errors caught; noobj.log 0 link; unwt.log 45, 0 not PASS; chkall.log 0 gained; headtry.log 70 of 70; lists.log home_change rc 0, 5 of the 10 selection changes stated, 5 template members without a line.
## Next step
Take ticket lane4, `bash n2/run.sh` (lists, 6b trial, class tables, build line), then n2/expect.py, n2/pre2.sh, n2/fin.sh; copiesonly --retail over the 144 rows on the BUILT objects into logs/retail.tsv; swarm/tool/exekit.sh, output into logs/exe.txt; readaid; BUILT.tsv; README tokens. If lane 4 has moved again: remake.sh, run1.sh, rest.sh, fill.sh, lists.sh first.
## Open
1. Not run on 57bc23204b: 6b trial (kitchk), vt6, the builder's proof of the 52 unwind rows (n2/ehtry.py reads home_change.py from wt_cd2, so only after wt_cd2 stands on the base), --retail of the 74 joining rows.
2. n2/joinobj (for unwhand.py) still holds the objects of the stopped build on 53040946ed; make them again from b/C_NSOUND_2/_work/obj and compare hand_join.tsv.
3. README says "All 144 rows equal on the built objects" and names logs/exe.txt: true only after the build; check it then, also 70 + 74 = 144 against the built rows.txt.
4. Tracker moves are not announced yet (n2/expected.tsv missing): the first pre-check may stop with CHAIN_STOP tracker; then expect.py, pre2.sh.
# Older state, 03:25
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
