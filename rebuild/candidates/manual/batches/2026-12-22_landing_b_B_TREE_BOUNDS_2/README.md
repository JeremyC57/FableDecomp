# Landing b_B_TREE_BOUNDS_2 (2026-12-22): LF, kit B_TREE_BOUNDS_2 B_TREE_BOUNDS_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_BOUNDS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 005cacb9: LEAFEQ PASS (1135 bytes, 66 relocations, map 1 lines)
    leaf equality 008a9e00: LEAFEQ PASS (41 bytes, 4 relocations, map 1 lines)
    leaf equality 008aa050: LEAFEQ PASS (50 bytes, 5 relocations, map 1 lines)
    leaf equality 008aa2b0: LEAFEQ PASS (50 bytes, 5 relocations, map 1 lines)
    leaf equality 008aa510: LEAFEQ PASS (50 bytes, 5 relocations, map 1 lines)
    leaf equality 008ae380: LEAFEQ PASS (156 bytes, 2 relocations, map 3 lines)
    leaf equality 009d6350: LEAFEQ PASS (196 bytes, 7 relocations, map 1 lines)
    [step 7b] 18:11:33 +141s
    owner link: 12 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 18:11:34 +142s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:11:46 +154s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:11:46 +154s
    [step end] 18:11:46 +154s
    steps (s): 0=13 0b=5 0e=1 1=3 1e=1 1b=0 2=2 3=0 3d=21 3b=2 4=17 4c=0 4b=0 4w=0 4p=0 5=24 6=1 6b=44 7=0 7c=1 7d=6 7b=1 8=12 9=0 10=0 total=154
    KIT_B_TREE_BOUNDS_2_GATES_PASS
