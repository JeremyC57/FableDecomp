# Landing p3_V01 (2026-12-15): PLAN3, kit V01

Prepared and gated by the agent (`pending/2026-12-15_plan3/V01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0073f720: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    leaf equality 0073fa60: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    leaf equality 00740dd0: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    leaf equality 00741110: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    leaf equality 007414c0: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    leaf equality 00741660: LEAFEQ PASS (116 bytes, 10 relocations, map 2 lines)
    [step 7b] 19:01:09 +151s
    owner link: 20 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:01:10 +152s
    moves 29 expected 29
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 10
    [step 9] 19:01:19 +161s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:01:19 +161s
    [step end] 19:01:19 +161s
    steps (s): 0=9 0b=4 0e=0 1=1 1e=0 1b=1 2=1 3=1 3b=25 4=17 4b=0 5=38 6=20 6b=28 7=0 7c=4 7d=2 7b=1 8=9 9=0 10=0 total=161
    KIT_V01_GATES_PASS
