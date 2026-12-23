# Landing b_B_TREE_DTOR_1 (2026-12-23): LF, kit B_TREE_DTOR_1 B_TREE_DTOR_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_TREE_DTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004e6df5: LEAFEQ PASS (23 bytes, 2 relocations, map 3 lines)
    leaf equality 004ecafd: LEAFEQ PASS (80 bytes, 8 relocations, map 2 lines)
    leaf equality 006414a0: LEAFEQ PASS (1596 bytes, 54 relocations, map 6 lines)
    leaf equality 00641c30: LEAFEQ PASS (490 bytes, 17 relocations, map 6 lines)
    leaf equality 00689df0: LEAFEQ PASS (3827 bytes, 223 relocations, map 16 lines)
    leaf equality 0090aa40: LEAFEQ PASS (454 bytes, 19 relocations, map 3 lines)
    leaf equality 0090b7d0: LEAFEQ PASS (62 bytes, 2 relocations, map 2 lines)
    [step 7b] 06:24:05 +203s
    owner link: 21 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 06:24:06 +204s
    moves 15 expected 15
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:24:22 +220s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:24:22 +220s
    [step end] 06:24:22 +220s
    steps (s): 0=17 0b=7 0e=1 1=8 1e=0 1b=1 2=1 2b=2 3=2 3d=33 3b=9 4=19 4c=1 4b=3 4w=0 4p=0 5=30 6=11 6b=47 7=0 7c=2 7d=8 7b=1 8=16 9=0 10=0 total=220
    KIT_B_TREE_DTOR_1_GATES_PASS
