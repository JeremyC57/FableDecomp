# Landing p3_S1_SW1 (2026-12-15): PLAN3, kit S1_SW1

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_SW1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0074dac0: OBJEQ_RENAME PASS (1 map lines, 4 sections, 9 symbols)
    rename equality 0074dbb0: OBJEQ_RENAME PASS (1 map lines, 3 sections, 7 symbols)
    rename equality 00751a90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 007ee7e0: OBJEQ_RENAME PASS (1 map lines, 6 sections, 12 symbols)
    [step 7d] 13:57:11 +106s
    leaf equality 00614da0: LEAFEQ PASS (990 bytes, 10 relocations, map 1 lines)
    [step 7b] 13:57:12 +107s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 13:57:13 +108s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 8
    [step 9] 13:57:23 +118s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:57:23 +118s
    [step end] 13:57:23 +118s
    steps (s): 0=10 0b=6 0e=0 1=1 1e=0 1b=1 2=1 3=1 3b=12 4=17 4b=0 5=39 6=10 6b=2 7=0 7c=6 7d=1 7b=1 8=10 9=0 10=0 total=118
    KIT_S1_SW1_GATES_PASS
