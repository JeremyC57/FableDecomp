# D1: C_CTCTAB_4 (2026-12-25)

wt_cb3 and wt_cb3_t stand detached at bc0e48e5c9; the trials ran on wt_gen (dccc8b1962; the two differ only in log, claims, who.py and home_change.py). NOT built, not gated, nothing committed. Nothing of D1 runs.

## Inputs, in/C_CTCTAB_4 (old state with 49 rows: d1/bak/in_49rows)
- 57 rows, 19 headers (11 changed, 8 new), 21 tests. New rows: 004c7000 004c7820 004c8cf0 005d8d50 0071b800 0071ee30 0079dc90 007eddf0. All claimed for C.
- HAND.tsv, HOME_CHANGE.tsv (004c6fb0, 0071b800; both on the MAY list), VT_GONE.tsv (2), DESCRIPTIVE.tsv (1 delete), OPEN_CALLERS.tsv (007275c0), LABELS, MANIFEST_RELABEL.
- Changed after the first check: 0071e180 on engine/CCountedPointer.h, 00779ca0 on engine/CExperienceDef.h, 0079d110 and 0079d360 with size settings for copies.

## Measured on all 57 rows
- vtpre.sh 57 GATE2 OK, no line without VT_GONE; uckpre.sh 0 new differing copies, 0 NONAME; left: 006a3950 in 0079d360 (as at HEAD).
- d1/slots.py: 77 tables, 1,623 slots, lengths right; two slot 0 homes with made-up names (004cb780, 005d9f50).
- d1/leaf.py: 57 of 57 own functions equal; no strong function in two files.
- local_models.py: 0 new models, OK.
- Tests: 57 PASS (d1/pt2.sh: also says whether a test needs the row's object; 21 do, 36 are models). Ten mistakes put in, every one found.
- Includers with the switches off: 153 rows, 0 differ (d1/eq.out).
- Test sources are made by d1/mktests.py.

## Next
- After C_CTCTAB_5 has landed: rebase_in.sh C_CTCTAB_4 81187dbf5fecd01195192dba5b349bbabddaed86 NEWHEAD, then all of the above again (vtpre, uckpre, d1/pt2.sh, slots, leaf, equiv_check).
- With the full census: newdef.py, predef.py, defown.py, premiss.py, testinc.py; other definers of 004c6fb0 and 0071b800 (CENSUSTEXT).
- Build (nv/line4.sh), pre-check, KIT.step6.txt, README, coordinator.
