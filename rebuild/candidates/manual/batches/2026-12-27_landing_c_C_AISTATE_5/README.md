# Landing c_C_AISTATE_5 (2026-12-27): LF, kit C_AISTATE_5 C_AISTATE_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_AISTATE_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00903383: LEAFEQ PASS (33 bytes, 4 relocations, map 1 lines)
    leaf equality 00903479: LEAFEQ PASS (22 bytes, 2 relocations, map 1 lines)
    leaf equality 0090348f: LEAFEQ PASS (38 bytes, 3 relocations, map 2 lines)
    leaf equality 0095aa00: LEAFEQ PASS (81 bytes, 3 relocations, map 4 lines)
    leaf equality 0095ab30: LEAFEQ PASS (26 bytes, 2 relocations, map 3 lines)
    leaf equality 00966930: LEAFEQ PASS (349 bytes, 27 relocations, map 1 lines)
    leaf equality 009685c0: LEAFEQ PASS (144 bytes, 4 relocations, map 2 lines)
    [step 7b] 09:25:00 +369s
    owner link: 81 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=11; LNK2005 symbols or definers gained 0
    [step 8] 09:25:01 +370s
    moves 29 expected 29
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:25:13 +382s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:25:13 +382s
    [step end] 09:25:13 +382s
    steps (s): 0=18 0b=10 0e=1 1=8 1e=1 1b=0 2=2 2b=2 3=1 3d=11 3b=12 4=40 4c=0 4d=0 4b=4 4w=0 4p=0 5=97 6=82 6b=51 7=0 7c=2 7d=27 7b=1 8=12 9=0 10=0 total=382
    KIT_C_AISTATE_5_GATES_PASS
