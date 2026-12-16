# Landing p3_S2_STY (2026-12-16): PLAN3, kit S2_STY

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_STY/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 01:07:06 +38s
    rename equality 0092ecd0: OBJEQ_RENAME PASS (3 map lines, 8 sections, 9 symbols)
    rename equality 0092ed40: OBJEQ_RENAME PASS (1 map lines, 5 sections, 7 symbols)
    rename equality 00930a70: OBJEQ_RENAME PASS (2 map lines, 12 sections, 24 symbols)
    [step 7d] 01:07:08 +40s
    [step 7b] 01:07:08 +40s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 01:07:09 +41s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 01:07:18 +50s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:07:18 +50s
    [step end] 01:07:18 +50s
    steps (s): 0=8 0b=2 0e=0 1=0 1e=1 1b=0 2=1 3=2 3b=4 4=7 4b=0 5=6 6=0 6b=7 7=0 7c=2 7d=0 7b=1 8=9 9=0 10=0 total=50
    KIT_S2_STY_GATES_PASS
