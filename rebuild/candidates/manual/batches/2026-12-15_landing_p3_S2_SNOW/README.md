# Landing p3_S2_SNOW (2026-12-15): PLAN3, kit S2_SNOW

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_SNOW/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 18:05:21 +31s
    [step 7d] 18:05:21 +31s
    leaf equality 00961ab0: LEAFEQ PASS (221 bytes, 1 relocations, map 2 lines)
    leaf equality 00961b90: LEAFEQ PASS (177 bytes, 3 relocations, map 2 lines)
    leaf equality 00961fb0: LEAFEQ PASS (451 bytes, 15 relocations, map 2 lines)
    [step 7b] 18:05:23 +33s
    owner link: 3 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 18:05:26 +36s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 0
    [step 9] 18:05:35 +45s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:05:35 +45s
    [step end] 18:05:35 +45s
    steps (s): 0=8 0b=1 0e=1 1=0 1e=0 1b=1 2=1 3=0 3b=1 4=7 4b=0 5=6 6=0 6b=4 7=0 7c=0 7d=2 7b=3 8=9 9=0 10=0 total=45
    KIT_S2_SNOW_GATES_PASS
