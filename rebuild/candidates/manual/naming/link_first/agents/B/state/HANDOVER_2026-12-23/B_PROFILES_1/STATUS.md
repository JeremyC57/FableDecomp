# B_PROFILES_1 (6 rows)
**What.** GetProfileNames 0x005955AB and its three callers stand in one source; CEventExpressionPerformedTo's constructor 0x0084B010 comes from the class's header. Rows: rows.txt. Names: HAND.tsv.
**State.** An older text was built at 0abbb9031a (BUILD_OK). 0x00596CCE's text (the whole unit's source) is newer: all six rows are relocation matches in trial compiles, landed tests pass, 156 references checked, none wrong. **The new text has never been built.**
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (/GS for 0x00596CCE 0x00597006 0x00599D5C).
**Stopped last.** Step 5 on the older build: std::_Destroy<CWideString*> in 0x00599D5C, a copy without a home that is reached. The new text no longer needs the booking (NOHOME_BOOK.tsv has only its two addr: lines).
**NOT run.** The build of the new text and everything after it.
**To do.** 1. Judge the open point below. 2. Build, checks, gate. 3. README: it counts 3 names, the older build's EXPECTED_MOVES.tsv holds 2 (0x00593666 is not in it).
**Open point, not settled.** selpick.py lists ten landed objects OUTSIDE the kit that use a 30-byte copy of ~vector<CWideString> (home 0x00412130, 49 bytes): 0044c72b 00599e3f 005b8743 005b76d1 005ce0e6 00598463 005cd6b7 005d1f0c 00598a1c 005ad571. The home is pick-any at HEAD and the kit does not change it, so I took them for old debt, but step 6b has not confirmed it. If the kit needs an override for them, the owner's rule applies: fix them.
**Waits for.** Nothing.
**Claims.** The rows of rows.txt, engine/NEntityEvents_CEventExpressionPerformedTo.h (add-only switch).
**Waiting for it.** None known.
**Agreements.** Owner: a used differing copy is fixed unless retail has it under that name; no instruction tricks and no DIFFCOPY line for it. A: the five conditions for a specialization with a body in a row (README).
**Cures.** The unit is size code, the homes are speed code. The seven bodies are written as `template<> inline` between `#pragma optimize("", on)` and `("s", on)`; map::operator[] equals its home with FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE and _BOUNDS_BODY_PASS22; the helpers with FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26. All eight copies of the README's table are cured.
**Failed trials.** Declarations alone: 838, 540, 228 bytes (retail 824, 546, 227). `#pragma optimize("", on)` at the end of the unit: 822 and 544, and other copies then differ.
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
