# Landing p3_S2_FC1S (2026-12-15): PLAN3, kit S2_FC1S

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_FC1S/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 21:47:11 +28s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 21:47:11 +28s
    [step 7d] 21:47:12 +29s
    leaf equality 00696130: LEAFEQ PASS (182 bytes, 4 relocations, map 1 lines)
    leaf equality 006c1b00: LEAFEQ PASS (182 bytes, 4 relocations, map 1 lines)
    [step 7b] 21:47:13 +30s
    owner link: 2 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 21:47:15 +32s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 21:47:23 +40s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:47:23 +40s
    [step end] 21:47:23 +40s
    steps (s): 0=7 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3b=0 4=5 4b=0 5=4 6=0 6b=8 7=0 7c=1 7d=1 7b=2 8=8 9=0 10=0 total=40
    KIT_S2_FC1S_GATES_PASS
