# D2: C_CTCTAB_2, resume page (2026-12-25, head dccc8b1962)

## State
- 26 tables (tt/T2b.tsv = T2.tsv and CTCHaste 0x012423CC), 62 drafted rows, 19 headers (1 new). in/C_CTCTAB_2 is NOT filled, nothing built.
- Newest drafts: d2/src, d2/hdr; the same files stand in tt/t2/handsrc and tt/t2/hand/engine. tt/t2/out is older (run 1). Before my changes: tt/t2_out_old, tt/t2_hand_old. d2/mk2.py makes d2/src and d2/hdr again.
- Rows: 26 constructors, 26 deleting destructors (slot 0, thin), homes 007306c0 007311f0 007f59c0 006b0150 006b1450 006afbf0 006af790 006b14f0 (thin, turns pick-any, is on the MAY list), callers 007f98e0 008026a0.
- 0073af00 and 007865e0 of nv/ct2.rows are C_CTCTAB_5's: not in this kit.
- Checked with cl (tabver.py, d2/look.py): every own function as at HEAD; 25 of 26 tables right in every slot and in length with the kit's names. Open: 0x0125D2C4 slot 91.

## Open
1. 0x0125D2C4 slot 91: home 00880800 has a wrong name and wrong parameters; its callee 008803e0 too (callers 00880510, 00880730); needs a switch in CTCPhysicsBase.h (many includers).
2. Homes with stand-in names that the new code calls by the real one: 004b8920 (C_CTCLIST_1), 004db674 004db68f, 004db60e 004e1bbb, 00780000, 0070a7f0 007099e0, 004df9a0. Callers: d2/callers.txt.
3. Unused differing copy ??0COpinionSet (home 004538eb) in 00684420 (as at HEAD) and so in the thin 006866d0 (new there).
4. d2/OPEN_CALLERS.tsv: 00723450.

## Not checked
- Step 6b (strong definitions): stopped, the census is not complete. includers step and report.py of the table tool: not run. No tests, no predef.py, no overlap.py, no stagecheck.

## Next
Answers to the claims and names; the census complete; then `r2s/tabtool.sh tt/t2 tt/T2b.tsv` once more, tools/tokit.py tt/t2 C_CTCTAB_2 tt/T2b.tsv, HOME_CHANGE.tsv (006b14f0), pretest_ht.sh, vtpre.sh, uckpre.sh, overlap.py.

## Tools in d2/
tabs.py (every table read in Fable.exe -> tables.txt), try.sh ROW.. (one row at a time under the trial lock -> out/try.tsv, objects in obj/), look.py ROW.. (table and ??_G by address), copies.py OBJDIR (every copy against Fable.exe), sel.py OBJDIR (strong / pick-any), callers.py (all call sites and words -> callers.txt), shared.py (files shared with C_CTCTAB_4 and _5), ex.py ADDR..
