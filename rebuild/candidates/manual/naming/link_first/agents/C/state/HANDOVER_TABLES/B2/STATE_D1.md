# D1: C_CTCTAB_4 (2026-12-25)

wt_cb3 and wt_cb3_t stand detached at b4b9f0ca55; the trials ran on wt_gen (dccc8b1962; the two differ only in log, claims, who.py and home_change.py). NOT built, not gated, nothing committed. Nothing of D1 runs.

## Inputs, in/C_CTCTAB_4 (old state with 49 rows: d1/bak/in_49rows)
- 59 rows, 19 headers (11 changed, 8 new), 23 tests. New rows: 004c7000 004c7820 004c8cf0 004cb780 005d8d50 005d9f50 0071b800 0071ee30 0079dc90 007eddf0. All claimed for C.
- HAND.tsv, HOME_CHANGE.tsv (004c6fb0, 0071b800; both on the MAY list), VT_GONE.tsv (2), DESCRIPTIVE.tsv (1 delete), OPEN_CALLERS.tsv (007275c0), LABELS, MANIFEST_RELABEL.
- Changed after the first check: 0071e180 on engine/CCountedPointer.h, 00779ca0 on engine/CExperienceDef.h, 0079d110 and 0079d360 with size settings for copies.

## Measured (57 rows together, then 004cb780 and 005d9f50 with their two parents: the same results, no table slot left with a made-up home)
- vtpre.sh 57 GATE2 OK, no line without VT_GONE; uckpre.sh 0 new differing copies, 0 NONAME; left: 006a3950 in 0079d360 (as at HEAD).
- d1/slots.py: 77 tables, 1,623 slots, lengths right (before the last two rows).
- d1/leaf.py: 57 of 57 own functions equal; no strong function in two files.
- local_models.py: 0 new models, OK.
- Tests: 57 PASS (d1/pt2.sh: also says whether a test needs the row's object; 21 do, 36 are models). Ten mistakes put in, every one found.
- Includers with the switches off: 153 rows, 0 differ (d1/eq.out).
- Test sources are made by d1/mktests.py.

## Next
- After C_CTCTAB_5 has landed: rebase_in.sh C_CTCTAB_4 81187dbf5fecd01195192dba5b349bbabddaed86 NEWHEAD, then all of the above again (vtpre, uckpre, d1/pt2.sh, slots, leaf, equiv_check).
- Census checks: done on the trial objects (d1/census.py, d1/chk.sh = newdef (definers out of the census), premiss, testinc, clash, names; slot0.py): 0 clashes, 0 pairs, 0 outside tests, no other definer of 004c6fb0 and 0071b800. Again on the built objects.
- Build (nv/line4.sh), pre-check, KIT.step6.txt, README, coordinator.

# D1: C_CTCPHYS_1 (inputs complete: in/C_CTCPHYS_1; working folder phys/)
22 rows, headers CTCPhysicsBase.h, CTCPhysicsStandard.h (changed), CTCPhysicsLight.h (new), 18 tests (phys/mktests.py), HAND, HOME_CHANGE (006b14f0), DESCRIPTIVE, LABELS, MANIFEST_RELABEL, OPEN_CALLERS (00725ef0, 00727200), NEW, MODEL, KIT, nh. README draft: phys/README_draft.md. All rows and headers claimed for C.
- Measured on wt_gen dccc8b1962: vtpre 22 OK; uckpre 0 new differing copies (3 NONAME lines: ~CTCPhysicsBase, whose name comes with this kit); 3 tables, 782 slots in 8 copies, 0 wrong; 22 own functions equal; 22 tests PASS (18 run the row's function), 24 mistakes put in and all found; local_models 0 new; 1,527 readers of the headers with the same text; census: no other writer of the three tables, no other definer; newdef, premiss, testinc, clash, slot0: 0.
- Overlap by name only: C_SIG_2 (008803e0 00880510 00880730) and C_R2PLAIN_5 (006af790) in lanes/CB4/in still list rows that the claims give to this kit.
- phys/try.sh, fin.py, leaf.py, pt.sh, callers.py, homes.py, bind.py measure it; phys/mutants2.py makes the second set of mistakes.
- Next: lands after C_CTCTAB_4; rebase, all checks again, build.
