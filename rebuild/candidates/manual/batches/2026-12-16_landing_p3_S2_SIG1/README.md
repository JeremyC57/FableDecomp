# Landing p3_S2_SIG1 (2026-12-16): PLAN3, kit S2_SIG1

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SIG1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00be3660: OBJEQ_RENAME PASS (1 map lines, 4 sections, 13 symbols)
    rename equality 00bebbb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00d90670: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00e54310: OBJEQ_RENAME PASS (2 map lines, 28 sections, 73 symbols)
    [step 7d] 06:14:37 +469s
    leaf equality 00977290: LEAFEQ PASS (92 bytes, 6 relocations, map 1 lines)
    [step 7b] 06:14:38 +470s
    owner link: 28 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:14:39 +471s
    moves 29 expected 29
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 10
    [step 9] 06:14:46 +478s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:14:46 +478s
    [step end] 06:14:46 +478s
    steps (s): 0=7 0b=5 0e=0 1=1 1e=0 1b=0 2=2 3=0 3d=241 3b=18 4=17 4b=0 5=49 6=13 6b=109 7=0 7c=6 7d=1 7b=1 8=7 9=0 10=0 total=478
    KIT_S2_SIG1_GATES_PASS
