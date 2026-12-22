# Landing ne_NE2_LINK_1B (2026-12-22): LF, kit NE2_LINK_1B NE2_LINK_1B

Prepared and gated by the agent (`pending/2026-12-22_ne/NE2_LINK_1B/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00675770: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0076b4d0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0086c4d0: LEAFEQ PASS (106 bytes, 3 relocations, map 10 lines)
    leaf equality 0086e740: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    leaf equality 0086eca0: LEAFEQ PASS (300 bytes, 8 relocations, map 2 lines)
    leaf equality 0086ee50: LEAFEQ PASS (44 bytes, 2 relocations, map 4 lines)
    [step 7b] 12:46:08 +109s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 12:46:09 +110s
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 5
    [step 9] 12:46:21 +122s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:46:21 +122s
    [step end] 12:46:21 +122s
    steps (s): 0=10 0b=4 0e=0 1=5 1e=0 1b=1 2=1 3=1 3d=28 3b=3 4=10 4b=0 4w=0 4p=0 5=13 6=0 6b=28 7=0 7c=1 7d=3 7b=1 8=12 9=0 10=0 total=122
    KIT_NE2_LINK_1B_GATES_PASS
