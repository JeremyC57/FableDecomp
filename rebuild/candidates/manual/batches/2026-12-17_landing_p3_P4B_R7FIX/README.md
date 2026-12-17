# Landing p3_P4B_R7FIX (2026-12-17): PLAN4, kit P4B_R7FIX P4B_R7FIX

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4B_R7FIX/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 009e5360: OBJEQ_RENAME PASS (2 map lines, 29 sections, 36 symbols)
    rename equality 009eaff0: OBJEQ_RENAME PASS (1 map lines, 20 sections, 28 symbols)
    rename equality 009eec10: OBJEQ_RENAME PASS (1 map lines, 11 sections, 10 symbols)
    rename equality 00cd28f4: OBJEQ_RENAME PASS (1 map lines, 9 sections, 8 symbols)
    rename equality 00cd3a16: OBJEQ_RENAME PASS (1 map lines, 19 sections, 23 symbols)
    [step 7d] 01:45:39 +1008s
    [step 7b] 01:45:39 +1008s
    owner link: 99 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=4; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=24; LNK2005 symbols or definers gained 0
    [step 8] 01:45:41 +1010s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 01:45:51 +1020s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 01:45:51 +1020s
    [step end] 01:45:51 +1020s
    steps (s): 0=8 0b=39 0e=0 1=11 1e=1 1b=0 2=4 3=0 3d=119 3b=45 4=115 4b=152 4w=0 4p=0 5=299 6=7 6b=162 7=0 7c=45 7d=0 7b=2 8=10 9=0 10=0 total=1020
    KIT_P4B_R7FIX_GATES_PASS
