# B4 state (2026-12-22, evening)
Order from main: DSHOW_1, VECCLEAR_1, DATAVALUES_1, TREEIT_2, SALREVERB_1, TREEITER_1. TREEIT_1 landed; SCALAR_READERS and RANGEHOMES with A / landed (folders frozen).
| Kit | Folder | Rows file | State |
|---|---|---|---|
| B_DSHOW_1 | k_ds | rows_ds (23) | 00a3bd00 + 00caaac0 taken out (vtgate2 verdict, VT_QUESTION.md; no VT_ACCEPT lines until the owner decides). MOVES_FIXED 28 |
| B_VECCLEAR_1 | k_vc | rows_vc (27) | build needs B4_CATALOG_EDITS (bt.sh sets it when KDIR/RB exists). After post: k_vc/chain.sh runs the three 6b tests, results into README at __REFTEST__, then seqR2.sh |
| B_DATAVALUES_1 | k_dv | rows_dv (27) | built; checks + gate + inc tests |
| B_SH_TREEIT_2 | k_ti | rows_ti (16) | built; checks + gate |
| B_SALREVERB_1 | k_sa | rows_sa (11) | header claimed; inc tests 01216730 01216230 |
| B_TREEITER_1 | k_te | rows_te (26) | all rows match, no header edits |
Tools: tools/bt.sh KDIR KIT ROWS N (update w2, fill census, build), tools/wq.sh KDIR KIT [inc] (checks + gate on $W), tools/inc.sh KIT (include rows), tools/wmoves.sh KDIR. seqN.sh / seqR2.sh / inc.sh take wtree.lock.
Reviews wanted by main: CompilerFlags changes (DSHOW_1, VECCLEAR_1) with sr/review_toolset_cat.py.
Later: B_DATAVALUES_2 (009a25d0, 006d7e10 with FIND_POINTER_PAIR). Parked: ABILITY + SPLINEPOS (k_ab) until the list of 317 is done.
