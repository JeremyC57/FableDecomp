# Landing p3_P4A_CPU2 (2026-12-17): PLAN5, kit P4A_CPU2 P4A_CPU2

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_CPU2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004cbd50: LEAFEQ PASS (144 bytes, 1 relocations, map 1 lines)
    leaf equality 004ca390: LEAFEQ PASS (1430 bytes, 67 relocations, map 1 lines)
    leaf equality 004c84b0: LEAFEQ PASS (1070 bytes, 62 relocations, map 3 lines)
    leaf equality 0045df5e: LEAFEQ PASS (179 bytes, 5 relocations, map 1 lines)
    leaf equality 0045e37f: LEAFEQ PASS (175 bytes, 5 relocations, map 1 lines)
    leaf equality 0045ec72: LEAFEQ PASS (179 bytes, 5 relocations, map 1 lines)
    [step 7b] 15:44:36 +318s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 15:44:37 +319s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 15:44:46 +327s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:44:46 +328s
    [step end] 15:44:46 +328s
    steps (s): 0=7 0b=4 0e=1 1=2 1e=0 1b=0 2=2 3=0 3d=103 3b=0 4=16 4b=10 4w=1 4p=0 5=15 6=0 6b=153 7=0 7c=0 7d=4 7b=1 8=8 9=1 10=0 total=328
    KIT_P4A_CPU2_GATES_PASS
