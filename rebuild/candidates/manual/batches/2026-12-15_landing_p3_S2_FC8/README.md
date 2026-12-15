# Landing p3_S2_FC8 (2026-12-15): PLAN3, kit S2_FC8

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_FC8/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 23:53:49 +27s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:53:49 +27s
    [step 7d] 23:53:49 +27s
    leaf equality 006cdb50: LEAFEQ PASS (52 bytes, 1 relocations, map 1 lines)
    leaf equality 006cdb90: LEAFEQ PASS (52 bytes, 1 relocations, map 1 lines)
    [step 7b] 23:53:50 +28s
    owner link: 2 new owner objects + 2 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:53:53 +31s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 23:54:02 +40s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:54:02 +40s
    [step end] 23:54:02 +40s
    steps (s): 0=8 0b=1 0e=1 1=0 1e=1 1b=0 2=1 3=0 3b=1 4=6 4b=0 5=4 6=0 6b=4 7=0 7c=0 7d=1 7b=3 8=9 9=0 10=0 total=40
    KIT_S2_FC8_GATES_PASS
