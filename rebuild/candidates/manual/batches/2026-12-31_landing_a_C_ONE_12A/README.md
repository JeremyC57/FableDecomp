# Landing a_C_ONE_12A (2026-12-31): LF, kit C_ONE_12A C_ONE_12A

Prepared and gated by the agent (`pending/2026-12-31_a/C_ONE_12A/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 44 rows measured, 44 unchanged, 0 changed, 0 not measured
    leaf equality 0057cb7e: LEAFEQ PASS (567 bytes, 28 relocations, map 3 lines)
    leaf equality 0066bc10: LEAFEQ PASS (232 bytes, 13 relocations, map 1 lines)
    leaf equality 006d8580: LEAFEQ PASS (330 bytes, 16 relocations, map 2 lines)
    leaf equality 006de280: LEAFEQ PASS (1581 bytes, 87 relocations, map 1 lines)
    leaf equality 0075aec0: LEAFEQ PASS (306 bytes, 4 relocations, map 2 lines)
    leaf equality 008c6db0: LEAFEQ PASS (1090 bytes, 41 relocations, map 2 lines)
    [step 7b] 21:56:21 +254s
    owner link: 44 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=15; LNK2005 symbols or definers gained 0
    [step 8] 21:56:22 +255s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:56:34 +267s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:56:34 +267s
    [step end] 21:56:34 +267s
    steps (s): 0=26 0b=22 0e=1 1=10 1e=1 1b=0 2=2 2b=2 3=1 3d=27 3b=2 4=37 4c=0 4d=0 4b=4 4w=0 4p=0 5=79 6=7 6b=17 7=0 7c=11 7d=4 7b=1 8=12 9=0 10=0 total=267
    KIT_C_ONE_12A_GATES_PASS
