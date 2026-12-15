# Landing p3_S2_FC3 (2026-12-15): PLAN3, kit S2_FC3

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_FC3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 22:45:08 +319s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 22:45:08 +319s
    [step 7d] 22:45:08 +319s
    leaf equality 006b0780: LEAFEQ PASS (198 bytes, 5 relocations, map 1 lines)
    leaf equality 005bf77d: LEAFEQ PASS (334 bytes, 11 relocations, map 1 lines)
    [step 7b] 22:45:10 +321s
    owner link: 2 new owner objects + 3 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 22:45:12 +323s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 22:45:21 +332s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:45:21 +332s
    [step end] 22:45:21 +332s
    steps (s): 0=145 0b=86 0e=0 1=0 1e=1 1b=0 2=2 3=0 3b=1 4=14 4b=61 5=4 6=0 6b=5 7=0 7c=0 7d=2 7b=2 8=9 9=0 10=0 total=332
    KIT_S2_FC3_GATES_PASS
