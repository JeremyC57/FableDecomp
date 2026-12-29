# C_NTEXT_7 (lane 3): PREPARED, waits for main's yes to the headers (swarm/hdr/C_NTEXT_7, 9 files), then the build. Head 4c8d6bf941, 29 December
S=SCRATCH ; L=$S/lanes/CB3. Input $L/in/C_NTEXT_7 (39 src, 39 tests, 9 hdr, all tables, logs/), README $L/sh2/README_C_NTEXT_7.md (only BASESHA and GATEDSHA open), work folder $L/nt7.
- 39 rows. Left out: 00428d39 (landed in C_ACTIONDTOR_1). The staged text in $L/ord/C_NTEXT_7 is older than in/, do not stage again.
- Text beyond the order: classes from shared headers in 36 rows; slot 77 of 00862780 is IsPlayerCharacter; new engine/CProfileManager.h; 006637d0 has /d2inlS20 (CATALOG_EDITS.tsv).
- Headers are written by nt7/hdr.py (diffs against the lane's head; run it again when the head moves) plus the new file. C_NR402_1 has the same text for CTCHeroAttachableAppearanceModifiers.h and CTCInventoryClothing.h, C_NENGINE_2 brings the same _EDIT switch, C_NHEAD_4 edits CTCInventoryAbilities.h too (OVERLAPS.tsv): C_NTEXT_7 first, or whichever lands first; the text is equal.
- Checks on the last texts: retail 39 EQUAL (logs/retail.tsv, by nt7/retail.sh OBJDIR, which puts the hash of the unnamed namespace into the leaf of 006637d0); copies 0 new, used 12 as at HEAD, all in 0041e6d3, unused 9 -> 7 (nt7/uc_h.out, uc_n.out); chkkit in $L/sh2/nt7b: vtpre 39 OK, 39 tests PASS, lm / slots / hdrpol / sel / calltgt good, 6b 0 clashes and 4 HEAD debt, headpairs rc 0 with control rc 1; callers: the 11 lines "LOOK" are other functions behind the row, 00b33ae0 has the new name; readers with the switches off 0 differ (logs/readers.txt); error control 586 / 562 (logs/ctl.log), not run on 0041e6d3.
- Tests come from nt7/tests1..4.py by `python3 nt7/mkt.py OBJDIR`; error control `bash nt7/rt.sh OBJDIR ROW..`. Do NOT add the kit to hn/mkt.py (chkkit's mkt ends in a KeyError, that is right).
- EXPECTED_ADD.tsv: 38 moves, measured by nt7/trk.sh on the trial tree with the kit's bindings, descriptive lines and relabels.
## Next (FINISH)
1. If the head moved: nt7/hdr.py, nt7/tables.py, delete nv/vtp/C_NTEXT_7, `bash sh2/chkkit.sh C_NTEXT_7 sh2/nt7b nohdr`.
2. Build line after the model of sh2/afterg1.sh (none written yet), ticket lane3. HEAD_PAIRS files, retail.tsv, copiesonly.tsv, ctl.log from in/.../logs into the kit's logs/; read KIT.pk5.txt; exekit.sh; close.sh.
Not run: build, pre-check, exekit, readaid.
