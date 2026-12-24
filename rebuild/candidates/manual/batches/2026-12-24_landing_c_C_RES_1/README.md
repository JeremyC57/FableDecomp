# Landing c_C_RES_1 (2026-12-24): LF, kit C_RES_1 C_RES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_RES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account C) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bf3a40: LEAFEQ PASS (71 bytes, 4 relocations, map 1 lines)
    leaf equality 00bf5d30: LEAFEQ PASS (100 bytes, 6 relocations, map 1 lines)
    leaf equality 00bf6e20: LEAFEQ PASS (349 bytes, 1 relocations, map 1 lines)
    leaf equality 00bf73a0: LEAFEQ PASS (94 bytes, 5 relocations, map 2 lines)
    leaf equality 00bf8c80: LEAFEQ PASS (58 bytes, 3 relocations, map 1 lines)
    leaf equality 00bf8ce0: LEAFEQ PASS (38 bytes, 3 relocations, map 1 lines)
    leaf equality 00bf8d10: LEAFEQ PASS (58 bytes, 5 relocations, map 2 lines)
    [step 7b] 03:44:29 +1850s
    owner link: 69 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=14; LNK2005 symbols or definers gained 0
    [step 8] 03:44:34 +1855s
    moves 36 expected 36
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:45:37 +1918s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:45:38 +1919s
    [step end] 03:45:38 +1919s
    steps (s): 0=40 0b=54 0e=1 1=30 1e=1 1b=0 2=6 2b=2 3=3 3d=43 3b=47 4=130 4c=1 4d=0 4b=84 4w=0 4p=0 5=661 6=211 6b=365 7=0 7c=20 7d=149 7b=5 8=63 9=1 10=0 total=1919
    KIT_C_RES_1_GATES_PASS
