# Landing ap_HP_DEV2P2_1 (2026-12-18): PLAN5, kit HP_DEV2P2_1 HP_DEV2P2_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/HP_DEV2P2_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 10:59:35 +169s
    rename equality 0048a1a0: OBJEQ_RENAME PASS (1 map lines, 17 sections, 19 symbols)
    rename equality 005daa00: OBJEQ_RENAME PASS (1 map lines, 7 sections, 6 symbols)
    rename equality 00730f90: OBJEQ_RENAME PASS (1 map lines, 10 sections, 18 symbols)
    rename equality 0088bbb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00891fa0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 5 symbols)
    [step 7d] 10:59:36 +170s
    [step 7b] 10:59:37 +171s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:59:37 +171s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:59:47 +181s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:59:47 +181s
    [step end] 10:59:47 +181s
    steps (s): 0=9 0b=3 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=8 3b=3 4=8 4b=72 4w=0 4p=0 5=9 6=0 6b=53 7=0 7c=1 7d=1 7b=0 8=10 9=0 10=0 total=181
    KIT_HP_DEV2P2_1_GATES_PASS
