# Landing p3_S1_ALC1 (2026-12-16): PLAN3, kit S1_ALC1 S1_ALC1

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_ALC1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 004d5a11: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 004d60a2: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 004d885e: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 004df1cc: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 004e31fa: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 0073ea70: OBJEQ_RENAME PASS (1 map lines, 4 sections, 7 symbols)
    [step 7d] 09:54:39 +90s
    [step 7b] 09:54:39 +90s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:54:40 +91s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:54:47 +98s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:54:47 +98s
    [step end] 09:54:47 +98s
    steps (s): 0=6 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=7 3b=7 4=8 4b=0 5=17 6=5 6b=30 7=0 7c=3 7d=0 7b=1 8=7 9=0 10=0 total=98
    KIT_S1_ALC1_GATES_PASS
