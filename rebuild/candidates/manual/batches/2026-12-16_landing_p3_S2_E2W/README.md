# Landing p3_S2_E2W (2026-12-16): PLAN3, kit S2_E2W

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_E2W/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0096a7a0: OBJEQ_RENAME PASS (1 map lines, 17 sections, 32 symbols)
    rename equality 009cbc50: OBJEQ_RENAME PASS (1 map lines, 6 sections, 16 symbols)
    rename equality 00bad8a0: OBJEQ_RENAME PASS (1 map lines, 15 sections, 19 symbols)
    rename equality 00bcbc00: OBJEQ_RENAME PASS (1 map lines, 15 sections, 20 symbols)
    [step 7d] 00:27:24 +164s
    leaf equality 00a5b260: LEAFEQ PASS (265 bytes, 22 relocations, map 1 lines)
    [step 7b] 00:27:24 +164s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:27:25 +165s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 00:27:34 +174s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:27:34 +174s
    [step end] 00:27:34 +174s
    steps (s): 0=7 0b=5 0e=1 1=0 1e=0 1b=0 2=2 3=0 3b=8 4=18 4b=0 5=23 6=8 6b=85 7=0 7c=6 7d=0 7b=1 8=9 9=0 10=0 total=174
    KIT_S2_E2W_GATES_PASS
