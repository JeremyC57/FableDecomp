# B_LAST_1 (16 rows)
**What.** The last single names of the original lists that B could close alone. Rows: rows.txt. Names: HAND.tsv.
**State.** Built at afa6ec796c: BUILD_OK, 16 rows proven. **All pre-gate checks passed on 2026-12-23 at 22:29** (leafeq, copies, tests, step 5, 6b, pre-check, 7b, orphans). The gate was then held back because the work ended.
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (see the file).
**Stopped last.** The gate's step 4 at 22:22: 15 of 16. 0x00C5C130's `// Retail-asm:` line named no instruction, so purity.py graded it not genuine. HEAD's full evidence line is back (comment only, in the patch); puritypre.py is clean.
**NOT run.** A full gate with the corrected line. No gate has passed.
**To do.** 1. Build on the newest FullDecomp (or take the text as it is), checks, gate. 2. Correct the README's count of closed names: it says 9, EXPECTED_MOVES.tsv holds 6. 0x00C3D0D0, 0x00C466B0, 0x00C466C0 and 0x00C5C130 are in the README and not in the moves; 0x00BD91C0 is in the moves only. A name counts as closed only when EXPECTED_MOVES.tsv holds its move.
**Waits for.** Nothing.
**Claims.** The rows of rows.txt; one new header, engine/CCharString_TextEqualsExpanded.h (in the patch; the builder writes no FILES.tsv line for it, tools/fix.py does).
**Waiting for it.** None known.
**Agreements.** The owner's rule on compiler-generated destructors (EXTRA_RULES, four conditions) covers 0x00BD91C0 and 0x00BD9200; the README cites all four.
**Cures.** NOHOME_BOOK.tsv has one line: 0x00BD9250 keeps an unused inline copy under the old stand-in name of 0x00BD9200, equal to retail there (a 3d orphan stop without the line). 0x0090BA20 and 0x0090BA50 were taken out: they need 0x0090AA40 and 0x0090B160 in the same kit (../plans/B_DATAGRAMM_1).
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
