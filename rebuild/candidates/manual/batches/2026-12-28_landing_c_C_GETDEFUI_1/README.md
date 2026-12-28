# Landing c_C_GETDEFUI_1 (2026-12-28): LF, kit C_GETDEFUI_1 C_GETDEFUI_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_GETDEFUI_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 0041d8e7: LEAFEQ PASS (163 bytes, 12 relocations, map 1 lines)
    leaf equality 005c770c: LEAFEQ PASS (519 bytes, 31 relocations, map 2 lines)
    leaf equality 005ee3b3: LEAFEQ PASS (101 bytes, 7 relocations, map 1 lines)
    leaf equality 005fb630: LEAFEQ PASS (429 bytes, 11 relocations, map 1 lines)
    leaf equality 005fb7e0: LEAFEQ PASS (270 bytes, 18 relocations, map 1 lines)
    leaf equality 00605570: LEAFEQ PASS (1890 bytes, 81 relocations, map 3 lines)
    [step 7b] 12:09:06 +171s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 12:09:07 +172s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:09:19 +184s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:09:19 +184s
    [step end] 12:09:19 +184s
    steps (s): 0=11 0b=7 0e=1 1=2 1e=1 1b=0 2=2 2b=3 3=1 3d=39 3b=2 4=14 4c=0 4d=0 4b=4 4w=0 4p=1 5=10 6=0 6b=68 7=0 7c=0 7d=4 7b=1 8=12 9=0 10=0 total=184
    KIT_C_GETDEFUI_1_GATES_PASS
