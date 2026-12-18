# Landing ap_HP_DEV2P1_1 (2026-12-18): PLAN5, kit HP_DEV2P1_1 HP_DEV2P1_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/HP_DEV2P1_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 004d5de7: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 008c52b0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 008e4750: OBJEQ_RENAME PASS (0 map lines, 2 sections, 1 symbols)
    rename equality 008e4cc0: OBJEQ_RENAME PASS (0 map lines, 5 sections, 89 symbols)
    rename equality 008e4fd0: OBJEQ_RENAME PASS (0 map lines, 5 sections, 89 symbols)
    rename equality 008e6e20: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 10:53:51 +77s
    [step 7b] 10:53:52 +78s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 10:53:53 +79s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:54:02 +88s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:54:02 +88s
    [step end] 10:54:02 +88s
    steps (s): 0=10 0b=3 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=4 3b=3 4=11 4b=2 4w=0 4p=0 5=12 6=2 6b=21 7=0 7c=4 7d=1 7b=1 8=9 9=0 10=0 total=88
    KIT_HP_DEV2P1_1_GATES_PASS
