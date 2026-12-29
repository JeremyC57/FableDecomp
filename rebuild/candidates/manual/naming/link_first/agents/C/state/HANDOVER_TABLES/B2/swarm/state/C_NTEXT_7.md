# C_NTEXT_7 (lane 3): PREPARED after the cure of the check, only the build is left (waits for the order of main). Head 4c8d6bf941, 29 December
S=SCRATCH ; L=$S/lanes/CB3. Input $L/in/C_NTEXT_7 (38 src, 38 tests, 8 hdr, all tables, logs/), README $L/sh2/README_C_NTEXT_7.md (only BASESHA and GATEDSHA open), work folder $L/nt7.
- 38 rows. Left out: 00428d39 (landed in C_ACTIONDTOR_1), 005b43a2 (C_NR402_1 lands it; its text and test lie in $L/nt7/out_005b43a2).
- Headers: 8 diffs in swarm/hdr/C_NTEXT_7, accepted by the coordinator 06:10 (CThreadedFileManager.h with FABLE_FASTCALL as he asked). CTCHeroAttachableAppearanceModifiers.h is out. CTCInventoryClothing.h: C_NR402_1 has the same switch _ADDCLOTHINGTOTHING, whichever lands second drops the hunk. C_NHEAD_4 edits CTCInventoryAbilities.h too (OVERLAPS.tsv).
- 006637d0: /d2inlS20 allowed by the coordinator; Inline-budget line has both sizes (430 without, 444 with).
- 0041e6d3: 12 used copies cured (draft cr/tmp1/cp/out_b2/drafts/0041e6d3.cpp, Q02), 0 left; 2 unused as at HEAD. 8 local classes and 3 enums from headers, 29 stay (each tried: nt7/lc.log, reasons in the README). Test has a third own-object case (ASSIGN_SPELL_PC).
- 00862780: 13 of 15 local classes from headers, GetPPlayerCharacter (FableWin.exe calls it there). CTCCombat and CAnimateThing stay.
- Checks on the last texts (07:22 to 07:40): Fable.exe 38 EQUAL (logs/retail.tsv; nt7/retail.sh OBJDIR takes the hash of the unnamed namespace of 006637d0 from the object); copies used 12 -> 0, unused 9 -> 2, new 0 (nt7/uc_h.out, uc_n.out); chkkit in $L/sh2/nt7b: vtpre 38 OK, 38 tests PASS (d1/pt_C_NTEXT_7.log), lm / slots / hdrpol / sel / calltgt good, 6b 0 clashes and 1 HEAD debt (sd6b_t.out; sd6b.out compares with the older tree wt_gen, not to be used), callers 11 LOOK lines as before (other functions behind the rows); head pairs rc 0 with 1 pair, control rc 1; error control 657 / 622 (logs/ctl.log), the 35 others explained in the README; tracker 37 moves; readers 0 differ (logs/readers.txt).
- mv.py prints no byte comparison for 0041e6d3 (it cannot find the end of the function): use nt7/same.py. The switch FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33 there looks needless, but without it one byte differs.
- Tests come from nt7/tests1..4.py by `python3 nt7/mkt.py OBJDIR` (0041e6d3 by hand); error control `bash nt7/rt.sh OBJDIR ROW..`. Do NOT add the kit to hn/mkt.py (chkkit's mkt ends in a KeyError, that is right).
- nt7/trk.sh needs nv/vtp/C_NTEXT_7/t (made by vtpre) and applies bindings, descriptive lines, manifest names and labels.
## Next (FINISH)
1. If the head moved: nt7/hdr.py, nt7/tables.py, delete nv/vtp/C_NTEXT_7, `bash nt7/second.sh`.
2. Build line after the model of sh2/afterg1.sh (none written yet), ticket lane3. HEAD_PAIRS files, retail.tsv, copiesonly.tsv, ctl.log, readers.txt from in/.../logs into the kit's logs/; read KIT.pk5.txt; exekit.sh; close.sh.
Not run: build, pre-check, exekit, readaid.
