# D1: C_CTCTAB_4 (2026-12-25, head dccc8b1962)

Trees wt_cb3 and wt_cb3_t stand at dccc8b1962 (detached). Nothing of D1 runs. NOT built, not gated, nothing committed.

## Done
- Inputs: 49 rows, 19 headers (11 changed, 8 new; NEW lists exactly the 8). Every row and header is claimed for C. HAND, HOME_CHANGE, LABELS, MANIFEST_RELABEL fit the head.
- Added: in/C_CTCTAB_4/VT_GONE.tsv (one line, tried with vtbetter.py), OPEN_CALLERS.tsv (4 callers).
- Headers CTCActionUseWindow, CTCDExperienceOrb, CTCBulletTime edited: with the switches off the text is token for token the head's (153 including rows and their tests, 0 differ; 22 rows outside the kit differed in spacing before). Old copies: d1/bak.
- After that edit, all with the vtgate2.py of dccc8b1962: vtpre.sh 49 of 49 GATE2 OK; uckpre.sh 0 new differing copies, 0 NONAME; pretest_ht.sh 49 PASS (most tests are models of their own and never see the row's object).
- Own reading (d1/slots.py): 64 tables, 1,517 slots, every length right, 57 tables with every slot under its landed or new name; in the other 7 only slot 0 has a home with a made-up landed name.
- Own functions (d1/leaf.py): 49 of 49 equal Fable.exe; call and data targets right except literals (string and float constants, 6, not looked up).
- README draft corrected: readme_ctab4.md. Capital words in it are filled at the build.

## Waits for a decision
1. 0x0071B800: real name ??0CMessageOnMorphChanged@NTCMessages@@QAE@XZ; still writes 0x01265BB0 short under the global class name. Draft d1/draft/0071b800.cpp (thin row of 0x0071E130; 18 bytes right, tables OK). Needs its place in the kit, HOME_CHANGE strong -> pick-any with the MAY list (inline_places.py: FOUND in 0x0071E130), its line in descriptive_names.tsv taken out.
2. 0x007EDDF0: calls 0x00843610 under the name of another class, as 0x007EDCD0 did.
3. Homes 0x004C7000, 0x0079DC90, 0x0071EE30 (deleting destructors, made-up landed names) and 0x004C7820 (parameter type).

## Next
- After C_CTCTAB_5 has landed: tools/rebase_in.sh C_CTCTAB_4 81187dbf5fecd01195192dba5b349bbabddaed86 NEWHEAD, then vtpre, uckpre, pretest_ht, d1/slots.py, d1/leaf.py again.
- With a complete census: CB2/tools/newdef.py, predef.py, defown.py, premiss.py, testinc.py; the search for other definers of 0x004C6FB0 (CENSUSTEXT in the README).
- Then build (nv/line4.sh), pre-check, KIT.step6.txt, README, coordinator.
