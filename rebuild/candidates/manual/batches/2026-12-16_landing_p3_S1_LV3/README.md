# Landing p3_S1_LV3 (2026-12-16): PLAN3, kit S1_LV3 S1_LV3

Prepared and gated by the agent (`pending/2026-12-15_plan3/S1_LV3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 10:13:19 +112s
    rename equality 004d8264: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00698430: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 10:13:20 +113s
    leaf equality 004fb2b0: LEAFEQ PASS (30 bytes, 0 relocations, map 1 lines)
    [step 7b] 10:13:21 +114s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 10:13:21 +114s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 7
    [step 9] 10:13:29 +122s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:13:29 +122s
    [step end] 10:13:29 +122s
    steps (s): 0=10 0b=1 0e=0 1=4 1e=0 1b=1 2=1 3=1 3d=32 3b=2 4=8 4b=0 5=5 6=0 6b=46 7=0 7c=1 7d=1 7b=0 8=8 9=0 10=0 total=122
    KIT_S1_LV3_GATES_PASS
