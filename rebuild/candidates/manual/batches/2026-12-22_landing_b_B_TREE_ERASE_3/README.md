# Landing b_B_TREE_ERASE_3 (2026-12-22): LF, kit B_TREE_ERASE_3 B_TREE_ERASE_3

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_ERASE_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00555120: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 00555130: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 00555140: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 006303c0: LEAFEQ PASS (1272 bytes, 20 relocations, map 1 lines)
    leaf equality 009cda70: LEAFEQ PASS (1243 bytes, 32 relocations, map 1 lines)
    leaf equality 00a8b990: LEAFEQ PASS (1624 bytes, 47 relocations, map 1 lines)
    leaf equality 00aca0c0: LEAFEQ PASS (491 bytes, 9 relocations, map 1 lines)
    [step 7b] 19:50:13 +482s
    owner link: 15 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=4; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 19:50:14 +483s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:50:25 +494s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:50:26 +495s
    [step end] 19:50:26 +495s
    steps (s): 0=14 0b=8 0e=1 1=4 1e=0 1b=0 2=3 3=1 3d=35 3b=3 4=14 4c=1 4b=268 4w=0 4p=0 5=29 6=18 6b=77 7=0 7c=1 7d=5 7b=1 8=11 9=1 10=0 total=495
    KIT_B_TREE_ERASE_3_GATES_PASS
