# Landing p3_P5C_HEAP_2 (2026-12-17): PLAN5, kit P5C_HEAP_2 P5C_HEAP_2

Prepared and gated by the agent (`pending/2026-12-15_plan3/P5C_HEAP_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00af8c50: LEAFEQ PASS (22 bytes, 3 relocations, map 3 lines)
    leaf equality 00b495f0: LEAFEQ PASS (22 bytes, 3 relocations, map 3 lines)
    leaf equality 0122ac70: LEAFEQ PASS (30 bytes, 6 relocations, map 1 lines)
    leaf equality 0122ac90: LEAFEQ PASS (30 bytes, 6 relocations, map 1 lines)
    leaf equality 0122acb0: LEAFEQ PASS (30 bytes, 6 relocations, map 1 lines)
    leaf equality 00af8700: LEAFEQ PASS (68 bytes, 2 relocations, map 1 lines)
    leaf equality 00af8b40: LEAFEQ PASS (68 bytes, 2 relocations, map 1 lines)
    [step 7b] 18:02:19 +60s
    owner link: 7 new owner objects + 15 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 18:02:22 +63s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:02:30 +71s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 0
    [step 10] 18:02:30 +71s
    [step end] 18:02:30 +71s
    steps (s): 0=7 0b=1 0e=1 1=2 1e=0 1b=0 2=1 3=1 3d=4 3b=8 4=8 4b=0 4w=0 4p=0 5=12 6=5 6b=8 7=0 7c=0 7d=1 7b=3 8=8 9=0 10=0 total=71
    KIT_P5C_HEAP_2_GATES_PASS
