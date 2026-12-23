# Landing c_C_RESLOT_2 (2026-12-23): LF, kit C_RESLOT_2 C_RESLOT_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_RESLOT_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00f01480: LEAFEQ PASS (734 bytes, 37 relocations, map 1 lines)
    leaf equality 00f01c50: LEAFEQ PASS (205 bytes, 12 relocations, map 1 lines)
    leaf equality 00f02210: LEAFEQ PASS (586 bytes, 28 relocations, map 1 lines)
    leaf equality 00f045e0: LEAFEQ PASS (1520 bytes, 53 relocations, map 1 lines)
    leaf equality 00f04cc0: LEAFEQ PASS (1049 bytes, 39 relocations, map 1 lines)
    leaf equality 00f0bb10: LEAFEQ PASS (1579 bytes, 71 relocations, map 1 lines)
    [step 7b] 18:23:39 +361s
    owner link: 60 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 18:23:42 +364s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 39
    [step 9] 18:23:59 +381s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:23:59 +381s
    [step end] 18:23:59 +381s
    steps (s): 0=12 0b=16 0e=1 1=12 1e=1 1b=0 2=2 2b=2 3=1 3d=0 3b=0 4=34 4c=1 4d=0 4b=0 4w=0 4p=0 5=106 6=134 6b=14 7=0 7c=1 7d=23 7b=3 8=17 9=0 10=0 total=381
    KIT_C_RESLOT_2_GATES_PASS
