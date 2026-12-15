# Landing p3_S2_CF2 (2026-12-15): PLAN3, kit S2_CF2

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_CF2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 6] 19:44:04 +11s
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    [step 6b] 19:44:04 +11s
    [step 7] 19:44:04 +11s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 19:44:04 +11s
    [step 7d] 19:44:05 +12s
    [step 7b] 19:44:05 +12s
    [step 8] 19:44:05 +12s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 19:44:13 +20s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:44:13 +20s
    [step end] 19:44:13 +20s
    steps (s): 0=8 0b=0 0e=0 1=0 1e=1 1b=0 2=1 3=0 3b=0 4=1 4b=0 5=0 6=0 6b=0 7=0 7c=1 7d=0 7b=0 8=8 9=0 10=0 total=20
    KIT_S2_CF2_GATES_PASS
