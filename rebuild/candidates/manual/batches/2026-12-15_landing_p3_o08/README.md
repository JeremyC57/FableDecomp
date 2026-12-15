# Landing p3_o08 (2026-12-15): PLAN3, kit o08

Prepared and gated by the agent (`pending/2026-12-15_plan3/o08/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 14:52:17 +28s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 14:52:17 +28s
    [step 7d] 14:52:17 +28s
    leaf equality 0089df70: LEAFEQ PASS (128 bytes, 2 relocations, map 1 lines)
    leaf equality 008ac7a0: LEAFEQ PASS (126 bytes, 2 relocations, map 1 lines)
    [step 7b] 14:52:19 +30s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    [step 8] 14:52:20 +31s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 14:52:29 +40s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:52:29 +40s
    [step end] 14:52:29 +40s
    steps (s): 0=8 0b=2 0e=0 1=0 1e=1 1b=0 2=1 3=1 3b=0 4=10 4b=0 5=4 6=0 6b=1 7=0 7c=0 7d=2 7b=1 8=9 9=0 10=0 total=40
    KIT_O08_GATES_PASS
