# Landing c_C_TREEBASE_1 (2026-12-27): LF, kit C_TREEBASE_1 C_TREEBASE_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_TREEBASE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00593351: LEAFEQ PASS (22 bytes, 1 relocations, map 1 lines)
    leaf equality 00593b3f: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    leaf equality 0059af5f: LEAFEQ PASS (22 bytes, 1 relocations, map 1 lines)
    leaf equality 0059b06e: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    leaf equality 0059b32a: LEAFEQ PASS (25 bytes, 1 relocations, map 2 lines)
    leaf equality 005bac2e: LEAFEQ PASS (22 bytes, 1 relocations, map 1 lines)
    leaf equality 005bb066: LEAFEQ PASS (42 bytes, 1 relocations, map 2 lines)
    [step 7b] 23:08:31 +149s
    owner link: 16 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:08:33 +151s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:08:45 +163s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:08:45 +163s
    [step end] 23:08:45 +163s
    steps (s): 0=12 0b=2 0e=1 1=4 1e=1 1b=0 2=3 2b=2 3=1 3d=6 3b=11 4=19 4c=0 4d=0 4b=0 4w=0 4p=0 5=19 6=3 6b=56 7=0 7c=0 7d=8 7b=2 8=12 9=0 10=0 total=163
    KIT_C_TREEBASE_1_GATES_PASS
