# Landing p3_N1_TCP (2026-12-15): PLAN3, kit N1_TCP

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_TCP/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0069eed0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 006ac910: LEAFEQ PASS (273 bytes, 14 relocations, map 3 lines)
    leaf equality 006e11f0: LEAFEQ PASS (490 bytes, 29 relocations, map 3 lines)
    leaf equality 0083b7f0: LEAFEQ PASS (164 bytes, 6 relocations, map 2 lines)
    leaf equality 0083bbf0: LEAFEQ PASS (147 bytes, 5 relocations, map 2 lines)
    leaf equality 0083c5d0: LEAFEQ PASS (186 bytes, 8 relocations, map 2 lines)
    leaf equality 0083dbe0: LEAFEQ PASS (160 bytes, 5 relocations, map 2 lines)
    [step 7b] 22:13:28 +67s
    owner link: 10 new owner objects + 21 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=23; LNK2005 symbols or definers gained 0
    [step 8] 22:13:38 +77s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:13:45 +84s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:13:45 +84s
    [step end] 22:13:45 +84s
    steps (s): 0=7 0b=3 0e=0 1=0 1e=1 1b=0 2=2 3=0 3b=3 4=13 4b=0 5=18 6=10 6b=6 7=1 7c=1 7d=2 7b=10 8=7 9=0 10=0 total=84
    KIT_N1_TCP_GATES_PASS
