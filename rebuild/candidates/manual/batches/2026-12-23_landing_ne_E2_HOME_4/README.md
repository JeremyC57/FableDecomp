# Landing ne_E2_HOME_4 (2026-12-23): LF, kit E2_HOME_4 E2_HOME_4

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_HOME_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00902122: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 009021c8: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 0090233c: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 009025ee: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 00902b74: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 00902c55: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 009439d0: LEAFEQ PASS (27 bytes, 3 relocations, map 1 lines)
    [step 7b] 23:25:18 +506s
    owner link: 79 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 23:25:19 +507s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 23:25:31 +519s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:25:31 +519s
    [step end] 23:25:31 +519s
    steps (s): 0=11 0b=23 0e=1 1=19 1e=0 1b=1 2=2 2b=2 3=1 3d=1 3b=0 4=52 4c=0 4d=0 4b=0 4w=0 4p=0 5=128 6=98 6b=137 7=0 7c=1 7d=29 7b=1 8=12 9=0 10=0 total=519
    KIT_E2_HOME_4_GATES_PASS
