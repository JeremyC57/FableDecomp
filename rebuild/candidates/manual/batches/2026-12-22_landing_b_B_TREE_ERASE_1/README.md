# Landing b_B_TREE_ERASE_1 (2026-12-22): LF, kit B_TREE_ERASE_1 B_TREE_ERASE_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_ERASE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00579ecc: LEAFEQ PASS (41 bytes, 1 relocations, map 2 lines)
    leaf equality 00579fc1: LEAFEQ PASS (23 bytes, 2 relocations, map 2 lines)
    leaf equality 005ba7cc: LEAFEQ PASS (45 bytes, 2 relocations, map 1 lines)
    leaf equality 00694020: LEAFEQ PASS (1032 bytes, 36 relocations, map 1 lines)
    leaf equality 00694430: LEAFEQ PASS (656 bytes, 38 relocations, map 5 lines)
    leaf equality 0078b640: LEAFEQ PASS (111 bytes, 6 relocations, map 4 lines)
    leaf equality 008c7480: LEAFEQ PASS (99 bytes, 5 relocations, map 4 lines)
    [step 7b] 15:37:52 +152s
    owner link: 22 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=11; LNK2005 symbols or definers gained 0
    [step 8] 15:37:53 +153s
    moves 17 expected 17
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:38:05 +165s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:38:05 +165s
    [step end] 15:38:05 +165s
    steps (s): 0=10 0b=6 0e=1 1=5 1e=1 1b=0 2=3 3=1 3d=5 3b=5 4=16 4b=0 4w=0 4p=1 5=26 6=2 6b=59 7=0 7c=1 7d=9 7b=1 8=12 9=0 10=0 total=165
    KIT_B_TREE_ERASE_1_GATES_PASS
