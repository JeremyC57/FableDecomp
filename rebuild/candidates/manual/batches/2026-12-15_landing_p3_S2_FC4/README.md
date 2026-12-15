# Landing p3_S2_FC4 (2026-12-15): PLAN3, kit S2_FC4

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_FC4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 23:40:17 +30s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 23:40:17 +30s
    [step 7d] 23:40:18 +31s
    leaf equality 00583a92: LEAFEQ PASS (323 bytes, 7 relocations, map 1 lines)
    leaf equality 00583cd4: LEAFEQ PASS (338 bytes, 9 relocations, map 1 lines)
    [step 7b] 23:40:19 +32s
    owner link: 2 new owner objects + 3 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:40:21 +34s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 23:40:29 +42s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:40:29 +42s
    [step end] 23:40:29 +42s
    steps (s): 0=7 0b=2 0e=1 1=0 1e=1 1b=0 2=1 3=0 3b=0 4=6 4b=2 5=4 6=1 6b=4 7=0 7c=1 7d=1 7b=2 8=8 9=0 10=0 total=42
    KIT_S2_FC4_GATES_PASS
