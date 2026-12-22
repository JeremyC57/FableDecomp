# Landing b_B_TREE_ERASE_2 (2026-12-22): LF, kit B_TREE_ERASE_2 B_TREE_ERASE_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_ERASE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00593795: LEAFEQ PASS (55 bytes, 3 relocations, map 2 lines)
    leaf equality 00593b99: LEAFEQ PASS (41 bytes, 1 relocations, map 2 lines)
    leaf equality 0059ad64: LEAFEQ PASS (45 bytes, 2 relocations, map 1 lines)
    leaf equality 005cc0cb: LEAFEQ PASS (47 bytes, 2 relocations, map 2 lines)
    leaf equality 005d8417: LEAFEQ PASS (47 bytes, 2 relocations, map 2 lines)
    leaf equality 00673dd0: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 007e6dc0: LEAFEQ PASS (62 bytes, 2 relocations, map 1 lines)
    [step 7b] 17:53:33 +223s
    owner link: 26 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 17:53:34 +224s
    moves 20 expected 20
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:53:46 +236s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:53:46 +236s
    [step end] 17:53:46 +236s
    steps (s): 0=11 0b=6 0e=0 1=5 1e=0 1b=1 2=3 3=1 3d=18 3b=11 4=17 4c=1 4b=0 4w=0 4p=0 5=31 6=2 6b=106 7=0 7c=1 7d=9 7b=1 8=12 9=0 10=0 total=236
    KIT_B_TREE_ERASE_2_GATES_PASS
