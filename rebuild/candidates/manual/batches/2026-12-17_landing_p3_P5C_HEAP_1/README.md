# Landing p3_P5C_HEAP_1 (2026-12-17): PLAN5, kit P5C_HEAP_1 P5C_HEAP_1

Prepared and gated by the agent (`pending/2026-12-15_plan3/P5C_HEAP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00af8b00: OBJEQ_RENAME PASS (1 map lines, 3 sections, 4 symbols)
    rename equality 00b480e0: OBJEQ_RENAME PASS (1 map lines, 10 sections, 14 symbols)
    rename equality 012244f0: OBJEQ_RENAME PASS (1 map lines, 9 sections, 15 symbols)
    rename equality 01224590: OBJEQ_RENAME PASS (1 map lines, 9 sections, 15 symbols)
    rename equality 0122ac70: OBJEQ_RENAME PASS (1 map lines, 5 sections, 10 symbols)
    rename equality 0122acb0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 10 symbols)
    [step 7d] 14:13:08 +62s
    [step 7b] 14:13:09 +63s
    owner link: 11 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 14:13:10 +64s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:13:19 +73s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 2
    RESERVED marked 0
    [step 10] 14:13:19 +73s
    [step end] 14:13:19 +73s
    steps (s): 0=10 0b=1 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=4 3b=3 4=10 4b=0 4w=0 4p=0 5=19 6=3 6b=4 7=0 7c=2 7d=1 7b=1 8=9 9=0 10=0 total=73
    KIT_P5C_HEAP_1_GATES_PASS
