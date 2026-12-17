# Landing p3_P5C_TCB_1 (2026-12-17): PLAN5, kit P5C_TCB_1 P5C_TCB_1

Prepared and gated by the agent (`pending/2026-12-15_plan3/P5C_TCB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00661e70: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00843c10: OBJEQ_RENAME PASS (1 map lines, 5 sections, 14 symbols)
    [step 7d] 22:03:30 +198s
    leaf equality 00662030: LEAFEQ PASS (10 bytes, 0 relocations, map 1 lines)
    leaf equality 006625c0: LEAFEQ PASS (32 bytes, 0 relocations, map 1 lines)
    leaf equality 006625e0: LEAFEQ PASS (32 bytes, 0 relocations, map 1 lines)
    leaf equality 00662600: LEAFEQ PASS (32 bytes, 0 relocations, map 1 lines)
    [step 7b] 22:03:32 +200s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 22:03:32 +200s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:03:42 +210s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:03:42 +210s
    [step end] 22:03:42 +210s
    steps (s): 0=8 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=0 3d=18 3b=4 4=11 4b=74 4w=0 4p=0 5=11 6=0 6b=65 7=0 7c=1 7d=2 7b=0 8=10 9=0 10=0 total=210
    KIT_P5C_TCB_1_GATES_PASS
