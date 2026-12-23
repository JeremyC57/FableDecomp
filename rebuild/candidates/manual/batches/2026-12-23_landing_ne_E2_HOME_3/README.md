# Landing ne_E2_HOME_3 (2026-12-23): LF, kit E2_HOME_3 E2_HOME_3

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_HOME_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 006b0e00: LEAFEQ PASS (93 bytes, 0 relocations, map 1 lines)
    leaf equality 006c52d0: LEAFEQ PASS (52 bytes, 3 relocations, map 1 lines)
    leaf equality 006c7b00: LEAFEQ PASS (71 bytes, 5 relocations, map 1 lines)
    leaf equality 006e4900: LEAFEQ PASS (65 bytes, 4 relocations, map 1 lines)
    leaf equality 006e7150: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 006f4850: LEAFEQ PASS (75 bytes, 3 relocations, map 1 lines)
    leaf equality 00917bb0: LEAFEQ PASS (432 bytes, 23 relocations, map 1 lines)
    [step 7b] 22:13:00 +507s
    owner link: 85 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 22:13:01 +508s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:13:13 +520s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:13:13 +520s
    [step end] 22:13:13 +520s
    steps (s): 0=11 0b=23 0e=1 1=12 1e=0 1b=0 2=3 2b=2 3=0 3d=1 3b=0 4=38 4c=1 4d=0 4b=0 4w=0 4p=0 5=132 6=132 6b=118 7=0 7c=1 7d=31 7b=1 8=12 9=0 10=0 total=520
    KIT_E2_HOME_3_GATES_PASS
