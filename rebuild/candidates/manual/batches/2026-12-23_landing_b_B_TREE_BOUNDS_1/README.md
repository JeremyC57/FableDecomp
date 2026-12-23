# Landing b_B_TREE_BOUNDS_1 (2026-12-23): LF, kit B_TREE_BOUNDS_1 B_TREE_BOUNDS_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_BOUNDS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009d2ba0: LEAFEQ PASS (65 bytes, 1 relocations, map 2 lines)
    leaf equality 00a26c60: LEAFEQ PASS (224 bytes, 5 relocations, map 2 lines)
    leaf equality 00a2ac30: LEAFEQ PASS (65 bytes, 1 relocations, map 2 lines)
    leaf equality 00a2adc0: LEAFEQ PASS (71 bytes, 0 relocations, map 1 lines)
    leaf equality 00cd367c: LEAFEQ PASS (29 bytes, 1 relocations, map 2 lines)
    leaf equality 00cd39b1: LEAFEQ PASS (96 bytes, 5 relocations, map 3 lines)
    [step 7b] 04:29:04 +472s
    owner link: 24 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=13; LNK2005 symbols or definers gained 0
    [step 8] 04:29:05 +473s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    [step 9] 04:29:20 +488s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 04:29:20 +488s
    [step end] 04:29:20 +488s
    steps (s): 0=14 0b=8 0e=0 1=5 1e=1 1b=1 2=1 3=1 3d=320 3b=8 4=18 4c=0 4b=0 4w=1 4p=0 5=34 6=0 6b=48 7=0 7c=1 7d=10 7b=1 8=15 9=0 10=0 total=488
    KIT_B_TREE_BOUNDS_1_GATES_PASS
