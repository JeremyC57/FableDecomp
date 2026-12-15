# Landing p3_K02 (2026-12-15): PLAN3, kit K02

Prepared and gated by the agent (`pending/2026-12-15_plan3/K02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0070fe30: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00a3a360: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00a7d990: LEAFEQ PASS (36 bytes, 3 relocations, map 1 lines)
    leaf equality 00bb9960: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00bc2100: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    leaf equality 00bc5320: LEAFEQ PASS (31 bytes, 2 relocations, map 1 lines)
    [step 7b] 13:10:29 +276s
    owner link: 21 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=20; LNK2005 symbols gained 0
    [step 8] 13:10:30 +277s
    moves 21 expected 21
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 8
    [step 9] 13:10:48 +294s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:10:48 +295s
    [step end] 13:10:48 +295s
    steps (s): 0=11 0b=9 0e=1 1=1 1e=1 1b=1 2=2 3=1 3b=15 4=66 4b=0 5=58 6=57 6b=21 7=0 7c=0 7d=32 7b=1 8=17 9=1 10=0 total=295
    KIT_K02_GATES_PASS
