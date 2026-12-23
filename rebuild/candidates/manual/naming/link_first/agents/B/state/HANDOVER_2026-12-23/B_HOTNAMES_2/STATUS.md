# B_HOTNAMES_2 (35 rows)
**What.** Animation, lip-sync and mesh data functions get their real names, with their callers. Rows: rows.txt. Names: HAND.tsv. Header: engine/C3DAnimationInfo.h, one add-only opt-in.
**State.** Built on b56242c67a with the stock builder: 35 rows proven, tracker, 35 tests PASS, step 5, 4c, 4d, 7c and the 6b pre-check passed (CHAIN_OK). `built/` is the finished kit folder.
edits.patch applies to 28533024df06a3550a12d6464270ea6bd5992ef9 (`git apply --check` done).
**Last stop.** land_check's pre-check stopped at its flags step: the kit's CATALOG_EDITS.tsv lacked `00a6f1d0 CompilerFlags - -> /O2 /Oy /W3 /Gr`. The line is added now, here and in built/.
**NOT run.** The pre-check after that repair, and the gate itself. No gate step has ever run on this kit.
**To do.** 1. Rebuild on the newest FullDecomp, or take built/ if no row changed. If you rebuild, the build writes only Module lines into CATALOG_EDITS.tsv; add the flags line by hand (fix.py of B_BANKTREES_1 shows how).
2. land_check pre-check. 3. Gate. 4. README.tmpl has the marks @M@ @C@ __BASE__ __GATED__; README.md is the filled copy.
**Hand lines.** PK_DEBT.tsv: two of its lines (00a4aa10, 00a4aa70, copy of 00a49c60, emitter 00a495f0) are added by hand; the builder does not count them. T3_ADD.tsv in built/ belongs to them.
OPTION_S: 00a2d770 and 00a2d650; 00a23f30 00a26830 00a26aa0 -> 00a26ad0; 00a38080 -> 00a37360; 0052c610 -> 00523540.
**Claims.** 0052c610, 00523540, engine/C3DAnimationInfo.h and the rows of rows.txt.
**Waiting for it.** None known at A or C, but 00523540 goes back to A's editor ED2 after landing.
**Agreements.** 0042aab3: the 43-byte form stands in Fable.exe only at other addresses, so it counts as open work, not as retail's; its home is not turned.
**Tools.** ../tools_B6 (chain, step 5 with debtobj.sh, usedleft.py, extcure.py).
**Cures and failed trials.** 00a2def0 on stlport/fable_map.h, fable_string.h and engine/CMeshDataBank.h: match, cures the used copy of 00429950.
0042aab3's copy: `extern template` gives DIFFER(665v668). 00a373b0's outside copy of 00a38080 stays (DIFFCOPY_OK.txt), open work.
