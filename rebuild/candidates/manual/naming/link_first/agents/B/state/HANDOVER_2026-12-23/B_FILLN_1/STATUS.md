# B_FILLN_1 (53 rows)
**What.** Fill, copy and resize helpers of vectors and deques take the names of their elements. Holds K3_7 (0x00CD2AE2 0x00F37970 0x00F37AD0 0x00CD3E7B 0x00CDBC50). Rows: rows.txt. New names: HAND.tsv.
**Names it closes (19, computed from the edits, not from a landing).** 0040e130 0059ab7c 005ba7f9 00656fab 008b2140 008b2580 00b28f60 00b82cc0 00c29580 00cd25e8 00cd2613 00cd2725 00cd2afd 00cd2e65 00cd2e90 00cd3625 00cdc000 00d34ec0 00f37ad0
**State.** edits proven one by one in a trial tree (row by row, objects kept). Outside copies none differ, vtpre OK, 0 tests failing. Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 53 of 53 rows PASS, none failing.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. After B_CALLERNAMES_4 use edits_after_B_CALLERNAMES_4.patch. edits.patch holds B_CALLERNAMES_4's change of 0x00CBFB7D as well and applies only before that landing. 2. Merge FullDecomp first (MAY lines stand there). 3. Build, pre-check, gate.
**Waits for.** B_CALLERNAMES_4 (0x00CBFB7D).
**Waiting for it.** K3_10, B_CUTSCENECOPY_1, B_STRONG_35 (its 0x00CBFB7D).
**Agreements and claims.** MAY list has 0x0049D380 0x00CD2AE2 0x00F37970 0x00CDBC50. 0x00CDBC50 and 0x00CD3E7B are claimed for B.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x00CD3E7B on the shared headers without the optimize("y") pragma gives the 27-byte constructor of 0x00CD2AE2 (30 before). 0x00C29580 needs toolset rtm-vs2003 and /EHsc /Gr /MD. 0x005C2AA9 and 0x005C2AD8 dropped, B_SHARED_1 landed them.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
