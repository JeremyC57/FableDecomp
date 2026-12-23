# Landing ne_E1_RTREE_1 (2026-12-23): LF, kit E1_RTREE_1 E1_RTREE_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_RTREE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00792b70: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00797c20: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00797e70: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 007e99a0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 007e9d00: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00869e70: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00869f00: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    [step 7b] 18:16:06 +246s
    owner link: 38 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=20; LNK2005 symbols or definers gained 0
    [step 8] 18:16:07 +247s
    moves 45 expected 45
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:16:21 +261s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:16:21 +261s
    [step end] 18:16:21 +261s
    steps (s): 0=11 0b=9 0e=0 1=4 1e=1 1b=0 2=4 2b=2 3=1 3d=8 3b=13 4=27 4c=0 4d=0 4b=0 4w=1 4p=0 5=46 6=2 6b=96 7=0 7c=1 7d=19 7b=1 8=14 9=0 10=0 total=261
    KIT_E1_RTREE_1_GATES_PASS
