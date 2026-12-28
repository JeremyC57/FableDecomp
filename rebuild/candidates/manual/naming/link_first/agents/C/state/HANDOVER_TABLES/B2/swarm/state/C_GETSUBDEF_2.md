# C_GETSUBDEF_2: state (lane 3, base a682da34d1 = PIN and wt_cb3_t)
READY TO BUILD, no question holds it. No shared header, no flag, no HOME_CHANGE, no table edit.
Input: lanes/CB3/in/C_GETSUBDEF_2 (8 src, 8 tests, BASE.tsv = sha1 of HEAD's files, equal to a682da34d1; hand_fix.py drops the HAND.tsv line of the unnamed namespace of 00859ef0, whose hash is the folder's: run it if hand.py runs again). README: lanes/CB3/sh2/README_C_GETSUBDEF_2.md, only BASESHA, GATEDSHA, @ACCESS@ open (filled by the line).
## Build (FINISH)
1. ticket lane3; if PIN has moved: basesame.py wt_cb3_t in/C_GETSUBDEF_2, delete nv/vtp/C_GETSUBDEF_2 and run chkkit.sh again.
2. rm -f lanes/CB3/sh2/fings2.done; nohup setsid bash lanes/CB3/sh2/aftergs2.sh & (out: sh2/buildgs2.out, sh2/fin_C_GETSUBDEF_2.log, sh2/fings2.done)
3. copy C_GETSUBDEF_2.work/HEAD_PAIRS.tsv into the kit's logs/, then sh2/close.sh C_GETSUBDEF_2.
## Results on trial objects
- vtpre: 7 OK, 00cbfb7d BETTER (nv/vtp/C_GETSUBDEF_2.txt); own functions equal 8 of 8, same bytes and references as HEAD (C_GETSUBDEF_2.work/leaf.out); class tables 3, 34 slots, to look at 0 (slots.out).
- Copies: used and different HEAD 60, now 54, new 0; unused 11 and 8, new 0 (ut_h.out, ut_n.out; the GetAllThings of 00859ef0 looks new only by the hash of the unnamed namespace, the same in calltgt.out NEW 1).
- 6b: 0 clashes, 12 HEAD debt (sh2/gs2/sd6b_t.out); headpairs rc 0, 12 pairs (headpairs.log); chk: NEWDEF 0 clashes, testinc 0; includers outside 0; lm 0; hdrpol 0; callers 0.
- Tests: 8 of 8 PASS (d1/pt_C_GETSUBDEF_2.log). Seven link the object; 00859ef0 includes its source (its object calls a function of an unnamed namespace). Error control: ctl.log, ctl_64b.log (newer for 0064bfba and 00b26360), inc_ctl.log.
- Trap: a test that includes the row's source needs ROW.cpp beside it, else cl.exe spins (rt2.py does not put it there; kit_tests2.py does).
## For later kits
C_NFAULT_1 (00cbfb7d), C_WSCRIPT_5 (0051fd80), C_NR402_3 (00b26360), C_NCURE_17 (004085f0 00417a58 00859ef0), C_NHEAD_4 (00408820) take these texts and tests.
Test texts: C_GETSUBDEF_2.work/bodies.py, cbf.py, b859.py, gen_b26.py; mkt.py writes them.
