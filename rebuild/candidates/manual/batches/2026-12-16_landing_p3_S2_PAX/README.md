# Landing p3_S2_PAX (2026-12-16): PLAN3, kit S2_PAX

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_PAX/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 6] 02:57:50 +20s
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    [step 6b] 02:57:50 +20s
    [step 7] 02:57:50 +20s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 02:57:50 +20s
    [step 7d] 02:57:50 +20s
    [step 7b] 02:57:50 +20s
    [step 8] 02:57:50 +20s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 02:57:59 +29s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:57:59 +29s
    [step end] 02:57:59 +29s
    steps (s): 0=8 0b=0 0e=0 1=0 1e=1 1b=0 2=1 3=1 3d=5 3b=3 4=1 4b=0 5=0 6=0 6b=0 7=0 7c=0 7d=0 7b=0 8=9 9=0 10=0 total=29
    KIT_S2_PAX_GATES_PASS
