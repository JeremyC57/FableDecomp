# Landing p3_S2_SPLIT26M (2026-12-15): PLAN3, kit S2_SPLIT26M

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SPLIT26M/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 21:06:28 +37s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:06:28 +37s
    [step 7d] 21:06:28 +37s
    leaf equality 006a2540: LEAFEQ PASS (312 bytes, 15 relocations, map 1 lines)
    leaf equality 007868a0: LEAFEQ PASS (159 bytes, 6 relocations, map 2 lines)
    [step 7b] 21:06:29 +38s
    owner link: 2 new owner objects + 5 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 21:06:31 +40s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 21:06:39 +48s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:06:39 +48s
    [step end] 21:06:39 +48s
    steps (s): 0=7 0b=1 0e=0 1=0 1e=1 1b=0 2=1 3=1 3b=2 4=8 4b=0 5=3 6=1 6b=11 7=0 7c=0 7d=1 7b=2 8=8 9=0 10=0 total=48
    KIT_S2_SPLIT26M_GATES_PASS
