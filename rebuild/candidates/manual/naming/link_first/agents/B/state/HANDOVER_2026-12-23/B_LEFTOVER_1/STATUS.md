# B_LEFTOVER_1 (56 rows)
**What.** Homes and callers of the original lists that no other kit holds. 40 names close (EXPECTED_MOVES.tsv), 16 of them on the original lists. Rows: rows.txt. Names: HAND.tsv.
**State.** Built at 9e5bfcbc07: BUILD_OK, 56 rows proven, no residual stop.
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (one line: 0x00AE3C30 gets /Gr /GS).
**Stopped last.** The check for new unused copies: 0x00675E20 had been built with the text of B_LEFTOVER_2 by mistake. The patch here has B_LEFTOVER_1's own text again (it compiles to a relocation match).
**NOT run after that.** The checks (kit tests, step 5, 6b, 3d orphans, 7b, pre-check) did not run again on it. No gate has ever run on this kit.
**To do.** 1. Build again on the newest FullDecomp. 2. All checks, then the full gate. 3. Correct the README: it counts 41 names and lists 0x009D49B0 and 0x00C26580, which EXPECTED_MOVES.tsv does not hold; 0x00592D0A is in the moves and not in the README. __BASE__ and __GATED__ are to be filled in.
**Waits for.** Nothing open. Land it BEFORE B_LEFTOVER_2.
**Claims.** The rows of rows.txt; engine/CIDrawEnvironment.h, CMeshBankManager.h, CTCInventoryQuests.h, CWorld.h (CWorld.h belongs to A's ED1: here only one comment changes).
**Waiting for it.** B_LEFTOVER_2.
**Agreements.** Owner's rule of 2026-12-23: a USED copy that differs from its home stays only if retail has it under that name (inretail.py), else it is fixed. The override (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt) is needed for 15 UNUSED copies outside the kit only: five of 0x0057F5E1, ten of 0x00471A09. 0x0047200D 0x00472033 0x00472038 belong to B7's kits.
**The four cured copies** (used, different at HEAD, not in retail; README part 1 has the table):
- 0x00AE3C30: /Gr /GS, FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD, and vector<long>::_M_fill_insert only declared. The copy equals 0x009B71B0 (248 bytes; 251 at HEAD). The function itself matches with and without the flags.
- 0x00722270, 0x007222B0, 0x00728D10: see the table; each function keeps its retail bytes.
**Failed trials.** 0x006B6180: the texture arrays assigned one by one, and loops that end with `!=`, do not match. 0x005359D0 (another vector home) needs __fastcall helpers in size-mode files; not started. 0x00B97CB0 was taken out: 0x00B97E90 still binds the old name (goes with K3_10; text in ../plans/B4_DRAFTS).
**Open points.** 0x00625ED0's new copies and the five 0x0061A8A0 rows are booked in PK_DEBT.tsv; OPTION_S.tsv needs the lines of OPT_OUT.tsv (006b5b80 006b6590 012116d7), tools/fix.py adds them.
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
