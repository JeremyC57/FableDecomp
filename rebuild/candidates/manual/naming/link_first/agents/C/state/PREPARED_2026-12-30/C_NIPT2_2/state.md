# C_NIPT2_2 (with C_NIPT2_3) -- state, 29 Dec 12:05 UTC, step CURE done, NEEDS MAIN (two header diffs to read), nothing built
Folder: lanes/CB1/v12/nip (start every shell with `D=.../v12/nip; . $D/envr.sh; cd $D`). 84 rows (all.lst); 15 rows of the orders left out (left.lst).
- MAIN HAS TO READ: swarm/hdr/C_NIPT2_2/CTCMeshAutomaticEntityCreator.h.diff (new header, point 1 of 11:24) and CDefendingCombatantInfo.h.diff (one more switch, FABLE_RETAIL_CCOMBATWHEEL_RESETRINGS, for 006e8bd0; the text accepted at 08:30 lies beside it as *.accepted_0830.txt). The other diffs are as accepted (08:30, 09:23); the header of C_NTEXT_9 is its own diff.
- BUILDS ONLY AFTER C_NIPT2_1 AND C_NTEXT_9 HAVE LANDED (texts and names of the first; the switch FINDHITEVENT of the second, laid in inc/). Then: new base, compold.sh for all rows, hand.sh + hand7.py, mkkit.sh again.
- kt/head_28a18b02d6 is the base commit WITH C_NIPT2_1 laid on it. mkkit.sh cuts the patch against the bare commit; run repatch.py after every mkkit.sh until C_NIPT2_1 has landed.

Points of main, 11:24 and 11:30:
1. CTCMeshAutomaticEntityCreator: one shared header, 0072ddb0 and 0072df50 use it. Done.
2. 006e8bd0 joined: CDefendingCombatantInfo::CCombatWheel::ResetRings (all three PDBs), 36 bytes equal.
3. 00961ab0 00961b90 00961c50: calls and homes fit as at HEAD (same names, right ones); only private classes are left there. One README sentence.
4. 007949f0 with SetThingToIgnoreObstruction(ParentThing): own 193 bytes equal, but a new unused copy of 66 bytes against the home 007898a3 of 41 (pragma at three places tried). Text of HEAD stays; README says it.
5. Component searches: 22 places test the answer or the pointer, all with cases without the component; 19 places do not (README has the list).
6. volatile is out of all tests. The fill stays: test object of 0079f910, Dirt = `sub esp,800h ; push 800h ; push fill ; lea ecx,[ebp-800h] ; call _memset`, then the byte room[fill] goes to a static. All tests and all controls ran again: 2967 changed objects 2781 fail, 107 changed texts 100 fail, 193 passed (controls.tsv).
7. 00962c10 left the kit: HEAD's text (C_GETSUBDEF_1) is equal in exe.py and retail.sh, has no local class and no differing copy; nothing of this kit was needed.
8. Casts out of 00688eb0 0094dac0 0095b5a0 009352c0 00929820. 00929820 uses the form with the id: PeekTC(&stats) makes a copy that differs from the home 00594357.
9. Head comments of all 84 rows read against the code; corrected where they said something else (cure/ed1.py, cure/ed2.py). 008bd610 named Ego_r.pdb, but the name stands in Ego_d.pdb and FableWin.pdb only: seven such names, README says seven.

Checks on the final texts: exe.py 84 equal, retail.sh 84 equal, tests 84 pass (007a1b20 is the one model test), copies 0 differ, local classes 3 (none has a shared header), twicebody 0, pairs 0, taken 0 stop, hdrpre 1014 readers 0 differ and CDefendingCombatantInfo.h again 129 readers 0 differ (cure/hdrpre.log).
- Pretrial 12:01 (kitfiles/pretrial.log): 84 trial rows, failed 0; 0 clashes, 0 T3, 0 bad tables, 49 tables gone 0 without a line, ACCESS wrong 0, callkit groups to look at 7 (callers outside the kit). The traceback of descunw.py is the known one (HOWTO).
- foreignsel says STOP for the nine Reference<Name>() functions (pattern of 008ceb50 in C_NIPT2_1). Not passed by any list: main or A decides.
- Rows that stand in no order: 006e8bd0 and 008bd610 are claimed; for 006ebee0 00806990 00808950 00877840 008771a0 no line of main seen.
- Nine homes go strong -> pick-any (HOME_CHANGE.tsv), all nine in home_change.py.
- After hand.sh always hand7.py. exesrc/ (mkexe.py) = src/ with whole names, for exe.py, retail.sh, co.sh.
- README: pm/rd_nip.src -> mkrd.py -> pm/rd_nip.txt -> rd_m3.py -> k/C_NIPT2_2.README.md. q7.sh = tests, names, checks, README, mkkit, repatch, pretrial.
- Earlier texts of this step: cure/ (src0, src1, test0, wt0).
- Left: build, gate, outclash/newdef on the built kit.
== lane 2, 21:50: 83 rows. 00911630 left (HEAD's text of 29 Dec, landed in e3e8cfd2e1, has the shared classes). Base d5d3f82560. exe 83, retail 83, tests 83 PASS, header proof 1024 rows 0 outside, reader 0 clashes; packed, the patch applies at c610310d1d. Pretrial runs.
== lane 2, 22:35: header proof on 52bf96e2eb 1,018 rows 0 outside; 83 objects unchanged, 83 tests PASS, packed again. READY FOR BUILD.
