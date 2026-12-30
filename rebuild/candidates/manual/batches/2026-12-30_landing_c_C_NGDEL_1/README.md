# Landing c_C_NGDEL_1 (2026-12-30): LF, kit C_NGDEL_1 C_NGDEL_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NGDEL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 007d49e0: LEAFEQ PASS (122 bytes, 4 relocations, map 1 lines)
    leaf equality 007d4d90: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00a9ad00: LEAFEQ PASS (119 bytes, 3 relocations, map 1 lines)
    leaf equality 00a9c980: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    leaf equality 00a9c9a0: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    leaf equality 00a9d3f0: LEAFEQ PASS (35 bytes, 3 relocations, map 1 lines)
    leaf equality 00aab1a0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 12:40:25 +386s
    owner link: 70 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:40:27 +388s
    moves 75 expected 75
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:40:41 +402s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:40:41 +402s
    [step end] 12:40:41 +402s
    steps (s): 0=23 0b=15 0e=2 1=14 1e=0 1b=1 2=2 2b=3 3=1 3d=19 3b=3 4=37 4c=0 4d=0 4b=5 4w=0 4p=0 5=91 6=79 6b=66 7=0 7c=1 7d=23 7b=2 8=14 9=0 10=0 total=402
    KIT_C_NGDEL_1_GATES_PASS
