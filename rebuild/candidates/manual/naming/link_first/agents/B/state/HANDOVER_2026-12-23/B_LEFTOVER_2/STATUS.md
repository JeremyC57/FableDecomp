# B_LEFTOVER_2 (43 rows)
**What.** push_back of thing pointers and nine small groups; the last build closed 22 names (EXPECTED_MOVES.tsv). Rows: rows.txt. Names: HAND.tsv.
**State.** The older text was built at 1a7056a8a3 (39 rows, BUILD_OK). Four rows are newer than that build: 0x00491AD2, 0x00431102, 0x0043314A and 0x00675E20's last text. Each of the four is a match in a trial compile, tests of the two new rows pass. **The 43 rows have never been built together.**
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (no flag changes).
edits_after_B_LEFTOVER_1.patch is the same kit for a tree that has B_LEFTOVER_1 already (0x00675E20 is in both kits); use this one after that landing.
**Stopped last.** Step 6b on the older build: 0x00403C60 against a strong copy in 0x00491AD2, and 0x00431020 against a strong copy in 0x00675E20. Both are cured in the text (0x00491AD2 joined the kit; 0x00675E20's six Transfer specializations are `inline`).
**NOT run.** The build of the 43 rows, every check after it, the gate. EXPECTED_MOVES.tsv, OPTION_S.tsv, PK_DEBT.tsv and RESIDUAL_OK.tsv come from the 39-row build: make them new.
**To do.** 1. Land B_LEFTOVER_1. 2. Run tools/l2order.sh and tools/log.py again on the new tree (logs/ORDER_LINK.txt, logs/EMU_VALID.txt). 3. Build, checks, gate. 4. README: it counts 20 names; the moves also hold 0x00A662A0 and 0x00A66450.
**Waits for.** B_LEFTOVER_1.
**Claims.** The rows of rows.txt, engine/CRegion.h, engine/CTCHeroOnlineScoreboard.h (add-only opt-ins). A gave 0x00431102 and 0x0043314A for this kit.
**Waiting for it.** None known.
**Agreements.** A enters the link_order_first pairs at the landing; keep them in the README. A specialization with a body in a row (0x0064A3ED) keeps A's five conditions (README). The override covers 15 unused copies: 12 outside the kit, 3 in 0x00675E20.
**Cures and failed trials for 0x00675E20** (retail 1912 bytes): the used CDefString copy is cured and equals retail. The unused copies for long, unsigned long and bool have 61, 61, 63 bytes, their homes 65, 65, 67; only the zero store of the traits object is missing. Tried: FABLE_RETAIL_CPERSISTTRAITS makes two copies equal, but the function has 2012 bytes; a stored zero in one body 1920; the body of engine/CPersistContext.h 724; the copies in the row's own setting have 68, 68, 70. Current form: long, unsigned long, bool under `s on, y off`, CDefString under `s on`.
0x0064A3ED: `extern template` gives 104 bytes (retail 99); `#pragma optimize("", on)` at the end changes 0x00656197's shared push_back too.
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
