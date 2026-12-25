# D1 state, newest first
- C_SCRIPTSLOTS_1 IS BUILT at 2a66e18424, stage sha 72174b3bd4b300c11a0e9c1474f95b442244e8e9, pre-check PASS, not gated, nothing committed. 87 rows, 24 headers. Folder closing/ is ready.
  Tools: gen5.py (rows + hdr, then pin.py), try.sh, leaf.py, hand.py, gone.py, mutants2.py, mkreadme.py -> README_draft.md; build: d1/line.sh C_SCRIPTSLOTS_1 script1/README_draft.md "TITLE".
  00d8f6d0, 00dd94f0, 00e0d6a0, 00e1bc70, 00f081e0, 00cdec30's test are written by hand (gen5 does not touch them).

# D1: C_CTCTAB_4 (2026-12-25)

C_CTCTAB_4 IS BUILT at 708b09973c, stage sha d50fe358f88e908a845e96dc2c81b73f4105bdc9, kit folder codex_review/kits/C_CTCTAB_4; pre-check PASS, not gated, nothing committed. Logs C_CTCTAB_4.*, d1/finkit4.out, d1/post4.out (d1/post.sh KIT = checks on built objects). Before the build 0071e180 moved onto the shared CMeshMorphSet (header policy stop). wt_gen stands at 62c3b91dd7. Nothing of D1 runs.
C_CTCPHYS_1 IS BUILT at 1e7dee9a42, stage sha ec1a76595712f12d27685dd0198595ed8ec9d48e; pre-check PASS, not gated, nothing committed. Logs C_CTCPHYS_1.*, d1/finkitp.out, d1/postp.out.
C_CTCTAB_4 passed its gate; C_CTCPHYS_1 is with C: do not touch. Next: kit C_SCRIPTSLOTS_1 (SCRIPT order 1, 31 tables), folder script1/

## Inputs, in/C_CTCTAB_4 (old state with 49 rows: d1/bak/in_49rows)
- 61 rows, 19 headers (11 changed, 8 new), 25 tests (d1/mktests.py, d1/mktests_n2.py). New rows: 004c7000 004c7820 004c8cf0 004cb750 004cb780 005d8c90 005d8d50 005d9f50 0071b800 0071ee30 0079dc90 007eddf0. All claimed for C.
- HAND.tsv, HOME_CHANGE.tsv (004c6fb0, 0071b800, 004cb750, 005d8c90; all on the MAY list), VT_GONE.tsv (2), DESCRIPTIVE.tsv (3 deletes), CATALOG_EDITS, ORACLE_EDITS, EDITS (empty, for the README tool), OPEN_CALLERS.tsv (007275c0), LABELS, MANIFEST_RELABEL.
- Changed after the first check: 0071e180 on engine/CCountedPointer.h, 00779ca0 on engine/CExperienceDef.h, 0079d110 and 0079d360 with size settings for copies.

## Measured on all 61 rows (d1/all4.sh KIT, one command; result d1/all_C_CTCTAB_4.out)
- vtpre 61 GATE2 OK; uckpre 0 new differing copies, 0 NONAME; left: 006a3950 in 0079d360 (as at HEAD).
- 85 tables, 1,639 slots right; 61 of 61 own functions equal; no strong function in two files; local_models 0 new.
- Tests: 61 PASS, 25 need the row's object, 36 are models. Twelve mistakes put in, every one found.
- newdef, premiss, testinc, clash: 0; slot0: two lines, no fault (OnAppearanceDraw, __purecall).
- Includers with the switches off: 153 rows, 0 differ (d1/eq_n.out; old tree d1/old62).

## Next
- Rebased: 81187dbf5f -> 62c3b91dd7, nothing to merge. Objects of the old head stand aside in nv/vtp_dccc8b, homeobj_dccc8b, phys/try/head_dccc8b.
- Build order (on B2's word): C_CTCTAB_4 first, then C_CTCPHYS_1, both in wt_cb3: `bash d1/line.sh C_CTCTAB_4 $L/readme_ctab4.md "TITLE of the README"`.
- Census checks: done on the trial objects (d1/census.py, d1/chk.sh = newdef (definers out of the census), premiss, testinc, clash, names; slot0.py): 0 clashes, 0 pairs, 0 outside tests, no other definer of 004c6fb0 and 0071b800. Again on the built objects.
- Build (nv/line4.sh), pre-check, KIT.step6.txt, README, coordinator.

# D1: C_CTCPHYS_1 (inputs complete: in/C_CTCPHYS_1, 30 rows; C_CTCPHYS_2 went into it. State with 22 rows: d1/bak/phys_22rows)
30 rows, 5 headers (CTCPhysicsBase, Standard, Controlled, Navigator changed, CTCPhysicsLight new), 26 tests (phys/mktests.py, phys2/mktests.py), all record files; OPEN_CALLERS empty. README draft: phys/README_draft.md. All rows and headers claimed for C.
- Measured on wt_gen 62c3b91dd7 (d1/all4.sh C_CTCPHYS_1, result d1/all_C_CTCPHYS_1.out): vtpre 30 OK; uckpre 0 new differing copies (3 NONAME lines: ~CTCPhysicsBase, whose name comes with this kit); 5 tables, 1,178 slots in 12 copies, 0 wrong; 30 own functions equal; 30 tests PASS (26 run the row's function), 30 mistakes put in and all found; local_models 0 new; 1,527 readers of the four changed headers with the same text; newdef, premiss, testinc, clash, slot0: 0; census: no other writer of the five tables, no other definer.
- Overlap by name only, stale lists in lanes/CB4/in: C_SIG_2 (008803e0 00880510 00880730), C_R2PLAIN_5 (006af790), C_R2PLAIN_4 (00726750).
- Build line, only on B2's word, right after C_CTCTAB_2: `bash d1/line.sh C_CTCPHYS_1 $L/phys/README_draft.md "class tables of the physics components CTCPhysicsBase, CTCPhysicsStandard, CTCPhysicsLight, CTCPhysicsControlled and CTCPhysicsNavigator"`; it moves wt_cb3 and wt_cb3_t to the newest head first. Then finkit.sh by hand.
