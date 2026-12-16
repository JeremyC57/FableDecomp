# Landing p3_N1_FWD1 (2026-12-16): PLAN4, kit N1_FWD1 N1_FWD1

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_FWD1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00687fd0: OBJEQ_RENAME PASS (2 map lines, 8 sections, 32 symbols)
    [step 7d] 11:43:40 +105s
    leaf equality 004379c0: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 00749c80: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 00749c90: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 009ea540: LEAFEQ PASS (5 bytes, 0 relocations, map 1 lines)
    [step 7b] 11:43:42 +107s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 11:43:43 +108s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 11:43:51 +116s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:43:51 +116s
    [step end] 11:43:51 +116s
    steps (s): 0=13 0b=3 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=24 3b=3 4=12 4b=9 5=11 6=0 6b=22 7=0 7c=1 7d=2 7b=1 8=8 9=0 10=0 total=116
    KIT_N1_FWD1_GATES_PASS
