# Landing ap_Q2_T2_1 (2026-12-18): PLAN7, kit Q2_T2_1 Q2_T2_1

Prepared and gated by the agent (`pending/2026-12-18_autoport/Q2_T2_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 21:26:54 +645s
    leaf equality 0040f5b0: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    leaf equality 004127e0: LEAFEQ PASS (101 bytes, 2 relocations, map 2 lines)
    leaf equality 00414de0: LEAFEQ PASS (15 bytes, 0 relocations, map 1 lines)
    leaf equality 0041c820: LEAFEQ PASS (16 bytes, 0 relocations, map 1 lines)
    leaf equality 0042899b: LEAFEQ PASS (16 bytes, 0 relocations, map 1 lines)
    leaf equality 00429cea: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    [step 7b] 21:26:55 +646s
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:26:56 +647s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:27:06 +657s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:27:06 +657s
    [step end] 21:27:06 +657s
    steps (s): 0=9 0b=1 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=17 3b=7 4=8 4b=0 4w=0 4p=0 5=12 6=0 6b=584 7=0 7c=1 7d=1 7b=1 8=10 9=0 10=0 total=657
    KIT_Q2_T2_1_GATES_PASS
