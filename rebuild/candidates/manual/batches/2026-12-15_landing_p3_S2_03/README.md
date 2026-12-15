# Landing p3_S2_03 (2026-12-15): PLAN3, kit S2_03

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 008678b0: OBJEQ_RENAME PASS (1 map lines, 8 sections, 17 symbols)
    rename equality 0087e7a0: OBJEQ_RENAME PASS (1 map lines, 7 sections, 12 symbols)
    rename equality 0087fdf0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 9 symbols)
    rename equality 0087ff60: OBJEQ_RENAME PASS (1 map lines, 9 sections, 16 symbols)
    [step 7d] 12:43:37 +67s
    leaf equality 0086b6d0: LEAFEQ PASS (310 bytes, 13 relocations, map 1 lines)
    [step 7b] 12:43:38 +68s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 12:43:39 +69s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 12:43:49 +79s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:43:49 +79s
    [step end] 12:43:49 +79s
    steps (s): 0=9 0b=2 0e=1 1=0 1e=1 1b=0 2=2 3=0 3b=6 4=10 4b=0 5=22 6=9 6b=1 7=0 7c=3 7d=1 7b=1 8=10 9=0 10=0 total=79
    KIT_S2_03_GATES_PASS
