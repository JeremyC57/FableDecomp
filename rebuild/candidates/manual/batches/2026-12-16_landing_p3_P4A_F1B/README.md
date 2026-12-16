# Landing p3_P4A_F1B (2026-12-16): PLAN4, kit P4A_F1B P4A_F1B

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_F1B/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a10720: LEAFEQ PASS (222 bytes, 7 relocations, map 2 lines)
    leaf equality 00a241e0: LEAFEQ PASS (106 bytes, 2 relocations, map 2 lines)
    leaf equality 00a2e860: LEAFEQ PASS (91 bytes, 6 relocations, map 2 lines)
    leaf equality 00a2f2d0: LEAFEQ PASS (1129 bytes, 18 relocations, map 2 lines)
    leaf equality 00bfb210: LEAFEQ PASS (885 bytes, 11 relocations, map 2 lines)
    leaf equality 004197b3: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    [step 7b] 20:21:38 +682s
    owner link: 41 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 20:21:39 +683s
    moves 23 expected 23
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 13
    [step 9] 20:21:47 +691s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:21:47 +691s
    [step end] 20:21:47 +691s
    steps (s): 0=7 0b=12 0e=0 1=4 1e=0 1b=0 2=2 3=1 3d=188 3b=8 4=33 4b=0 4w=0 4p=0 5=76 6=9 6b=332 7=0 7c=0 7d=10 7b=1 8=8 9=0 10=0 total=691
    KIT_P4A_F1B_GATES_PASS
