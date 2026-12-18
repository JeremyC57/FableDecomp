# Landing ap_P2_HP_2 (2026-12-18): PLAN5, kit P2_HP_2 P2_HP_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_HP_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00502e90: OBJEQ_RENAME PASS (1 map lines, 394 sections, 455 symbols)
    rename equality 007ebbc0: OBJEQ_RENAME PASS (4 map lines, 15 sections, 21 symbols)
    rename equality 008f2c60: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00a3b0f0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00a3b1c0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00a3b1f0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 17:49:47 +127s
    [step 7b] 17:49:47 +127s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 17:49:48 +128s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:50:01 +141s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 17:50:02 +142s
    [step end] 17:50:02 +142s
    steps (s): 0=9 0b=5 0e=1 1=2 1e=0 1b=0 2=2 3=0 3d=12 3b=3 4=18 4b=17 4w=0 4p=0 5=28 6=1 6b=22 7=0 7c=6 7d=0 7b=1 8=13 9=1 10=0 total=142
    KIT_P2_HP_2_GATES_PASS
