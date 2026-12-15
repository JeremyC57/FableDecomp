# Landing p3_S2_FC5 (2026-12-15): PLAN3, kit S2_FC5

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_FC5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:52:28 +34s
    [step 7d] 21:52:28 +34s
    leaf equality 00747480: LEAFEQ PASS (119 bytes, 6 relocations, map 1 lines)
    leaf equality 00894b90: LEAFEQ PASS (95 bytes, 2 relocations, map 1 lines)
    leaf equality 00801a50: LEAFEQ PASS (390 bytes, 10 relocations, map 1 lines)
    [step 7b] 21:52:30 +36s
    owner link: 3 new owner objects + 4 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 21:52:31 +37s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 21:52:39 +45s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:52:39 +45s
    [step end] 21:52:39 +45s
    steps (s): 0=7 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3b=0 4=6 4b=0 5=5 6=0 6b=12 7=0 7c=0 7d=2 7b=1 8=8 9=0 10=0 total=45
    KIT_S2_FC5_GATES_PASS
