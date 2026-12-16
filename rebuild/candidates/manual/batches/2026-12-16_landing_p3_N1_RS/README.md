# Landing p3_N1_RS (2026-12-16): PLAN3, kit N1_RS N1_RS

Prepared and gated by the agent (`pending/2026-12-15_plan3/N1_RS/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00996af0: LEAFEQ PASS (53 bytes, 5 relocations, map 1 lines)
    leaf equality 00996b30: LEAFEQ PASS (47 bytes, 5 relocations, map 1 lines)
    leaf equality 00995e70: LEAFEQ PASS (15 bytes, 0 relocations, map 1 lines)
    leaf equality 00996be0: LEAFEQ PASS (219 bytes, 14 relocations, map 2 lines)
    leaf equality 00996f00: LEAFEQ PASS (46 bytes, 4 relocations, map 1 lines)
    leaf equality 009973c0: LEAFEQ PASS (68 bytes, 6 relocations, map 1 lines)
    [step 7b] 08:24:24 +211s
    owner link: 17 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=59; LNK2005 symbols or definers gained 0
    [step 8] 08:24:25 +212s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 08:24:33 +220s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:24:33 +220s
    [step end] 08:24:33 +220s
    steps (s): 0=7 0b=6 0e=0 1=0 1e=1 1b=0 2=1 3=1 3d=4 3b=1 4=16 4b=82 5=36 6=27 6b=24 7=0 7c=0 7d=5 7b=1 8=8 9=0 10=0 total=220
    KIT_N1_RS_GATES_PASS
