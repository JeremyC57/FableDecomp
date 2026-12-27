# Landing c_C_AISTATE_6 (2026-12-26): LF, kit C_AISTATE_6 C_AISTATE_6

Prepared and gated by the agent (`pending/2026-12-23_c/C_AISTATE_6/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00913eb0: LEAFEQ PASS (65 bytes, 4 relocations, map 1 lines)
    leaf equality 00917db0: LEAFEQ PASS (119 bytes, 4 relocations, map 1 lines)
    leaf equality 0091c130: LEAFEQ PASS (236 bytes, 15 relocations, map 4 lines)
    leaf equality 0091c3d0: LEAFEQ PASS (616 bytes, 28 relocations, map 5 lines)
    leaf equality 00920960: LEAFEQ PASS (48 bytes, 3 relocations, map 1 lines)
    leaf equality 00920990: LEAFEQ PASS (103 bytes, 8 relocations, map 1 lines)
    leaf equality 0093d030: LEAFEQ PASS (241 bytes, 11 relocations, map 1 lines)
    [step 7b] 22:44:02 +284s
    owner link: 53 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=23; LNK2005 symbols or definers gained 0
    [step 8] 22:44:03 +285s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:44:15 +297s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:44:15 +297s
    [step end] 22:44:15 +297s
    steps (s): 0=18 0b=9 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=9 3b=2 4=30 4c=0 4d=0 4b=47 4w=0 4p=0 5=55 6=28 6b=55 7=0 7c=10 7d=9 7b=1 8=12 9=0 10=0 total=297
    KIT_C_AISTATE_6_GATES_PASS
