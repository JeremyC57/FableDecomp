# Landing ne_NE3_POOL_2 (2026-12-22): LF, kit NE3_POOL_2 NE3_POOL_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_POOL_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01212e16: LEAFEQ PASS (594 bytes, 51 relocations, map 46 lines)
    leaf equality 01212e1e: LEAFEQ PASS (594 bytes, 51 relocations, map 46 lines)
    leaf equality 01212e26: LEAFEQ PASS (594 bytes, 51 relocations, map 46 lines)
    leaf equality 012134a0: LEAFEQ PASS (136 bytes, 9 relocations, map 8 lines)
    leaf equality 012134ab: LEAFEQ PASS (136 bytes, 9 relocations, map 9 lines)
    leaf equality 012134b9: LEAFEQ PASS (136 bytes, 9 relocations, map 8 lines)
    leaf equality 012134e3: LEAFEQ PASS (158 bytes, 8 relocations, map 3 lines)
    [step 7b] 20:50:20 +424s
    owner link: 96 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=69; LNK2005 symbols or definers gained 0
    [step 8] 20:50:21 +425s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:50:36 +440s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:50:36 +440s
    [step end] 20:50:36 +440s
    steps (s): 0=9 0b=16 0e=1 1=6 1e=0 1b=1 2=3 3=1 3d=5 3b=5 4=55 4c=0 4b=7 4w=0 4p=0 5=86 6=153 6b=47 7=0 7c=7 7d=21 7b=1 8=15 9=0 10=0 total=440
    KIT_NE3_POOL_2_GATES_PASS
