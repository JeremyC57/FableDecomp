# C_GETSUBDEF_2: BUILT at 6abb1be221, stage sha 4ac6fd0b75aeb41beb81a40aeb332ddb79edb54f, 16 files, 8 rows (28 December, 23:54 UTC)
Next: main reads, then the gate. Kit folder codex_review/kits/C_GETSUBDEF_2; do not touch it, lanes/CB3/b/C_GETSUBDEF_2 or runb_C_GETSUBDEF_2 until it has landed. Logs: lanes/CB3/sh2/buildgs2.out, fin_C_GETSUBDEF_2.log, close_C_GETSUBDEF_2.out, C_GETSUBDEF_2.pb.log.
After the build: five dead stand-in lines taken out of three tests (altstage: 00417a58 _wcscmp; 00859ef0 _atan2 _fmod; 00cbfb7d __chkstk _strncmp; the C library has them), swaptests.py, then the pre-check with all 8 tests again. If mkt.py writes the tests again, these lines come back. Texts before: C_GETSUBDEF_2.work/tests_built.
stagecheck's NEW 1 (GetAllThings of 00859ef0) is not new: HEAD's object in the same folder has the same difference; only the folder's hash in the name differs.
Below: the state before the build.
# C_GETSUBDEF_2: state (lane 3, base 6abb1be221 = PIN and wt_cb3_t; cured 28 December 23:25)
READY TO BUILD, no question holds it. No shared header, no flag, no HOME_CHANGE, no table edit.
Input: lanes/CB3/in/C_GETSUBDEF_2 (8 src, 8 tests, BASE.tsv = sha1 of HEAD's files, equal to 6abb1be221; hand_fix.py drops the HAND.tsv line of the unnamed namespace of 00859ef0, whose hash is the folder's: chkkit.sh runs it after hand.py). README: lanes/CB3/sh2/README_C_GETSUBDEF_2.md, only BASESHA, GATEDSHA, @ACCESS@ open (filled by the line).
## Cured after the check
- 004085f0, 00408820: local CControlsDef replaced by engine/CControlsDef.h (FABLE_RETAIL_CONTROL_SCHEME_PASS32). 00859ef0: local CMeleeCombatKnockdownEffects and CMeleeCombatAbilityDef replaced by their headers (FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27); CTCCreatureHitNotification stays local (its header has no StatGetInterfaceType: C2039 in CThing.h 500), comment corrected.
- README: table of local classes, 256 cases, copies of 00b26360 that the mode at the end changes (trial without the mode: cure/try_b26.log), section 5 with the 20 rows of the order that are not here, two more reasons in the control.
## Build (FINISH)
1. ticket lane3; if PIN has moved: basesame.py wt_cb3_t in/C_GETSUBDEF_2, delete nv/vtp/C_GETSUBDEF_2 and run chkkit.sh again (`flock -s head3.lock .. chkkit.sh C_GETSUBDEF_2 sh2/gs2 nohdr`).
2. disk 2,300 MB free at least (lane 4 may build too); rm -f lanes/CB3/sh2/fings2.done; nohup setsid bash lanes/CB3/sh2/aftergs2.sh & (out: sh2/buildgs2.out, sh2/fin_C_GETSUBDEF_2.log, sh2/fings2.done)
3. copy C_GETSUBDEF_2.work/HEAD_PAIRS.tsv into the kit's logs/, then sh2/close.sh C_GETSUBDEF_2.
## Results on trial objects, all at 6abb1be221 (chkkit.sh whole, sh2/gs2; then C_GETSUBDEF_2.work)
- vtpre: 7 OK, 00cbfb7d BETTER; own functions equal 8 of 8 (sh2/gs2/leaf.out); class tables 3, 34 slots, to look at 0 (slots.out).
- Copies: used and different HEAD 60, now 54, new 0; unused 11 and 8, new 0 (ut_h.out, ut_n.out). calltgt NEW 1 = GetAllThings of 00859ef0, new only by the folder's hash of the unnamed namespace.
- 6b: 0 clashes, 12 HEAD debt (sh2/gs2/sd6b_t.out); headpairs rc 0, 12 pairs (headpairs.log); newdef 0 clashes, testinc 0, lm 0 new, hdrpol 0, callers 0.
- Tests: 8 of 8 PASS (d1/pt_C_GETSUBDEF_2.log). Seven need the object; 00859ef0 includes its source.
- Error control repeated for the changed rows: 004085f0 31/31 and 13/10, 00408820 12/12 and 13/10 (cure/ctl_new.log), 00859ef0 38/38 (inc_ctl.log; its error 38 is now a wrong member read, the layout stands in the shared header). The other rows: ctl.log, ctl_64b.log (newer for 0064bfba, 00b26360), sources unchanged since.
- mkt.out in sh2/gs2 ends in a KeyError: expected, this kit's tests are written by C_GETSUBDEF_2.work/mkt.py.
- Trap: a test that includes the row's source needs ROW.cpp beside it, else cl.exe spins (rt2.py does not put it there; kit_tests2.py does).
## For later kits
C_NFAULT_1 (00cbfb7d), C_WSCRIPT_5 (0051fd80), C_NR402_3 (00b26360), C_NCURE_17 (004085f0 00417a58 00859ef0), C_NHEAD_4 (00408820) take these texts and tests. C_GETSUBDEF_4: 0057ff92 005935c4 006ae320 005850fd 00646dbd.
Test texts: C_GETSUBDEF_2.work/bodies.py, cbf.py, b859.py, gen_b26.py; mkt.py writes them.
