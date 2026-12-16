# Landing p3_P4A_R11B3 (2026-12-16): PLAN4, kit P4A_R11B3 P4A_R11B3

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4A_R11B3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b18720: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 009035f0: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 00b05a90: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 008e0780: LEAFEQ PASS (112 bytes, 7 relocations, map 2 lines)
    leaf equality 006579e0: LEAFEQ PASS (209 bytes, 4 relocations, map 2 lines)
    leaf equality 00657ac0: LEAFEQ PASS (209 bytes, 4 relocations, map 2 lines)
    [step 7b] 23:03:38 +794s
    owner link: 21 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 23:03:38 +794s
    moves 18 expected 18
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 23:03:49 +805s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:03:49 +805s
    [step end] 23:03:49 +805s
    steps (s): 0=71 0b=6 0e=0 1=8 1e=0 1b=1 2=1 3=1 3d=188 3b=1 4=25 4b=0 4w=0 4p=0 5=56 6=0 6b=430 7=0 7c=0 7d=6 7b=0 8=11 9=0 10=0 total=805
    KIT_P4A_R11B3_GATES_PASS
