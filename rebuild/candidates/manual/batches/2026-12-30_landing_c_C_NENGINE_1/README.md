# Landing c_C_NENGINE_1 (2026-12-30): LF, kit C_NENGINE_1 C_NENGINE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NENGINE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a4b020: LEAFEQ PASS (300 bytes, 8 relocations, map 2 lines)
    leaf equality 00a4b1d0: LEAFEQ PASS (36 bytes, 1 relocations, map 1 lines)
    leaf equality 00b2e830: LEAFEQ PASS (53 bytes, 0 relocations, map 1 lines)
    leaf equality 00b2ef70: LEAFEQ PASS (64 bytes, 2 relocations, map 2 lines)
    leaf equality 00b2f5e0: LEAFEQ PASS (171 bytes, 4 relocations, map 4 lines)
    leaf equality 00bef9c0: LEAFEQ PASS (87 bytes, 2 relocations, map 3 lines)
    leaf equality 00befbc0: LEAFEQ PASS (93 bytes, 3 relocations, map 3 lines)
    [step 7b] 15:25:25 +622s
    owner link: 108 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 15:25:26 +623s
    moves 61 expected 61
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:25:40 +637s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:25:40 +637s
    [step end] 15:25:40 +637s
    steps (s): 0=26 0b=22 0e=4 1=32 1e=1 1b=1 2=9 2b=2 3=2 3d=108 3b=4 4=62 4c=0 4d=0 4b=21 4w=0 4p=1 5=157 6=13 6b=116 7=0 7c=4 7d=36 7b=1 8=14 9=0 10=0 total=637
    KIT_C_NENGINE_1_GATES_PASS
