# Landing ap_HP_DEV2P1_2 (2026-12-18): PLAN5, kit HP_DEV2P1_2 HP_DEV2P1_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/HP_DEV2P1_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 006e2940: OBJEQ_RENAME PASS (1 map lines, 4 sections, 12 symbols)
    rename equality 00a18f30: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00ab78e0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00b2ad60: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00b99670: OBJEQ_RENAME PASS (1 map lines, 4 sections, 9 symbols)
    rename equality 00bacec0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 10:56:00 +84s
    [step 7b] 10:56:01 +84s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:56:01 +85s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:56:11 +95s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:56:11 +95s
    [step end] 10:56:11 +95s
    steps (s): 0=8 0b=3 0e=0 1=2 1e=0 1b=1 2=1 3=0 3d=6 3b=4 4=11 4b=3 4w=0 4p=0 5=11 6=0 6b=30 7=0 7c=3 7d=0 7b=1 8=10 9=0 10=0 total=95
    KIT_HP_DEV2P1_2_GATES_PASS
