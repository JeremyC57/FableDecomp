# Landing p3_S2_CST (2026-12-15): PLAN3, kit S2_CST

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_CST/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 14:37:39 +42s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 14:37:39 +42s
    rename equality 00986e30: OBJEQ_RENAME PASS (1 map lines, 12 sections, 15 symbols)
    rename equality 00947780: OBJEQ_RENAME PASS (2 map lines, 22 sections, 26 symbols)
    [step 7d] 14:37:40 +43s
    [step 7b] 14:37:41 +43s
    owner link: 2 new owner objects + 2 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 14:37:43 +46s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 6
    [step 9] 14:37:53 +56s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:37:53 +56s
    [step end] 14:37:53 +56s
    steps (s): 0=9 0b=3 0e=0 1=0 1e=1 1b=0 2=2 3=0 3b=1 4=7 4b=13 5=5 6=0 6b=1 7=0 7c=1 7d=0 7b=3 8=10 9=0 10=0 total=56
    KIT_S2_CST_GATES_PASS
