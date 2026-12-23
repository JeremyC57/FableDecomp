# B_CHUNKEDFILE_1 (85 rows)
**What.** The chunked file classes have right class tables and one name for each function. The last build closed 24 names (EXPECTED_MOVES.tsv). Rows: rows.txt. Names: HAND.tsv.
**State.** Built at 877aa734e5: BUILD_OK, 85 rows proven, no line left. 0x00AA8D50's text is newer than that build and is a match in a trial compile; a new build with it was queued and did not start.
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (four thin rows get /GS).
**Stopped last.** Its check run was stopped by hand at leafeq (the kit went back for 0x00AA8D50); no check has failed on the present text.
**NOT run.** The build with 0x00AA8D50's new text; on the present text no kit check, no pre-check, no gate. Call targets on trial objects: 372 references, none wrong.
**To do.** 1. Build. 2. OPTION_S.tsv needs the eight lines of OPT_OUT.tsv (tools/fix.py). 3. Checks, gate. 4. README: it counts six names as closed, the moves hold 24; say which stand on the original lists.
**Known notes for the gate report.** selpick.py prints two STOP lines, 00b05a90 and 005aceda (CCharString(const char*, long)): their home 0x0099EBF0 stays strong, as at HEAD.
**Waits for.** Nothing.
**Claims.** The rows of rows.txt, engine/CChunkedFileSuperChunk.h, engine/C3DMeshFilePartitionChunk.h (add-only opt-ins). 0x00ABC7B0 and 0x00ABC890 are in the kit.
**Waiting for it.** None known. 0x00ABECF0 is a later row of the same family (draft in ../plans/B4_DRAFTS).
**Agreements.** 0x00AA7370 has a class of its own, so 0x00AA75C0's name stays open (README). 00ac5190 and 00ac56f0 wait for C_ENGNAMES_1; 00aa46b0 00aa4710 00aa49f0 wait for C's rename of 0x00AA49D0.
**Cures.** The deleting destructors beside the class tables equal their homes when every class declares its virtual functions in slot order, and when the destructor is a written empty one exactly where retail stores the class table (README names the rows).
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
