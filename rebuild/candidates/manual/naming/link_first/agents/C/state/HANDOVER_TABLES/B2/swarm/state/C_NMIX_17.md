# C_NMIX_17 (lane 3): PREPARED on head 52f0df184a, 29 December 19:33, 62 rows, NOT BUILT, WAITS FOR MAIN (question at the end of this file). No ticket was taken. Lane 3 still at dc142d2fb9 (ticket C_NTEXT_7).
N=lanes/CB3/n17; the input before this step: N/pre19 (in, README).
- Base: only engine/CTCVillage.h changed (C_NMIX_11's landed text = the text the accepted diff was made on; BASE.tsv has 74dd23ee..). N/basechk.py REPO REV checks all 71 lines: 0 changed now. The nine accepted diffs laid on the head give in/hdr letter for letter.
- Guards #ifdef _MSC_VER in 0095f9a0 (2 pragmas) 00cd2eb6 00cd3119 (1 each): all functions of the three objects as before (N/g19, 29, 5 and 5 symbols, 0 different), 3 of 3 EQUAL with Fable.exe; msvcpre.py 0, inlpre.py 0.
- 18 gIME lines of data_vas.tsv (5045 to 5062) are dead after the kit (no source, header or test names them): README hint for account A.
- Tracker, measured on 52f0df184a with N/ah (own copy of lanes/ahead, only paths changed, sparse list + /tools/*.py; tree deleted; `mktree.sh`, `all.sh` make it again): without TABLE_ADD.tsv 53 of 53, PRECHECK_PASS (EXPECTED_ADD 52 + 0066126b, which the builder predicts); WITH the 19 delete lines 71 moves, CHAIN_STOP tracker: the 18 lines of the question; with them 71 of 71, PRECHECK_PASS (N/proposed/precheck_with_18.txt).
- namepairs 006aeb60 only (accepted), outpairs, twicebody, volat 0.
- NEXT after a yes: `cp N/proposed/EXPECTED_ADD.tsv in/C_NMIX_17/`; README marks: @MOVES@ = 71, @MOVEKINDS@ = 11 split_fixable, 5 agree_unverified, 1 agree_descriptive and 1 split_unknown to agree_pdb; 16 split_unknown, 6 generated_linkonly, 3 agree_unverified and 3 standin to agree_descriptive; 5 split_unknown and 2 standin to agree_std; 17 standin and 1 split_unknown to no name of their own (members of gIME), and the sentence "None goes down" fitted to that. Then wait for PIN with 7113f7c379, N/basechk.py on it, `rm -rf nv/vtp/C_NMIX_17`, N/chk2.sh, ticket, ls-remote, `rm -f sh2/fin17.done; nohup bash sh2/after17.sh`, closing checks as nx11/end11.sh.
- Not run on the new head: trials (--retail of all 62), tests, 6b, class tables, header readers; build and everything behind it.
- 19:28: origin/FullDecomp-C is at a078710bf1, a commit that the checkout does not have (no fetch).
---
# C_NMIX_17 (lane 3): CURES of 17:29 done, 29 December 18:28, 62 rows, NOT BUILT. Waits for main (one header diff, three texts) and for the landing of C_NMIX_11 (line HEAD MOVED in go/C_NMIX_17). No ticket was taken. Trials on head 232616bbcf.
N=lanes/CB3/n17. Input lanes/CB3/in/C_NMIX_17 (rows 62, src 59, tests 60, hdr 9); the accepted input as it stood: N/in_accepted; accepted README: N/README.accepted.md.
- (b) 00d69450 00d6ed40 00d80e10 joined. The constructor signature ALONE does not work: step 6b then has 3 clashes (second strong definition of the names of 00d68f00 and 00d80c30; logs/STRONGDEF_joined_first.txt; texts N/j1). Now (N/j2 = in/src): the two OnPersist rows stand on the landed shared headers and define no constructor; 00d6ed40 does too and needs the new switch FABLE_RETAIL_CQ_HANGINGTREEEVIL_EMIT_VFTABLE in engine/CQ_HangingTreeEvilScript.h (form of the landed row 00d83330 and engine/CQ_HeroSoulsBriarScript.h). NOT ACCEPTED YET: swarm/hdr/C_NMIX_17/CQ_HangingTreeEvilScript.h.diff (accepted form: N/CQ_HangingTreeEvilScript.h.diff.accepted). New own-object tests (N/tests_d.py), 46 of 46 errors noticed (N/rt3.py, rt_j.log). VT_GONE.tsv: 5 lines more.
- (a) 00404a90 00405350: N/ho (HANDOWN.in, DATA_ADDEND.tsv 19 pairs) and N/hown.sh (the shared handown.py, then leafeq.py --data-addend), called by N/chain_hdr.sh after the builder. TABLE_ADD.tsv: the 19 dead lines of reloc_bindings.tsv. NOT RUN YET.
- 0066126b (yes file 18:20) joined: thin row of 0065b598, new own-object test (10 of 10 errors noticed, N/rt_v.log); it has no line in descriptive_names.tsv, so nothing to delete there; its tracker move is still to be measured. uckpre NEWDIFF 0066126b 004ac8a0 = the copy of its unit 0065b598, as at HEAD.
- (c) (d) DESCRIPTIVE.tsv 41 lines (17 SDK lines, 2 deletes). EXPECTED_ADD.tsv = lanes/ahead/final (52), measured on 7af61ff8a2 without (b) and TABLE_ADD: measure again on the new head.
- Trials on the final texts (N/chk2.log, sh2/C_NMIX_17/*.out): Fable.exe 62 of 62 EQUAL (N/retail61.tsv), tests 62, 0 not PASS (d1/pt_C_NMIX_17.log), 6b 0 clashes and 3 HEAD debt, calltgt NEW 0, copies used 6 -> 1 and unused 7 -> 4 as before, lm / hdrpol 0, class tables N/vtk.out stopping 0, readers of CQ_HangingTreeEvilScript.h 8, 0 differ (N/off_hang.out). inlpre: 4 controls, 0 not named. namepairs: 006aeb60 only (accepted). outpairs, twicebody, volat 0. No other header of the kit was compared again.
- README sh2/README_C_NMIX_17.md: open marks BASESHA GATEDSHA @MOVES@ @MOVEKINDS@.
- NEXT after HEAD MOVED: BASE.tsv, the nine diffs on the new headers (CTCVillage.h has C_NMIX_11's text then), N/chk2.sh + header readers, moves; ticket lane3; `rm -f sh2/fin17.done; nohup bash sh2/after17.sh` (N/line6.sh -> N/chain_hdr.sh); then closing checks as in nx11/end11.sh.
---
# C_NMIX_17 (lane 3): PREPARED and CURED after the check, 29 December 08:25. Head 4c8d6bf941. 58 rows. Only the build is left. Answer needs_main: (1) the second switch in engine/CTCVillage.h is new since the acceptance of 06:33; (2) 0065fbe1 has to stand on account A's MAY list (home_change.py says "none of the rows the file may hold").
Input: lanes/CB3/in/C_NMIX_17 (rows.txt, src 55, tests 56, hdr 9, tables, logs). README draft: lanes/CB3/sh2/README_C_NMIX_17.md (marks BASESHA, GATEDSHA). Tools: lanes/CB3/n17 (tests come from tests_a/b/c.py through mkt.py). Objects: lanes/CB3/nv/vtp/C_NMIX_17/{h,n}.
## Cured (all faults of the checker were true)
- Tests: known pattern below the stack before each call (all but 01224c20 and 009a25d0); counts and logs compared (00cbac70 00cbb4d0); neighbours of each searched component and an entry behind the end (0065ac83 0065b598 007ed2c0 0095f9a0); what free gets (00cbc660 00d6ed60 00d83350); registers and stack after the call (00c52e40 00c6b260 00c6b490 00c888a0 to 00c888f0); all paths and throws of 00c74360 and 012167d0; the cache table in 00c52e40. 929 errors, 864 noticed (before 786); the 65 others one by one in logs/tests_unnoticed.tsv.
- ~list and ~_List_base of the people list: once, engine/CTCVillage.h, switch FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY (0065b598 0065c36e). Not in stlport/fable_containers.h, because aphdr.py and pt2.sh place headers of in/KIT/hdr in engine/ only.
- 00405350: the union DefaultValue is gone, plain temporaries, EQUAL. One local class is left: CCpuInfo in 00c52e40.
- PDB counts (raw search of the three files), HOME_CHANGE.tsv (only 0065fbe1), comment of HasBuildingAsHomeOrWork.h, README sentences, list of the 41 rows (lanes/CB3/n17/left/ROWS_41.tsv, line in BACK.tsv).
## Checks on the final texts (n17/chkkit.sh, 08:18)
retail 58 of 58 EQUAL; 6b clashes 0 (3 pairs of HEAD); used differing copies new 0, unused new 0; calltgt NEW 0; pretest 58 of 58; readers of the two changed headers 0 differ; local models 0; class tables stopping 0 (n17/vtk.sh reads them with the names of the kit; vtpre.sh alone says STOP for 00c888f0 and 00c88900, whose new table name it does not know).
## Notes
Order: C_NMIX_11, this kit, C_WCURE_16. CTCVillage.h lies on the text of C_NMIX_11 (OVERLAPS.tsv): when that kit has landed, take the new BASE sha; 006c1ed0 is also in C_WSCRIPT_4.
Left: 00cb9740 (no edit), 00cd27b4 00cd2c1e (6b, 41 objects outside; texts n17/left). Joined: 00e80cd0 00e80cf0 (04:18), 00d6ed60 00d83350 0065ad37 006c1ed0 (6b).
A test that includes its row's source (009a25d0) must not go through rt2.py; n17/ctl.sh runs it. Its text did not change in the cure.

## QUESTION to main and the coordinator, 29 December 19:33 (EXPECTED_ADD.tsv, 18 lines, no standing answer covers them)
TABLE_ADD.tsv (19 delete lines, YES of 18:27) takes the only name from 18 addresses inside the object gIME 0x013B7CD8, so the tracker reports them as moves to `-` (no name) and stops with CHAIN_STOP. This was not measured when the yes was given. They are members of gIME, no variables of their own; the names were made up (17) or not in the PDB list (DefaultAppearance). Needed, word for word (file: lanes/CB3/n17/proposed/ADD_18.tsv; whole new list: proposed/EXPECTED_ADD.tsv, 70 lines, measured 71 of 71 with it):
013b7ce4	split_unknown	-
013b7ce8	standin	-
013b7cec	standin	-
013b7cf0	standin	-
013b7cf1	standin	-
013b7cf2	standin	-
013b7cf8	standin	-
013b7cfc	standin	-
013b7d00	standin	-
013b7d04	standin	-
013b7d08	standin	-
013b7d0c	standin	-
013b7d10	standin	-
013b7d14	standin	-
013b7d18	standin	-
013b7d20	standin	-
013b7d21	standin	-
013b7d28	standin	-
Precedent: lines to `-` stand in EXPECTED_MOVES.tsv of the landed kit C_UITABLES_3 (859a72d11b). Other way: leave TABLE_ADD.tsv out; the 19 dead lines stay in reloc_bindings.tsv, the kit then passes with the present list (53 of 53), and README and its hint change. Proposal: take the 18 lines.
